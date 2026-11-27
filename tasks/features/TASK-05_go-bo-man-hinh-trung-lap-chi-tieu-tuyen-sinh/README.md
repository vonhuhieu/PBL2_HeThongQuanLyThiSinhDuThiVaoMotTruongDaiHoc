# TASK-05: Gỡ bỏ màn hình trùng lặp "Chỉ tiêu tuyển sinh" (gộp vào "Điểm chuẩn & Chỉ tiêu")
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: Nhóm *Xét tuyển & Thống kê* (`DiemChuanView.cpp`) và *Danh mục hệ thống* (`ChiTieuView.cpp`, `SidebarComponent.cpp`).

## 1. Mô tả yêu cầu
- **Hiện trạng**: Hai màn hình *Điểm chuẩn & Chỉ tiêu* (`DiemChuanView`) và *Chỉ tiêu tuyển sinh* (`ChiTieuView`) đều thao tác CRUD trên cùng 1 bảng `nganh_theo_khoa_hoc` và dùng chung cùng bộ modal, gây trùng lặp ~90% chức năng.
- **Mục tiêu (Phương án 1)**: Gỡ bỏ hoàn toàn màn hình *Chỉ tiêu tuyển sinh* ở nhóm *Danh mục hệ thống*, giữ duy nhất màn hình *Điểm chuẩn & Chỉ tiêu* ở nhóm *Xét tuyển & Thống kê* (đầy đủ Thêm/Sửa/Xóa/Xem/Xuất Excel + cột Đã trúng + nút Chạy xét tuyển).

## 2. Giải pháp xử lý
1. Xóa 2 file `frontend/components/views/danhmuc/ChiTieuView.h` và `ChiTieuView.cpp`.
2. Gỡ `PAGE_DM_CHITIEU` khỏi `SidebarComponent.h`, `SidebarComponent.cpp`, và `AppGUI.cpp`.
3. Gỡ các biến state thừa `searchNTK`, `filterNTKKhoa`, `pagNTK` khỏi `AppUIState.h`.
4. Trong `DanhMucModals.cpp`, đổi `st.pagNTK.resetToFirstPage()` → `st.pagDiemChuan.resetToFirstPage()` (nếu chưa gọi).
5. Gỡ `ChiTieuView.cpp` khỏi `build.bat` và biên dịch kiểm tra 0 lỗi.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Kiểm tra Sidebar nhóm *Danh mục hệ thống* | Không còn mục *Chỉ tiêu tuyển sinh*, chỉ còn: Khoa, Danh mục ngành, Tỉnh/TP, Giới tính, Tham số & Cấu hình |
| 2 | Vào *Điểm chuẩn & Chỉ tiêu*, thử Thêm / Sửa / Xóa chỉ tiêu | Mọi thao tác hoạt động bình thường, thêm/sửa xong tự về trang 1 |
| 3 | Biên dịch `build.bat --build-only` | Exit code 0, 0 lỗi |

**Kết quả thực tế**: Đã xóa `ChiTieuView.h/.cpp`, gỡ `PAGE_DM_CHITIEU` khỏi `SidebarComponent` & `AppGUI`, dọn state thừa trong `AppUIState.h`, cập nhật `DanhMucModals.cpp` & `build.bat`. Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**. Chờ đệ tử kiểm thử.
