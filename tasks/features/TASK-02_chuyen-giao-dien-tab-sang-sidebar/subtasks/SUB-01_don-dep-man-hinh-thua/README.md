# SUB-01: Dọn dẹp 2 màn hình thừa và tinh gọn màn Tham số & Cấu hình
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Task cha [TASK-02](../../README.md) (Chuyển giao diện từ Tab sang Sidebar); liên quan [TASK-01](../../../TASK-01_phan-lop-dong-theo-nganh/README.md) (Phân lớp động theo ngành).
> **Lịch sử**: v1 (27/11) đề xuất gỡ 3 màn → v2 (27/11) giữ & tinh gọn màn Tham số còn 3 trường chuẩn → chuyển từ TASK-03 thành SUB-01 thuộc TASK-02 theo quy chuẩn `subtasks/` mới.

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  1. **Hướng dẫn & Kiến trúc** (`PAGE_HUONGDAN`): chỉ là text tĩnh, không có chức năng nghiệp vụ → **gỡ bỏ**.
  2. **Lưu trữ & Xuất báo cáo** (`PAGE_LUUTRU_BAOCAO`): CRUD & xét tuyển đã tự động lưu MySQL; Header đã có trạng thái & nút `Ket noi lai`; các file `.txt` preview lỗi thời vì đã có xuất Excel chuẩn → **gỡ bỏ**.
  3. **Tham số & Cấu hình** (`PAGE_DM_CAUHINH`): cần **giữ lại** để cấu hình động mà không phải sửa code, nhưng phải bỏ 2 trường lỗi thời (`Si so lop sinh hoat tieu chuan`, `Diem chuan xet tuyen khoi tao`), chỉ giữ đúng 3 trường:
     - **Tên trường đại học** (cho phép chỉnh sửa).
     - **Năm tuyển sinh hiện tại** (tự động lấy theo năm hệ thống hiện tại và **disabled**, không cho chỉnh sửa tay).
     - **Ngưỡng điểm liệt môn thi** (cho phép chỉnh sửa, giới hạn hợp lệ `0.00` – `10.00`).
  4. **Ô nhập `Si so lop tieu chuan`** trên thanh điều khiển `AdmissionControlHeader` (nhóm Xét tuyển): đã lỗi thời sau TASK-01 → **gỡ bỏ**.
- **Mục tiêu**: Tinh gọn Sidebar còn **3 nhóm cốt lõi / 10 màn hình**, dọn sạch code chết và làm gọn màn hình Tham số & Cấu hình.
- **Tiêu chuẩn đầu ra**:
  1. Sidebar còn đúng 3 nhóm, 10 màn hình (ở cả chế độ 240px và 56px).
  2. Không còn code chết / biến thừa của 2 màn đã gỡ (`selectedReportFile`, `reportContent`, `formDiemChuan`, `formSiSo`, `curSiSoInput`).
  3. Màn `Tham so & Cau hinh` chỉ có 3 trường: Tên trường, Năm tuyển sinh hiện tại (tự lấy năm hệ thống, disabled), Ngưỡng điểm liệt; bấm Lưu cập nhật xuống MySQL (`cau_hinh`) và phản ánh ngay lên Header / kiểm tra điểm liệt.
  4. Thanh điều khiển nhóm Xét tuyển không còn ô `Si so lop tieu chuan`.
  5. Biên dịch `build.bat --build-only` thành công (0 lỗi).

## 2. Giải pháp xử lý
### 2.1. Cấu trúc Sidebar sau khi dọn dẹp (3 nhóm, 10 màn hình)
| Nhóm | Mục | Mã icon |
| :-- | :-- | :-- |
| **HO SO THI SINH** | Quan ly ho so thi sinh | `HS` |
| **XET TUYEN & THONG KE** | Diem chuan & Chi tieu · Tan sinh vien & Lop SH · Thu khoa & Pho diem | `DC` `TS` `TK` |
| **DANH MUC HE THONG** | Khoa dao tao · Danh muc nganh · Chi tieu tuyen sinh · Tinh / Thanh pho · Gioi tinh · Tham so & Cau hinh | `KH` `NG` `CT` `TT` `GT` `CH` |

### 2.2. Các thay đổi cụ thể trong `pbl2_MySQL/src/AppGUI.cpp`
1. **`enum PageId`**: bỏ 2 giá trị `PAGE_LUUTRU_BAOCAO`, `PAGE_HUONGDAN` (còn 10 giá trị).
2. **`RenderSidebar(...)`**: bỏ 2 nhóm `LUU TRU & BAO CAO` và `HUONG DAN`; giữ mục `CH - Tham so & Cau hinh` trong `DANH MUC HE THONG`.
3. **Dọn biến `static` thừa trong `AppGUI::run`**:
   - Bỏ `formDiemChuan`, `selectedReportFile`, `reportContent` (và 3 dòng `reportContent.clear()` trong các modal Thêm/Sửa/Xóa thí sinh).
   - Khởi tạo `bufNamTuyenSinh` từ năm hệ thống hiện tại (`getCurrentSystemDate`).
4. **Thanh `AdmissionControlHeader` (nhóm Xét tuyển)**: bỏ cụm `InputInt("Si so lop tieu chuan", &curSiSoInput)`.
5. **Tinh gọn màn `PAGE_DM_CAUHINH` (`Tham so & Cau hinh`)**: chỉ giữ Tên trường, Năm tuyển sinh hiện tại (`BeginDisabled/EndDisabled`), Ngưỡng điểm liệt (`0.00 – 10.00`).
6. **Xóa 2 khối render màn hình thừa**: `PAGE_LUUTRU_BAOCAO` và `PAGE_HUONGDAN`.
7. **Không đụng backend / SQL**: bảng `cau_hinh` và các phương thức `QuanLyThiSinh` giữ nguyên.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Mở app | Sidebar hiển thị đúng 3 nhóm, 10 mục; mặc định vào "Quan ly ho so thi sinh" |
| 2 | Thu gọn / mở rộng Sidebar (`☰`) | 10 huy hiệu chia 3 nhóm gọn gàng, tooltip đúng |
| 3 | Vào "Tham so & Cau hinh" | Chỉ có đúng 3 trường: Tên trường, Năm tuyển sinh hiện tại (tự động = năm hiện tại, mờ/disabled không nhập được), Ngưỡng điểm liệt |
| 4 | Sửa Tên trường hoặc Ngưỡng điểm liệt → bấm Lưu → tắt/mở lại app | Header cập nhật tên trường ngay lập tức; tắt/mở lại app giá trị vẫn giữ nguyên từ MySQL |
| 5 | Vào nhóm Xét tuyển & Thống kê | Không còn ô `Si so lop tieu chuan` trên thanh điều khiển |
| 6 | Biên dịch `build.bat --build-only` | Thành công 0 lỗi |

**Kết quả thực tế**:
- Đã biên dịch thành công `QuanLyThiSinh_PBL2.exe` qua `build.bat --build-only` (exit code 0, 0 lỗi) ngày 27/11/2026.
- Kiểm thử giao diện: _(chờ đệ tử kiểm thử thực tế)_.
