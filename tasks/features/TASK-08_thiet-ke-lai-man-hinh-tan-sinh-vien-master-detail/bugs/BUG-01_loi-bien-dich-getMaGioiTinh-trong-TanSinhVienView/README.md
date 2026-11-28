# BUG-01: Lỗi biên dịch `ThiSinh` không có phương thức `getMaGioiTinh` trong `TanSinhVienView.cpp`
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: [TASK-08](../../README.md)

## 1. Mô tả yêu cầu
- **Hiện trạng / Lỗi thực tế**: Khi chạy `build.bat` biên dịch chương trình sau khi triển khai `TASK-08`, trình biên dịch `g++` báo lỗi tại `frontend/components/views/xettuyen/TanSinhVienView.cpp` dòng 373 và 374:
  ```text
  error: 'const class ThiSinh' has no member named 'getMaGioiTinh'
  ```
- **Nguyên nhân**: Lớp cơ sở `Nguoi` (mà `ThiSinh` kế thừa) định nghĩa getter là `getGioiTinh()` (lưu mã giới tính chuẩn hóa `"NAM"` / `"NU"` / `"KHAC"`), không có hàm `getMaGioiTinh()`.
- **Kết quả mong đợi**: Biên dịch thành công không lỗi và thanh Mini Stats Strip đếm chính xác số lượng `Nam / Nu`.

## 2. Giải pháp xử lý
- Sửa file [TanSinhVienView.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/views/xettuyen/TanSinhVienView.cpp#L373-L375):
  - Đổi `ts.getMaGioiTinh()` sang `Utils::toUpper(ts.getGioiTinh())` rồi so sánh với `AdmissionConst::GT_NAM` và `AdmissionConst::GT_NU`.

## 3. Hướng kiểm thử
1. Chạy `build.bat --build-only` tại thư mục `pbl2_MySQL`: phải biên dịch thành công (exit code 0), không còn lỗi tại `TanSinhVienView.cpp`.
2. Mở ứng dụng, vào màn hình `Tân sinh viên & Lớp SH` → kiểm tra thanh Mini Stats Strip hiển thị đúng số lượng `Nam / Nu` khi chọn `Tất cả Tân sinh viên`, chọn từng Khoa, Ngành hoặc Lớp sinh hoạt.
