# BUG-01: Thiếu chức năng sắp xếp theo cột trên các bảng dùng chung
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Bảng dùng chung (Common Table Architecture) trong `pbl2_MySQL/src/AppGUI.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng**: Chỉ bảng *Quản lý hồ sơ thí sinh* có mũi tên sắp xếp (tăng/giảm dần) khi bấm vào tiêu đề từng cột. Toàn bộ 7 bảng dùng chung còn lại (*Điểm chuẩn & Chỉ tiêu*, *Tân sinh viên & Lớp SH*, *Khoa đào tạo*, *Danh mục ngành*, *Chỉ tiêu tuyển sinh*, *Tỉnh/Thành phố*, *Giới tính*) không có tính năng sắp xếp theo cột.
- **Kết quả mong đợi**: Tất cả các bảng dùng chung đều hỗ trợ bấm tiêu đề cột để sắp xếp tăng/giảm dần (trừ cột `STT` và `Thao Tac` mang `ImGuiTableColumnFlags_NoSort`), đồng nhất trải nghiệm với bảng *Quản lý hồ sơ thí sinh*.

## 2. Giải pháp xử lý
- **Tệp sửa**: `pbl2_MySQL/src/AppGUI.cpp`.
- **Thiết kế**:
  1. Bật cờ `ImGuiTableFlags_Sortable` cho cả 7 bảng: `TblDiemChuanNganh_v2`, `TblTanSinhVienDUT_v2`, `TblManageKhoa_v2`, `TblManageDanhMucNganh_v2`, `TblManageNganhTheoKhoaHoc_v2`, `TblManageTinhThanh_v2`, `TblManageGioiTinh_v2`.
  2. Gắn `ImGuiTableColumnFlags_NoSort` cho cột `STT` và `Thao Tac`.
  3. Tạo struct `TableSortState { int col = -1; bool asc = true; }` (mặc định `col = -1` để giữ nguyên thứ tự mặc định mới nhất lên đầu theo `ngaySua`/`ngayTao` khi người dùng chưa bấm sort).
  4. Sau khi lọc dữ liệu và trước khi cắt phân trang, đọc `ImGui::TableGetSortSpecs()` (nếu `SpecsDirty` thì cập nhật `sortState` và reset `currentPage = 1`), sau đó sắp xếp danh sách đã lọc theo cột số hoặc chuỗi (không phân biệt hoa thường) tương ứng của từng bảng.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Vào *Danh mục ngành*, bấm tiêu đề cột `Ma Nganh (PK)` 2 lần | Lần 1 sắp xếp A→Z, lần 2 sắp xếp Z→A; cột STT vẫn đánh số liên tục 1..N |
| 2 | Bấm sắp xếp theo cột số (`Chi Tieu`, `So Lop`, `Diem San`, `Diem Chuan Chot`) ở *Chỉ tiêu tuyển sinh* và *Điểm chuẩn* | Sắp xếp đúng theo giá trị số (không phải chuỗi) |
| 3 | Bấm vào cột `STT` hoặc `Thao Tac` | Không sắp xếp, không hiện mũi tên sort |
| 4 | Kiểm tra tương tự trên cả 7 bảng dùng chung | Đều có biểu tượng mũi tên sort và sắp xếp chính xác, kết hợp tốt với bộ lọc & phân trang |

**Kết quả thực tế**: _(chưa triển khai)_
