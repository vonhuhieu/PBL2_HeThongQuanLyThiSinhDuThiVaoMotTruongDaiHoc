# BUG-11: Trùng Mã Sinh Viên DUT (`maSinhVien`) giữa các ngành cùng trực thuộc một Khoa
> **Trạng thái**: 🟡 IN_PROGRESS
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: _(đang xử lý)_
> **Liên quan**: `backend/service/XetTuyenService.cpp` (`tuDongXepLopSinhHoatDUT`, `sinhMaSinhVienDUT`).

## 1. Mô tả yêu cầu
- **Hiện trạng & Bước tái hiện**:
  - Khoa Hóa (`HOA`, `maKhoaTheoChuanDUT = "107"`) có 2 ngành: `CongNgheSinhHoc` và `CongNgheThucPham`.
  - Sau khi chạy xét tuyển năm `2026`:
    - `DUT105` trúng tuyển `CongNgheSinhHoc` → được cấp MSSV **`107260001`**.
    - `DUT106` trúng tuyển `CongNgheThucPham` → cũng được cấp MSSV **`107260001`** (trùng hoàn toàn!).
- **Nguyên nhân gốc rễ**:
  - Trong `XetTuyenService::tuDongXepLopSinhHoatDUT(int namTuyenSinh)` (dòng 247–291), vòng lặp duyệt theo từng ngành và dùng `int sttTrongNganh = j + 1;` → mỗi ngành cùng Khoa lại reset số thứ tự về `0001`, khiến các ngành chung `maKhoaTheoChuanDUT` sinh trùng MSSV `[MaKhoaDUT][Khoa2So][STT4So]`.
- **Kết quả mong đợi**:
  - Mã Sinh Viên DUT phải **duy nhất 100% toàn khoa và toàn trường** trong mỗi năm tuyển sinh.
  - Ví dụ với Khoa Hóa (`107`, khóa `26`): `DUT105` → `107260001`, `DUT106` → `107260002`, `DUT101` → `107260003` (STT tăng liên tục theo từng `maKhoaTheoChuanDUT`).

## 2. Giải pháp xử lý
- Sửa `XetTuyenService::tuDongXepLopSinhHoatDUT(int namTuyenSinh)` trong `backend/service/XetTuyenService.cpp`:
  - Khai báo bộ đếm STT theo từng mã khoa chuẩn DUT (`Vector<pair<string, int>>` hoặc struct `KhoaCounter { string maKhoaDUT; int nextStt; }` dùng `Vector<T>`).
  - Khi duyệt các ngành trong năm `namTuyenSinh`, với mỗi thí sinh trúng tuyển thuộc ngành có mã khoa `maKhoaDUT`:
    - Lấy và tăng bộ đếm `nextStt` tương ứng với `maKhoaDUT` đó (khởi tạo từ `1`).
    - Sinh MSSV bằng `sinhMaSinhVienDUT(maKhoaDUT, namTuyenSinh, sttTrongKhoa)`.
  - Logic phân lớp sinh hoạt (`tenLop = khoaHaiSo + tienTo + lopIndex`, Fair Remainder Distribution) vẫn giữ nguyên theo từng ngành.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi | Kết quả thực tế |
| :-- | :-- | :-- | :-- |
| 1 | Chạy xét tuyển năm `2026` khi Khoa Hóa có thí sinh trúng tuyển ở cả 2 ngành `CongNgheSinhHoc` và `CongNgheThucPham` | `DUT105`, `DUT106`, `DUT101` lần lượt có MSSV khác nhau: `107260001`, `107260002`, `107260003` (không trùng). | **PASS** (`DUT105`: `107260001`, `DUT106`: `107260002`, `DUT101`: `107260003`) |
| 2 | Kiểm tra Khoa CNTT (`102`) với nhiều ngành (`7480201`, `7480201A`, `7480201B`) | Toàn bộ sinh viên trúng tuyển các ngành CNTT có MSSV liên tục `102260001`..`102260097`, không trùng. | **PASS** |
| 3 | Truy vấn SQL kiểm tra trùng `maSinhVien` toàn bảng `thisinh` năm `2026` | `SELECT maSinhVien, COUNT(*) FROM thisinh WHERE namTuyenSinh=2026 AND maSinhVien IS NOT NULL GROUP BY maSinhVien HAVING COUNT(*) > 1` trả về **0 dòng**. | **PASS** (0 dòng trùng) |
| 4 | Kiểm thử trên giao diện GUI (`QuanLyThiSinh_PBL2.exe`) | Hiển thị MSSV duy nhất trên tab Quản lý hồ sơ & Tân sinh viên | _(Đang chờ đệ tử kiểm thử & xác nhận)_ |
