# BUG-02: Cột bảng bị fix cứng độ rộng, không kéo thả mở rộng/thu hẹp được
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Bảng *Danh mục ngành* và toàn bộ các bảng dữ liệu trong `pbl2_MySQL/src/AppGUI.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng**: Ở bảng *Danh mục ngành* (và các bảng khác), khi nhập mã ngành dài (ví dụ `CongNgheThucPham`) hoặc tên dài, chữ bị cắt/khuất vì độ rộng cột bị khóa cố định, không kéo thả biên cột để mở rộng hay thu hẹp được.
- **Kết quả mong đợi**: Người dùng có thể kéo thả đường phân cách giữa các tiêu đề cột để mở rộng/thu hẹp độ rộng cột linh động trên toàn bộ các bảng dữ liệu; nếu tổng độ rộng vượt vùng nhìn thấy thì xuất hiện thanh cuộn ngang (`ScrollX`) để không bị khuất nội dung.

## 2. Giải pháp xử lý
- **Tệp sửa**: `pbl2_MySQL/src/AppGUI.cpp`.
- **Thiết kế**:
  1. Bổ sung `ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollX` vào cờ của toàn bộ các bảng dữ liệu (cả *Quản lý hồ sơ thí sinh* và 7 bảng dùng chung).
  2. Giữ độ rộng khởi tạo hợp lý (`WidthFixed` cho cột mã/số, `WidthStretch` cho cột tên chính; riêng cột `Ma Nganh` tăng độ rộng khởi tạo lên `125px` để hiển thị thoáng hơn ngay từ đầu).
  3. Khóa riêng cột `STT` và `Thao Tac` với `ImGuiTableColumnFlags_NoResize` để nút thao tác 3 icon luôn căn chuẩn 102px không bị vỡ bố cục.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Vào *Danh mục ngành*, rê chuột vào vạch chia phải của cột `Ma Nganh (PK)` và kéo sang phải | Con trỏ đổi thành mũi tên 2 chiều, cột giãn ra hiển thị trọn vẹn mã dài `CongNgheThucPham` |
| 2 | Kéo thu hẹp cột rồi kéo mở rộng vượt khung màn hình | Thanh cuộn ngang xuất hiện mượt mà, không vỡ chữ |
| 3 | Kiểm tra tương tự trên *Quản lý hồ sơ thí sinh* và các bảng danh mục / xét tuyển khác | Tất cả các cột dữ liệu đều kéo thả linh động được; cột `Thao Tac` vẫn gọn đẹp |

**Kết quả thực tế**: _(chưa triển khai)_
