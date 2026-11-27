# BUG-05: Thiếu cột ngayTao/ngaySua ở các bảng MySQL và lỗi xóa không đồng bộ giữa danh_muc_nganh & nganh_theo_khoa_hoc
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: `sql/01_create_database.sql`, `GEMINI.md`, `src/QuanLyThiSinh.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng 1 (Thiếu audit timestamps `ngayTao`, `ngaySua` & thứ tự hiển thị)**:
  - Hiện trong `01_create_database.sql`, chỉ duy nhất bảng `thisinh` có 2 cột `ngayTao` và `ngaySua`. 9 bảng còn lại (`tinh_thanh`, `gioi_tinh`, `khoa_hoc`, `khoa`, `danh_muc_nganh`, `nganh_theo_khoa_hoc`, `nguoi`, `nguyen_vong`, `cau_hinh`) đều chưa có.
  - Khi thêm mới chỉ tiêu tuyển sinh (`themNganhTheoKhoaHoc`), code đang dùng `push_back(ntk)` nên bản ghi mới (`CongNgheThucPham`) bị đẩy xuống cuối cùng (STT 13, trang 2) thay vì đứng đầu danh sách. Khi đọc từ MySQL (`docDuLieuTuMySQL`), các bảng cũng không `ORDER BY ngaySua DESC, ngayTao DESC`.
- **Hiện trạng 2 (Lỗi liên kết khóa ngoại khi xóa ngành)**:
  - Trong MySQL, `nganh_theo_khoa_hoc.maNganh` tham chiếu `danh_muc_nganh.maNganh` với `ON DELETE RESTRICT`.
  - Trong `QuanLyThiSinh::xoaDanhMucNganh`, code xóa khỏi RAM `dsDanhMucNganh.erase(i)` trước rồi mới gọi `db.execute("DELETE FROM danh_muc_nganh ...")` mà **không kiểm tra kết quả** và **không xóa bản ghi tương ứng trong `dsNganhTheoKhoaHoc`**.
  - Hậu quả: MySQL từ chối xóa do `RESTRICT`, còn RAM đã xóa khỏi *Danh mục ngành* nhưng vẫn để lại bản ghi mồ côi ở *Chỉ tiêu tuyển sinh* (hiển thị tên ngành bị lỗi và khoa fallback về `CNTT`).
- **Kết quả mong đợi**:
  1. Toàn bộ 10 bảng trong MySQL đều có 2 cột `ngayTao DATETIME DEFAULT CURRENT_TIMESTAMP` và `ngaySua DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP`; bổ sung quy chuẩn bắt buộc này vào `GEMINI.md` cho mọi bảng mới phát sinh.
  2. Mọi thao tác thêm mới/cập nhật ở tất cả các bảng đều đưa bản ghi mới nhất lên đầu (`STT 1`) cả trong RAM lẫn khi nạp lại từ MySQL (`ORDER BY ngaySua DESC, ngayTao DESC`).
  3. Khi xóa 1 ngành ở *Danh mục ngành* (đã qua bước kiểm tra không có thí sinh/nguyện vọng đăng ký), hệ thống xóa đồng bộ luôn các bản ghi chỉ tiêu tương ứng trong `nganh_theo_khoa_hoc` (cả trên MySQL qua `ON DELETE CASCADE` lẫn trong RAM `dsNganhTheoKhoaHoc`).

## 2. Giải pháp xử lý
### 2.1. Quy chuẩn & Cơ sở dữ liệu MySQL
1. Cập nhật `GEMINI.md`: bổ sung quy tắc bắt buộc mọi bảng MySQL hiện tại và tương lai đều mặc định có 2 cột `ngayTao` và `ngaySua` (`DATETIME DEFAULT CURRENT_TIMESTAMP` / `ON UPDATE CURRENT_TIMESTAMP`).
2. Cập nhật `pbl2_MySQL/sql/01_create_database.sql`:
   - Thêm `ngayTao` và `ngaySua` vào đủ 9 bảng còn lại (toàn bộ 10/10 bảng).
   - Đổi khóa ngoại `fk_ntkh_nganh` trên bảng `nganh_theo_khoa_hoc` từ `ON DELETE RESTRICT` sang **`ON DELETE CASCADE`**.
3. Chạy `ALTER TABLE` trực tiếp trên CSDL thật `pbl2_tuyensinh` (Laragon MySQL 8.4):
   - Thêm cột `ngayTao`, `ngaySua` cho 9 bảng chưa có.
   - `DROP FOREIGN KEY fk_ntkh_nganh` và `ADD CONSTRAINT fk_ntkh_nganh FOREIGN KEY (maNganh) REFERENCES danh_muc_nganh(maNganh) ON UPDATE CASCADE ON DELETE CASCADE`.

### 2.2. Backend (`pbl2_MySQL/src/QuanLyThiSinh.cpp`)
1. `docDuLieuTuMySQL()`: đổi `ORDER BY` của các bảng danh mục (`tinh_thanh`, `gioi_tinh`, `khoa`, `danh_muc_nganh`, `nganh_theo_khoa_hoc`, `khoa_hoc`) sang `ORDER BY ngaySua DESC, ngayTao DESC, <PK> ASC`.
2. Đảm bảo tất cả hàm `them...` (`themKhoa`, `themDanhMucNganh`, `themNganhTheoKhoaHoc`, `themTinhThanh`, `themGioiTinh`) đều chèn vào đầu danh sách `insert(0, item)` (sửa `themNganhTheoKhoaHoc` từ `push_back` → `insert(0, ntk)`), và các hàm `capNhat...` đẩy bản ghi vừa sửa lên đầu `insert(0, ...)` tương đồng với `capNhatThiSinh`.
3. `xoaDanhMucNganh(const string& maNganh)`:
   - Giữ kiểm tra chặn xóa nếu có thí sinh trúng tuyển hoặc nguyện vọng tham chiếu `maNganh`.
   - Thực thi `DELETE FROM danh_muc_nganh WHERE maNganh=...` trên MySQL trước (nhờ `ON DELETE CASCADE`, MySQL tự xóa sạch các dòng chỉ tiêu thuộc ngành đó trong `nganh_theo_khoa_hoc`). Chỉ khi MySQL thực thi thành công (hoặc đang offline) mới xóa khỏi RAM `dsDanhMucNganh` **và** duyệt xóa toàn bộ bản ghi có `maNganh` tương ứng khỏi `dsNganhTheoKhoaHoc`!

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Kiểm tra schema 10 bảng trên MySQL (`DESCRIBE` / DBeaver) | Cả 10 bảng đều có `ngayTao`, `ngaySua`; `fk_ntkh_nganh` có `ON DELETE CASCADE` |
| 2 | Thêm mới chỉ tiêu cho 1 ngành ở *Chỉ tiêu tuyển sinh* | Xuất hiện ngay ở STT 1 (trang 1); tắt mở lại app vẫn nằm đầu danh sách |
| 3 | Tạo ngành test mới + tạo chỉ tiêu cho ngành đó, sau đó xóa ngành ở *Danh mục ngành* | Ngành bị xóa khỏi *Danh mục ngành* và dòng chỉ tiêu tương ứng cũng biến mất ngay lập tức ở *Chỉ tiêu tuyển sinh* & *Điểm chuẩn* (cả RAM lẫn MySQL) |
| 4 | Thử xóa 1 ngành đang có thí sinh đăng ký nguyện vọng | Hệ thống chặn xóa và báo lỗi ràng buộc, dữ liệu ở cả RAM và MySQL giữ nguyên không bị lệch |

**Kết quả thực tế**: _(chưa triển khai)_
