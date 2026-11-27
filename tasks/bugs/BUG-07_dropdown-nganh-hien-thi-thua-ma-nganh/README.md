# BUG-07: Dropdown chọn ngành đang hiển thị thừa mã ngành bên cạnh tên ngành
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: `FormControls.cpp` (`RenderComboNganh`), `HoSoThiSinhView.cpp`, `DanhMucModals.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  - Các dropdown chọn ngành hiện đang hiển thị cả mã ngành lẫn tên ngành (VD: `CNTT (Khoa hoc Du lieu & Tri tue Nhan tao) [7480201B]` trong modal Thêm/Sửa thí sinh, hoặc `7480201B - CNTT (...)` trong bộ lọc ngành và modal Thêm chỉ tiêu), khiến chuỗi dài và rối mắt.
- **Kết quả mong đợi**:
  - Toàn bộ dropdown chọn ngành chỉ hiển thị **Tên ngành** (bỏ phần `[maNganh]` hoặc `maNganh - `). Với các nguyện vọng đã chọn ở NV khác vẫn giữ hậu tố `(Da chon o NV khac)` để người dùng dễ nhận biết.

## 2. Giải pháp xử lý
1. `frontend/components/dungchung/FormControls.cpp` (`RenderComboNganh`):
   - Đổi chuỗi preview và từng item từ `tenNganh + " [" + maNganh + "]"` → chỉ còn `tenNganh` (dùng `##maNganh` làm ImGui ID ẩn để tránh trùng ID nếu 2 ngành cùng tên).
2. `frontend/components/views/hoso/HoSoThiSinhView.cpp` (dropdown lọc Ngành):
   - Đổi `dmn.maNganh + " - " + dmn.tenNganh` → `dmn.tenNganh + "##" + dmn.maNganh`.
3. `frontend/components/views/danhmuc/DanhMucModals.cpp` (dropdown chọn Ngành khi thêm Chỉ tiêu tuyển sinh):
   - Đổi preview `(addNTKMa + " - " + ql.layTenNganh(addNTKMa))` → `ql.layTenNganh(addNTKMa)` và item `dmn.maNganh + " - " + dmn.tenNganh` → `dmn.tenNganh + "##" + dmn.maNganh`.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Mở modal Thêm / Sửa thí sinh → bấm dropdown NV1, NV2, NV3 | Chỉ hiển thị Tên ngành, không hiện `[maNganh]`; chọn vẫn lưu đúng `maNganh` |
| 2 | Màn hình Hồ sơ thí sinh → chọn Khoa → mở dropdown lọc Ngành | Chỉ hiển thị Tên ngành, lọc chính xác |
| 3 | Màn hình Chỉ tiêu tuyển sinh → `[+] Them moi` → mở dropdown Chọn Ngành | Chỉ hiển thị Tên ngành, thêm chỉ tiêu đúng `maNganh` |

**Kết quả thực tế**: Đã gỡ phần hiển thị mã ngành khỏi toàn bộ dropdown chọn ngành (`FormControls.cpp::RenderComboNganh`, `HoSoThiSinhView.cpp`, `DanhMucModals.cpp`), chỉ hiển thị Tên ngành (ẩn `##maNganh` làm ImGui ID). Biên dịch `build.bat --build-only`: **Pass (0 lỗi)**. Chờ đệ tử kiểm thử.
