# SUB-01: Hiển thị mặc định biểu tượng sắp xếp (▲/▼) trên mọi cột sortable của các bảng dùng chung
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Bug cha [BUG-01](../../README.md) (Thiếu sắp xếp theo cột trên các bảng dùng chung).

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  - Màn hình **Quản lý hồ sơ thí sinh** (`HoSoThiSinhView.cpp`) vẽ custom header nên **mặc định luôn hiển thị** icon mũi tên kép 2 chiều (▲/▼ màu xám xanh mờ) ở tất cả các cột cho phép sắp xếp (trừ `STT` và `Thao Tac`), tuy nhiên khi click chọn 1 cột lại bị **hiển thị trùng 2 mũi tên (mũi tên trắng mặc định của ImGui + mũi tên vàng vẽ tay)** do vẫn bật cờ `ImGuiTableFlags_Sortable`.
  - 7 màn hình còn lại (`KhoaView`, `DanhMucNganhView`, `ChiTieuView`, `TinhThanhView`, `GioiTinhView`, `DiemChuanView`, `TanSinhVienView`) đang dùng `ImGui::TableHeadersRow()` mặc định của Dear ImGui nên **ẩn toàn bộ icon sort**, chỉ khi click vào header của 1 cột thì cột đó mới hiện mũi tên.
- **Mục tiêu**:
  - Đồng bộ 100% giao diện header sắp xếp giữa **tất cả 8 bảng dữ liệu** (Hồ sơ thí sinh + 7 bảng dùng chung): mặc định luôn hiện icon sort 2 chiều mờ (▲/▼) ở mọi cột sortable (trừ `STT` và `Thao Tac`); khi click chọn 1 cột chỉ hiển thị **DUY NHẤT 1 mũi tên vàng sáng** (▲ tăng dần / ▼ giảm dần), tuyệt đối không còn trùng mũi tên trắng của ImGui.
- **Tiêu chuẩn đầu ra**:
  1. Tách hàm dùng chung `RenderSortableTableHeadersRow(...)` vào `frontend/components/dungchung/CommonTable.h/.cpp` để không trùng lặp code.
  2. Áp dụng cho toàn bộ 7 màn hình dùng chung + tái sử dụng luôn trong `HoSoThiSinhView.cpp`.
  3. Biên dịch `build.bat --build-only` thành công (0 lỗi).

## 2. Giải pháp xử lý
1. Thêm hàm `RenderSortableTableHeadersRow(int colCount, int activeSortCol, bool sortAsc, int firstSortableCol = 1, int lastSortableCol = -1)` vào `frontend/components/dungchung/CommonTable.h` và cài đặt trong `CommonTable.cpp`:
   - Nếu `lastSortableCol < 0` thì mặc định `lastSortableCol = colCount - 2` (bỏ qua cột đầu `STT` và cột cuối `Thao Tac`).
   - Duyệt từng cột `0 .. colCount - 1`, gọi `ImGui::TableHeader(colName)`.
   - Với cột trong đoạn `[firstSortableCol, lastSortableCol]`:
     - Nếu `col == activeSortCol`: vẽ mũi tên vàng sáng ▲ (`sortAsc == true`) hoặc ▼ (`sortAsc == false`).
     - Ngược lại: vẽ mũi tên kép 2 chiều vector mờ tinh tế ▲/▼ bằng `ImDrawList::AddTriangleFilled` giống hệt `HoSoThiSinhView`.
2. Thay thế `ImGui::TableHeadersRow()` bằng `RenderSortableTableHeadersRow(...)` tại 7 view:
   - `frontend/components/views/danhmuc/KhoaView.cpp`
   - `frontend/components/views/danhmuc/DanhMucNganhView.cpp`
   - `frontend/components/views/danhmuc/ChiTieuView.cpp`
   - `frontend/components/views/danhmuc/TinhThanhView.cpp`
   - `frontend/components/views/danhmuc/GioiTinhView.cpp`
   - `frontend/components/views/xettuyen/DiemChuanView.cpp`
   - `frontend/components/views/xettuyen/TanSinhVienView.cpp`
3. Tái sử dụng `RenderSortableTableHeadersRow(17, sortCol, sortAsc)` trong `frontend/components/views/hoso/HoSoThiSinhView.cpp` để 100% thống nhất một nguồn duy nhất.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Vào từng màn hình: Khoa, Danh mục ngành, Chỉ tiêu, Tỉnh/TP, Giới tính, Điểm chuẩn, Tân sinh viên | Mặc định thấy ngay icon sort 2 chiều (▲/▼) ở tất cả các cột trừ `STT` và `Thao Tac` |
| 2 | Click tiêu đề 1 cột bất kỳ (VD: `Ma Khoa`, `Ten Nganh`) | Mũi tên cột đó chuyển sang vàng sáng ▲ (click lần 2 đổi thành ▼), dữ liệu sắp xếp đúng |
| 3 | Kiểm tra màn hình Hồ sơ thí sinh | Giữ nguyên giao diện & hành vi sort như cũ, không hồi quy |

**Kết quả thực tế**:
- Đã gỡ cờ `ImGuiTableFlags_Sortable` khỏi `GetCommonTableFlags()` và `HoSoThiSinhView.cpp` để triệt tiêu hoàn toàn mũi tên trắng mặc định bị vẽ trùng của Dear ImGui.
- Đã cài đặt hàm dùng chung `RenderSortableTableHeadersRow(...)` trong `CommonTable.h/.cpp` tự bắt click chuột trái trên từng cột sortable, mặc định vẽ icon 2 chiều mờ (▲/▼) và khi active chỉ vẽ **duy nhất 1 mũi tên vàng sáng** (▲/▼).
- Đã áp dụng đồng bộ cho toàn bộ **8 bảng dữ liệu** (`HoSoThiSinhView`, `KhoaView`, `DanhMucNganhView`, `ChiTieuView`, `TinhThanhView`, `GioiTinhView`, `DiemChuanView`, `TanSinhVienView`).
- Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**. Chờ đệ tử kiểm thử thực tế.
