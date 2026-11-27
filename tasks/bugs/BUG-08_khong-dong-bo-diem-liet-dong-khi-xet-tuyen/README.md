# BUG-08: Ngưỡng điểm liệt cấu hình động không được áp dụng khi chạy xét tuyển & chốt điểm chuẩn
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: `backend/service/XetTuyenService.cpp`, `backend/service/BaoCaoService.cpp`, `backend/entity/ThiSinh.h`.

## 1. Mô tả yêu cầu
- **Các bước tái hiện**:
  1. Vào màn hình *Tham số & Cấu hình*, đổi **Ngưỡng Điểm Liệt Môn Thi** từ `1.00` lên `2.00` và bấm `[ Luu Cau Hinh He Thong ]`.
  2. Chỉnh điểm một thí sinh trước đó đã trúng tuyển (VD: `DUT103`, `DUT101`) sao cho có 1 môn bằng `2.00` (bị điểm liệt theo cấu hình mới `<= 2.00`).
  3. Chạy lại thuật toán **Chạy Xét Tuyển & Chốt Điểm Chuẩn**.
- **Kết quả thực tế**: Thí sinh có môn `2.00` vẫn giữ trạng thái `TRUNG TUYEN (NV1)`.
- **Kết quả mong đợi**: Khi cấu hình điểm liệt là `2.00` và chạy lại xét tuyển, toàn bộ thí sinh có bất kỳ môn nào `<= 2.00` phải bị loại khỏi danh sách trúng tuyển (xóa `nganhTrungTuyen`, `nguyenVongTrungTuyen = 0`, `maSinhVien = ""`, `lopSinhHoat = ""`, trạng thái `Diem liet`).

## 2. Giải pháp xử lý
- **Nguyên nhân gốc**:
  - Tại `backend/service/XetTuyenService.cpp:63`, hàm chạy xét tuyển gọi `ts.kiemTraDiemLiet()` **không truyền tham số**, nên C++ tự lấy giá trị mặc định `AdmissionConst::DIEM_LIET` (`1.00`) thay vì ngưỡng động `store.diemLietHienTai` (`2.00`)!
  - Tương tự tại `XetTuyenService.cpp:211` (`getDanhSachTrungTuyen`) và `BaoCaoService.cpp:273, 431, 445` đều đang gọi `kiemTraDiemLiet()` / `xetTrungTuyen(diemChuan)` thiếu tham số `store.diemLietHienTai`.
- **Cách sửa**:
  1. `backend/service/XetTuyenService.cpp`:
     - Dòng 63: đổi `ts.kiemTraDiemLiet()` → `ts.kiemTraDiemLiet(store.diemLietHienTai)`.
     - Dòng 211: đổi `xetTrungTuyen(diemChuan)` → `xetTrungTuyen(diemChuan, store.diemLietHienTai)`.
  2. `backend/service/BaoCaoService.cpp`:
     - Dòng 273, 445: đổi `ts.kiemTraDiemLiet()` → `ts.kiemTraDiemLiet(store.diemLietHienTai)`.
     - Dòng 431: đổi `ts.xetTrungTuyen(diemChuan)` → `ts.xetTrungTuyen(diemChuan, store.diemLietHienTai)`.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Cấu hình điểm liệt = `2.00`, lưu cấu hình, chạy lại xét tuyển | Thí sinh có môn `<= 2.00` (VD: `DUT103`, `DUT101` có Hóa = `2.00`) lập tức bị loại, hiển thị trạng thái `Diem liet`, không còn lớp SH & MSSV |
| 2 | Đổi lại điểm liệt = `1.00`, chạy lại xét tuyển | Các thí sinh có môn `2.00` (và đủ tổng điểm) được xét trúng tuyển lại bình thường |
| 3 | Xuất báo cáo Excel / TXT khi điểm liệt = `2.00` | Cột Kết quả trong báo cáo ghi đúng `Diem liet` theo ngưỡng động `2.00` |

**Kết quả thực tế**: Đã truyền đầy đủ `store.diemLietHienTai` vào toàn bộ lời gọi `kiemTraDiemLiet(...)` và `xetTrungTuyen(...)` trong `XetTuyenService.cpp` và `BaoCaoService.cpp`. Biên dịch `build.bat --build-only`: **Pass (0 lỗi)**. Chờ đệ tử kiểm thử.
