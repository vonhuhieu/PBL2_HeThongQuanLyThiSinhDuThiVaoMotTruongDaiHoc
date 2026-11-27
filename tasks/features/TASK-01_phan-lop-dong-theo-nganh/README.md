# TASK-01: Phân lớp sinh hoạt động theo từng ngành
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 24/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Kế hoạch gốc xem [implementation_plan.md](../../../pbl2_MySQL/implementation_plan.md)

## 1. Mô tả yêu cầu
- **Hiện trạng**: Chỉ tiêu (`chiTieu`) đã cấu hình động theo ngành, nhưng sĩ số lớp sinh hoạt dùng tham số toàn cục `siSoLopChuan = 30` cho mọi ngành → không hợp lý.
- **Mục tiêu**: Cấu hình động **số lớp sinh hoạt (`soLop`) cho từng ngành theo từng khóa**; chia đều sinh viên trúng tuyển vào các lớp, giải quyết bài toán số dư.
- **Tiêu chuẩn đầu ra**:
  - Có cột `soLop` ở bảng `nganh_theo_khoa_hoc` và thuộc tính `soLop` ở struct `NganhTheoKhoaHoc` (khớp 100%, lowerCamelCase).
  - Chênh lệch sĩ số giữa các lớp của cùng ngành tối đa 1 sinh viên.
  - Nếu số trúng tuyển < số lớp quy hoạch → tự gom về 1 lớp; cán bộ vẫn có thể sửa `soLop` thủ công và hệ thống tự phân lớp lại.
  - UI thêm/sửa/xem/xuất Excel đều có `soLop`.

## 2. Giải pháp xử lý
- **Thuật toán Fair Remainder Distribution**: `baseSize = N / K`, `remainder = N % K`; `remainder` lớp đầu nhận `baseSize + 1`, các lớp còn lại nhận `baseSize`. Nếu `N < K` thì `K = 1`.
- **Schema**: `ALTER TABLE nganh_theo_khoa_hoc ADD COLUMN soLop INT NOT NULL DEFAULT 1 AFTER chiTieu;` (đã cập nhật `sql/01_create_database.sql`, `sql/04_seed_khoa_nganh.sql`).
- **Backend** (`DUTModels.h`, `QuanLyThiSinh.h/.cpp`): thêm `soLop`; `laySoLopCuaNganh`, `capNhatChiTieuSoLopVaDiemSan` (tự phân lớp lại sau khi cập nhật); đọc/ghi MySQL có `soLop`; viết lại `tuDongXepLopSinhHoatDUT`.
- **UI** (`AppGUI.cpp`): cột/ô nhập `soLop` ở Tab 2 (Bảng 6), Tab 3.1 (kèm tooltip phân bổ và cảnh báo N < K), Tab 4.3; modal Thêm/Sửa/Xem; Excel xuất có `soLop`.
- **Lưu ý còn tồn**: tham số `siSoLopChuan` toàn cục vẫn còn trong hệ thống (không còn dùng cho phân lớp) — cân nhắc gỡ ở task sau.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | 120 sv, 3 lớp | 40 / 40 / 40 |
| 2 | 130 sv, 3 lớp | 44 / 43 / 43 |
| 3 | 125 sv, 4 lớp | 32 / 31 / 31 / 31 |
| 4 | 58 sv, 1 lớp | cả 58 sv vào lớp 1 |
| 5 | 2 sv, quy hoạch 3 lớp | tự gom 1 lớp, tooltip cảnh báo màu cam |
| 6 | Sau xét tuyển, sửa `soLop` 3 → 1 ở Tab 3.1 | sinh viên của ngành được phân lại về 1 lớp |
| 7 | Tắt/mở lại app | `soLop` giữ nguyên (đọc từ MySQL) |
| 8 | Thêm ngành mới có `soLop`, xuất Excel Tab 2/3/4 | cột `soLop` hiển thị đúng |

**Kết quả thực tế**: _(đệ tử điền sau khi kiểm thử)_. Build gần nhất: `QuanLyThiSinh_PBL2.exe` (27/11/2026).
