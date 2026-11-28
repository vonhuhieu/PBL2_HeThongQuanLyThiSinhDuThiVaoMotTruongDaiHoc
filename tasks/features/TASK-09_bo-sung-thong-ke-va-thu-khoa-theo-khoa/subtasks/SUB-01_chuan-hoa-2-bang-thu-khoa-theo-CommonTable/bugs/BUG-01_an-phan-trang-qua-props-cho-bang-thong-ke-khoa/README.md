# BUG-01: Thanh phân trang bảng Thống kê theo Khoa cách quá xa hàng cuối — Bổ sung props tùy chỉnh ẩn phân trang
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: [SUB-01](../../README.md), [TASK-09](../../../../README.md)

## 1. Mô tả yêu cầu
- **Hiện trạng / Lỗi UI**: Ở màn hình `Thủ khoa & Thống kê`, bảng `Thống kê & Thủ khoa theo Khoa` chỉ có vài dòng (tương ứng số Khoa có thí sinh trúng tuyển), nhưng thanh phân trang nằm sát đáy màn hình cách rất xa hàng cuối cùng, gây cảm giác trống trải và mất cân đối.
- **Yêu cầu**:
  - Bổ sung cơ chế truyền tham số (props) `bool showPagination = true` cho `RenderCommonPaginationBar` trong `CommonTable` để mọi màn hình có thể tùy biến bật/tắt thanh phân trang linh hoạt.
  - Áp dụng `showPagination = false` cho bảng `Thống kê & Thủ khoa theo Khoa` tại `ThuKhoaPhoDiemView.cpp`, đồng thời hiển thị đầy đủ các Khoa và tận dụng gọn gàng chiều cao còn lại (không chừa khoảng trống cho thanh phân trang).

## 2. Giải pháp xử lý
1. [CommonTable.h](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/dungchung/CommonTable.h#L34) & [CommonTable.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/dungchung/CommonTable.cpp#L212-L215):
   - Mở rộng chữ ký `RenderCommonPaginationBar(const std::string& barId, PaginationState& state, bool showPagination = true);` — nếu `!showPagination` thì thoát sớm không vẽ thanh phân trang.
2. [ThuKhoaPhoDiemView.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/views/xettuyen/ThuKhoaPhoDiemView.cpp):
   - Khai báo `const bool showPaginationKhoa = false;` và truyền vào `RenderCommonPaginationBar("pagThongKeKhoa", st.pagThongKeKhoa, showPaginationKhoa)`.
   - Khi `!showPaginationKhoa`: tính chiều cao bảng bằng `CalcAvailHeight(8.0f)` (thay vì chừa chỗ cho thanh phân trang) và duyệt toàn bộ `dsThongKeKhoa` không cắt trang.

## 3. Hướng kiểm thử
1. Mở màn hình `Thủ khoa & Thống kê`:
   - Bảng `Thống kê & Thủ khoa theo Khoa` không còn hiển thị thanh phân trang tách rời ở đáy, hiển thị toàn bộ các Khoa gọn gàng với đầy đủ sort cột, kéo thả độ rộng và tooltip.
2. Kiểm tra các màn hình khác (Hồ sơ thí sinh, Tân sinh viên, Điểm chuẩn, Danh mục Khoa/Ngành...) vẫn hiển thị thanh phân trang bình thường (do mặc định `showPagination = true`).
3. **Biên dịch**: `build.bat --build-only` thành công không lỗi.
