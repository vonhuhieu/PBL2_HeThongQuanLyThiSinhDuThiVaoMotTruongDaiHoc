# SUB-01: Chuẩn hóa 2 bảng Thủ khoa & Thống kê theo Khoa sử dụng bộ `CommonTable` dùng chung
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: [TASK-09](../../README.md)

## 1. Mô tả yêu cầu
- **Hiện trạng**: Hai bảng ở cột trái màn hình `Thủ khoa & Thống kê` (`ThuKhoaTable` và `ThongKeTheoKhoaTable`) hiện đang dùng `ImGui::BeginTable` + `ImGui::TableHeadersRow()` thô, chưa áp dụng chuẩn `CommonTable` dùng chung của toàn hệ thống (thiếu cột `STT`, thiếu kéo thả độ rộng đồng nhất `GetCommonTableFlags()`, thiếu tiêu đề sắp xếp có mũi tên `RenderSortableTableHeadersRow`, thiếu căn lề đều `AlignAndRenderCenter`/`AlignAndRenderTextLeft`, thiếu dòng rỗng chuẩn `RenderCommonEmptyRow` và thiếu phân trang cho bảng Thống kê theo Khoa).
- **Mục tiêu**: Chuẩn hóa cả 2 bảng theo đúng bộ component `CommonTable` để đồng bộ tuyệt đối về thẩm mỹ và trải nghiệm với `HoSoThiSinhView`, `TanSinhVienView`, `DiemChuanView` và các màn hình danh mục.

## 2. Giải pháp xử lý
1. [AppUIState.h](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/AppUIState.h):
   - Bổ sung `PaginationState pagThuKhoa;` (lưu trạng thái sắp xếp cho bảng Thủ khoa toàn khóa) và `PaginationState pagThongKeKhoa;` (lưu trạng thái phân trang + sắp xếp cho bảng Thống kê theo Khoa).
2. [ThuKhoaPhoDiemView.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/views/xettuyen/ThuKhoaPhoDiemView.cpp):
   - **Bảng 1 — `ThuKhoaTable` (6 cột)**: `STT`, `SBD`, `Ho va Ten`, `Que Quan`, `Tong Diem`, `Danh Hieu`.
     - Dùng `GetCommonTableFlags()`, `RenderSortableTableHeadersRow(6, st.pagThuKhoa, 1, 4)` (sort được theo SBD, Họ tên, Quê quán, Tổng điểm), `AlignAndRenderCenter` / `AlignAndRenderTextLeft`, `RenderCommonEmptyRow(6)`.
     - Giữ chiều cao gọn vừa khít (~70–145px) không cần thanh phân trang.
   - **Bảng 2 — `ThongKeTheoKhoaTable` (6 cột)**: `STT`, `Khoa`, `Trung tuyen`, `Diem TB`, `Thu khoa Khoa`, `Cao nhat`.
     - Dùng `GetCommonTableFlags()`, `RenderSortableTableHeadersRow(6, st.pagThongKeKhoa, 1, 5)` (sort được cả 5 cột dữ liệu), `AlignAndRenderCenter` / `AlignAndRenderTextLeft`, `RenderCommonEmptyRow(6)`.
     - Giữ nguyên hover tooltip chi tiết từng Khoa + danh sách đồng thủ khoa.
     - Gắn thanh phân trang `RenderCommonPaginationBar("pagThongKeKhoa", st.pagThongKeKhoa)` ở đáy cột trái (tự trừ chiều cao `CalcAvailHeight()` chuẩn).

## 3. Hướng kiểm thử
1. Mở màn hình `Thủ khoa & Thống kê`:
   - Kiểm tra giao diện 2 bảng cột trái có cùng style, căn lề, viền, kéo thả độ rộng cột và mũi tên sort trên header giống hệt bảng `Hồ sơ thí sinh` và `Tân sinh viên`.
   - Click sắp xếp từng cột trên cả 2 bảng (`SBD`, `Ho va Ten`, `Khoa`, `Trung tuyen`, `Diem TB`, `Cao nhat`...) → dữ liệu đảo chiều tăng/giảm đúng, mũi tên vàng hiển thị chính xác.
   - Rê chuột vào từng dòng bảng `Thống kê theo Khoa` → tooltip chi tiết vẫn hiển thị đầy đủ.
   - Kiểm tra thanh phân trang ở đáy bảng `Thống kê theo Khoa` hoạt động mượt mà (đổi số dòng/trang, nhảy trang).
2. **Biên dịch**: `build.bat --build-only` thành công không lỗi.
