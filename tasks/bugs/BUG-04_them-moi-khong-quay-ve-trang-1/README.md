# BUG-04: Thêm mới bản ghi khi đang ở trang 2+ không tự động quay về trang 1
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Các modal Thêm mới & `PaginationState` trong `pbl2_MySQL/src/AppGUI.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng**: Khi người dùng đang xem trang 2/2 ở bảng *Danh mục ngành* (hoặc các bảng dùng chung khác) rồi bấm `[+] Them moi`, bản ghi mới đã được đưa lên STT 1 (trang 1), nhưng giao diện vẫn giữ nguyên ở trang 2/2 khiến người dùng không nhìn thấy ngay bản ghi vừa thêm.
- **Kết quả mong đợi**: Sau khi thêm mới (hoặc cập nhật đưa lên đầu) thành công ở bất kỳ bảng nào, phân trang của bảng tương ứng phải tự động đặt về **Trang 1 (`currentPage = 1`)** và reset sắp xếp về mặc định (mới nhất lên đầu) để người dùng thấy ngay bản ghi vừa thao tác ở STT 1.

## 2. Giải pháp xử lý
- **Tệp sửa**: `pbl2_MySQL/src/AppGUI.cpp`.
- **Thiết kế**:
  - Khi thêm mới hoặc sửa thành công trong từng modal:
    - `showAddKhoaModal` / `showEditKhoaModal` → `pagKhoa.currentPage = 1; sortKhoa.reset();`
    - `showAddNganhModal` / `showEditNganhModal` → `pagNganh.currentPage = 1; sortNganh.reset();`
    - `showAddNTKModal` / `showEditNTKModal` → `pagNTK.currentPage = 1; pagDiemChuan.currentPage = 1; sortNTK.reset(); sortDiemChuan.reset();`
    - `showAddTinhThanhModal` / `showEditTinhThanhModal` → `pagTinhThanh.currentPage = 1; sortTinhThanh.reset();`
    - `showAddGioiTinhModal` / `showEditGioiTinhModal` → `pagGioiTinh.currentPage = 1; sortGioiTinh.reset();`
  - *(Màn Quản lý hồ sơ thí sinh đã có `currentPage = 1; sortCol = 0; sortAsc = false;` sẵn.)*

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Vào *Danh mục ngành*, chuyển sang trang 2/2, bấm `[+] Them moi` và thêm 1 ngành mới | Bảng tự động nhảy về Trang 1/2, ngành mới nằm ngay ở STT 1 |
| 2 | Vào *Chỉ tiêu tuyển sinh*, chuyển sang trang 2/2, thêm chỉ tiêu mới | Bảng tự động nhảy về Trang 1/2, bản ghi mới nằm ngay ở STT 1 |
| 3 | Lặp lại ở *Tỉnh/Thành phố* (có nhiều trang), *Khoa*, *Giới tính* | Đều tự động quay về Trang 1 và thấy ngay bản ghi mới ở STT 1 |

**Kết quả thực tế**: _(chưa triển khai)_
