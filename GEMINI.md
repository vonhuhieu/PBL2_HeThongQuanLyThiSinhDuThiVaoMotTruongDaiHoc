# QUY CHUẨN DỰ ÁN PBL2 (ĐỀ TÀI 24) - BÁCH KHOA ĐÀ NẴNG (DUT)

## QUY TẮC ĐỒNG NHẤT ĐẶT TÊN THUỘC TÍNH VÀ CỘT CSDL (CAMELCASE)

> **Mục tiêu**: Đảm bảo toàn bộ tên thuộc tính trong mã nguồn C++ (Classes, Structs) và tên cột tương ứng trong CSDL MySQL (Tables) phải **HOÀN TOÀN KHỚP NHAU 100%**, cùng tuân theo chuẩn **lowerCamelCase** để code trong sáng, nghiệp vụ rõ ràng, không có sự sai lệch hay râu ông nọ cắm cằm bà kia.

---

### BẢNG TRA CỨU ĐỒNG NHẤT TOÀN HỆ THỐNG:

#### 1. Lớp `Nguoi` & Bảng `nguoi`:
* `soCCCD` (VARCHAR 20): Số Căn cước công dân (PK)
* `hoTen` (VARCHAR 100): Họ và tên thí sinh
* `ngaySinh` (VARCHAR 20): Ngày sinh (dd/mm/yyyy)
* `queQuan` (VARCHAR 10): Mã tỉnh thành (FK -> `tinh_thanh.maTinh`)
* `gioiTinh` (VARCHAR 10): Mã giới tính (FK -> `gioi_tinh.maGioiTinh`)

#### 2. Lớp `ThiSinh` & Bảng `thisinh`:
* `soBaoDanh` (VARCHAR 20): Số báo danh dự thi (PK, ví dụ: DUT001)
* `soCCCD` (VARCHAR 20): Số CCCD (FK 1-1 -> `nguoi.soCCCD`)
* `namTuyenSinh` (INT): Năm tuyển sinh / Khóa học (FK -> `khoa_hoc.namTuyenSinh`)
* `diemToan` (DOUBLE): Điểm thi môn Toán
* `diemLy` (DOUBLE): Điểm thi môn Vật lý
* `diemHoa` (DOUBLE): Điểm thi môn Hóa học
* `maSinhVien` (VARCHAR 20): Mã sinh viên chuẩn DUT (DEFAULT NULL, cấp khi trúng tuyển, ví dụ: 102260001)
* `lopSinhHoat` (VARCHAR 50): Lớp sinh hoạt Bách khoa (DEFAULT NULL, cấp khi trúng tuyển, ví dụ: 26TCLC_KHDL1)
* `nganhTrungTuyen` (VARCHAR 20): Mã ngành trúng tuyển (DEFAULT NULL)
* `nguyenVongTrungTuyen` (INT): Thứ tự nguyện vọng trúng tuyển (DEFAULT 0, 1 = NV1, 2 = NV2, 3 = NV3)

#### 3. Lớp `Khoa` & Bảng `khoa`:
* `maKhoa` (VARCHAR 10): Mã khoa (PK, ví dụ: CNTT, DIEN, CKHI...)
* `tenKhoa` (VARCHAR 100): Tên khoa đào tạo
* `maKhoaTheoChuanDUT` (VARCHAR 10): Mã định danh số của Khoa theo quy chuẩn DUT (ví dụ: 102 là CNTT, 105 là Điện, 101 là Cơ khí...) dùng để cấu tạo Mã Sinh Viên.

#### 4. Lớp `DanhMucNganh` & Bảng `danh_muc_nganh` (Danh mục Ngành Tĩnh):
* `maNganh` (VARCHAR 20): Mã ngành chuẩn Bộ GD&ĐT (PK, ví dụ: 7480201B, 7480201...)
* `tenNganh` (VARCHAR 150): Tên ngành đào tạo
* `maKhoa` (VARCHAR 10): Mã khoa trực thuộc (FK -> `khoa.maKhoa`)
* `tienToLop` (VARCHAR 30): Tiền tố viết tắt quy ước của Lớp sinh hoạt tại DUT (ví dụ: `TCLC_KHDL` cho ngành Khoa học Dữ liệu, `T_DT` cho CNTT Đặc thù, `TDH` cho Tự động hóa). Kết hợp với Khóa (26) và STT Lớp để sinh ra tên lớp: `26TCLC_KHDL1`, `26TCLC_KHDL2`...
> *Ghi chú*: Đây là danh mục cố định theo đề án đào tạo chung của nhà trường.

#### 5. Lớp `NganhTheoKhoaHoc` & Bảng `nganh_theo_khoa_hoc` (Dữ liệu Tuyển sinh Biến động theo Khóa):
* `namTuyenSinh` (INT): Năm tuyển sinh (PK, FK -> `khoa_hoc.namTuyenSinh`)
* `maNganh` (VARCHAR 20): Mã ngành tuyển sinh (PK, FK -> `danh_muc_nganh.maNganh`)
* `chiTieu` (INT): Chỉ tiêu tuyển sinh của ngành trong khóa/năm cụ thể (cho phép nhập động linh hoạt trên UI)
* `diemChuanChot` (DOUBLE): Điểm chuẩn chính thức được chốt sau khi chạy thuật toán lọc chỉ tiêu
* `diemSanToiThieu` (DOUBLE): Điểm sàn tối thiểu nhận hồ sơ (mặc định 15.00)
> *Ghi chú nghiệp vụ*: Bảng này là bảng dữ liệu lịch sử/thời gian. Cùng một ngành `7480201B`, nhưng năm 2025 chỉ tiêu 50, điểm chuẩn 25.0; còn năm 2026 chỉ tiêu 60, điểm chuẩn 26.25. Tách riêng bảng `nganh_theo_khoa_hoc` giúp không bị ghi đè hay mất lịch sử tuyển sinh của các năm trước!

#### 6. Lớp `NguyenVong` & Bảng `nguyen_vong` (Bảng liên kết Nhiều - Nhiều giữa Thí sinh và Ngành):
* `id` (INT): Khóa chính tự tăng
* `soBaoDanh` (VARCHAR 20): Số báo danh thí sinh (FK -> `thisinh.soBaoDanh`)
* `thuTuNV` (INT): Thứ tự nguyện vọng ưu tiên (1: NV1 ưu tiên cao nhất, 2: NV2, 3: NV3)
* `maNganh` (VARCHAR 20): Mã ngành đăng ký xét tuyển (FK -> `danh_muc_nganh.maNganh`)
* `trangThai` (VARCHAR 30): Trạng thái xét tuyển của nguyện vọng này.
> *Quy tắc bắt buộc*: Chuỗi trạng thái **phải lấy 100% từ hằng số `Constants.h`**, tuyệt đối không hardcode chuỗi:
> - `AdmissionConst::TT_NV_DANG_XET` ("DANG XET")
> - `AdmissionConst::TT_NV_TRUNG_TUYEN` ("TRUNG TUYEN")
> - `AdmissionConst::TT_NV_KHONG_TRUNG` ("KHONG TRUNG TUYEN")
> *Cơ chế hoạt động*: Thuật toán duyệt từ `thuTuNV = 1` trước. Nếu NV1 đủ điểm lọt vào chỉ tiêu ngành $\rightarrow$ Gán `trangThai = AdmissionConst::TT_NV_TRUNG_TUYEN`, cập nhật ngành trúng tuyển vào Thí sinh và dừng lại (không xét tiếp NV2, NV3). Nếu NV1 không đủ điểm $\rightarrow$ Gán `trangThai = AdmissionConst::TT_NV_KHONG_TRUNG` và chuyển hồ sơ thí sinh sang xét tiếp NV2.

#### 7. Lớp `TinhThanh` & Bảng `tinh_thanh`:
* `maTinh` (VARCHAR 10): Mã tỉnh thành (PK, ví dụ: "01", "48"...)
* `tenTinh` (VARCHAR 100): Tên tỉnh thành
* `loai` (VARCHAR 50): Phân loại đơn vị hành chính

#### 8. Lớp `GioiTinh` & Bảng `gioi_tinh`:
* `maGioiTinh` (VARCHAR 10): Mã giới tính (PK: "NAM", "NU", "KHAC")
* `tenGioiTinh` (VARCHAR 30): Tên hiển thị ("Nam", "Nu", "Khac")

#### 9. Lớp `CauHinh` & Bảng `cau_hinh` (Cấu hình Toàn cục - Global Settings):
* `khoa` (VARCHAR 50): Khóa tham số (PK)
* `giaTri` (VARCHAR 255): Giá trị tham số
* `moTa` (VARCHAR 255): Ghi chú mô tả
> *Vai trò trong hệ thống*: Lưu các tham số vận hành chung của phần mềm:
> - `namTuyenSinhHienHanh`: Năm đang làm việc mặc định (VD: "2026").
> - `tenTruong`: "TRUONG DAI HOC BACH KHOA - DAI HOC DA NANG".
> - `diemLiet`: "1.00" (Ngưỡng điểm liệt).
> - `siSoLopChuan`: "30" (**Sĩ số tiêu chuẩn ĐỘNG** của 1 lớp sinh hoạt DUT, cho phép người dùng thay đổi trực tiếp trên UI từ 30 sang 35, 40... Thuật toán phân lớp sẽ đọc giá trị động này từ CSDL để tính số lượng lớp cần mở và sĩ số từng lớp!).
> Giúp khi nhà trường thay đổi sĩ số hoặc tham số, không cần phải sửa code C++ và biên dịch lại chương trình!

---

## QUY TẮC BẮT BUỘC VỀ CỘT DẤU THỜI GIAN (AUDIT TIMESTAMPS)

> **Mục tiêu**: Mọi bảng hiện tại và mọi bảng mới phát sinh trong CSDL MySQL (`pbl2_tuyensinh`) đều **mặc định bắt buộc phải có 2 cột dấu thời gian**:
> - `ngayTao DATETIME DEFAULT CURRENT_TIMESTAMP`
> - `ngaySua DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP`
> Khi đọc danh sách lên giao diện, mặc định sắp xếp `ORDER BY ngaySua DESC, ngayTao DESC` để bản ghi mới tạo/vừa sửa luôn hiển thị ngay ở STT 1.

---

## QUY TẮC TUYỆT ĐỐI KHÔNG HARDCODE / MAGIC NUMBERS / MATRIX CODE

> **Mục tiêu**: Tuyệt đối **KHÔNG ĐƯỢC PHÉP** gán trực tiếp các giá trị số (magic numbers) hay chuỗi ký tự cứng (hardcoded strings) rải rác trong code logic (UI, Alg, SQL). Toàn bộ phải được định nghĩa tập trung, tường minh và có chú thích nghiệp vụ tại tệp **`include/Constants.h`** (namespace `AdmissionConst`).

### BẢNG QUY ĐỊNH HẰNG SỐ BẮT BUỘC TRONG `include/Constants.h`:

1. **Ngưỡng điểm & Xét tuyển**:
   * `DIEM_LIET = 1.00`: Ngưỡng điểm liệt môn thi (môn thi <= 1.00 là trượt).
   * `DIEM_SAN_MAC_DINH = 15.00`: Điểm sàn tối thiểu nhận hồ sơ xét tuyển.
   * `DIEM_CHUAN_MAC_DINH = 22.00`: Điểm chuẩn chung khởi tạo mặc định.
   * `DIEM_TOI_DA_MON = 10.00`: Điểm tối đa của một môn thi.
   * `DIEM_TOI_THIEU_MON = 0.00`: Điểm tối thiểu của một môn thi.
   * `SO_MON_THI = 3`: Tổ hợp 3 môn thi A00 (Toán - Lý - Hóa).

2. **Chuỗi Trạng thái & Kết quả Tuyển sinh**:
   * `KET_QUA_TRUNG_TUYEN = "TRUNG TUYEN"`
   * `KET_QUA_KHONG_DAT   = "Khong dat"`
   * `KET_QUA_DIEM_LIET   = "Diem liet"`
   * `TT_NV_TRUNG_TUYEN   = "TRUNG TUYEN"`
   * `TT_NV_KHONG_TRUNG   = "KHONG TRUNG TUYEN"`
   * `TT_NV_DANG_XET      = "DANG XET"`

3. **Phân khúc Thang điểm Phổ điểm (5 mức)**:
   * `MOC_XUAT_SAC   = 27.00` | `TEN_MUC_XUAT_SAC   = "Muc diem Rat Cao (Xuat sac)"`
   * `MOC_GIOI       = 24.00` | `TEN_MUC_GIOI       = "Muc diem Cao (Gioi)"`
   * `MOC_KHA        = 21.00` | `TEN_MUC_KHA        = "Muc diem Kha"`
   * `MOC_TRUNG_BINH = 15.00` | `TEN_MUC_TRUNG_BINH = "Muc diem Trung binh"`
   * `TEN_MUC_THAP   = "Muc diem Thap"`

4. **Quy chuẩn Lớp Sinh hoạt & Khóa học Bách Khoa**:
   * `NAM_TUYEN_SINH_MAC_DINH = 2026`: Khóa tuyển sinh mặc định (K26).
   * `SI_SO_LOP_CHUAN = 30`: Sĩ số chuẩn khởi tạo của 1 lớp sinh hoạt DUT (30 sinh viên/lớp, có thể điều chỉnh động).
   * `MAX_NGUYEN_VONG = 3`: Số lượng nguyện vọng tối đa mỗi thí sinh được đăng ký.
   * `MA_TRUONG_DUT = "DDK"`: Mã trường Đại học Bách khoa - ĐH Đà Nẵng theo Bộ GD&ĐT.

5. **Mã Danh mục Hệ thống (Mnemonic Natural Keys)**:
   * `GT_NAM  = "NAM"`: Mã giới tính Nam
   * `GT_NU   = "NU"`: Mã giới tính Nữ
   * `GT_KHAC = "KHAC"`: Mã giới tính Khác
   * `MA_TINH_MAC_DINH = "48"`: Mã Đà Nẵng (TP. Da Nang)
