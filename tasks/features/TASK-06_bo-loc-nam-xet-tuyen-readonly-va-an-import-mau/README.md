# TASK-06: Bộ lọc Năm tuyển sinh (Read-only cho khóa cũ) & Gỡ nút Import mẫu trên nhóm Xét tuyển - Thống kê
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: `AdmissionHeader.cpp`, `DiemChuanView.cpp`, `TanSinhVienView.cpp`, `ThuKhoaPhoDiemView.cpp`, `FormControls.h/.cpp`, `AppUIState.h`, `XetTuyenService.h/.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  1. Cả 3 màn hình nhóm *Xét tuyển & Thống kê* (*Điểm chuẩn & Chỉ tiêu*, *Tân sinh viên & Lớp SH*, *Thủ khoa & Thống kê*) đang fix cứng hiển thị theo năm hiện hành (`ql.getNamTuyenSinhHienHanh()`), chưa có bộ lọc theo Năm tuyển sinh như màn hình *Quản lý hồ sơ thí sinh*.
  2. Màn hình *Quản lý hồ sơ thí sinh* (`HoSoThiSinhView.cpp`) dù đã có bộ lọc Năm nhưng **chưa ẩn nút `[+] Them moi`** (và nút Sửa/Xóa dòng) khi chọn năm khác năm hiện hành (VD: chọn `2018`).
  3. Hai màn hình *Điểm chuẩn & Chỉ tiêu* và *Tân sinh viên & Lớp SH* vẫn đang hiện nút `[+] Import du lieu mau` không cần thiết (thực tế code bên trong chỉ reload DB, không có ý nghĩa nghiệp vụ vì dữ liệu kết quả xét tuyển được sinh ra từ thuật toán).
- **Mục tiêu**:
  1. Bổ sung **bộ lọc Năm tuyển sinh** (dùng chung component popup chọn năm giống *Hồ sơ thí sinh*) ngay trên thanh điều khiển chung `AdmissionHeader.cpp` áp dụng đồng bộ cho cả 3 màn hình nhóm *Xét tuyển & Thống kê*.
  2. Áp dụng thống nhất **Chế độ Chỉ xem (Read-only)** trên **CẢ *Quản lý hồ sơ thí sinh* LẪN 3 màn hình *Xét tuyển & Thống kê*** khi năm đang lọc **khác năm tuyển sinh hiện hành** (`selectedYear != ql.getNamTuyenSinhHienHanh()`):
     - **Ẩn nút** `[ >> CHAY XET TUYEN & CHOT DIEM CHUAN DUT << ]` (hiện nhãn chú thích chế độ xem lịch sử).
     - **Ẩn nút** `[+] Them moi` (và `[+] Import du lieu mau` trên *Hồ sơ thí sinh*) trên toolbar — vẫn giữ `[ Xuat Excel ]`.
     - **Ẩn 2 nút Sửa & Xóa** trên từng dòng dữ liệu, **chỉ giữ nút Xem chi tiết**.
  3. **Ẩn hẳn nút `[+] Import du lieu mau`** trên cả 3 màn hình nhóm *Xét tuyển & Thống kê* (`cfg.showImport = false`), chỉ giữ trên *Hồ sơ thí sinh* (khi đang ở năm hiện hành) và các màn hình *Danh mục hệ thống*.
  4. Bổ sung lọc theo năm cho `getDanhSachThuKhoa(int namTuyenSinh)` trong `XetTuyenService` để bảng Thủ khoa đồng bộ 100% với năm đang chọn.

## 2. Giải pháp xử lý
1. **Backend (`XetTuyenService` + `QuanLyThiSinh`)**:
   - Mở rộng `getDanhSachThuKhoa(int namTuyenSinh = 0) const` (khi `namTuyenSinh > 0` chỉ tìm thủ khoa thuộc khóa đó; `0` tìm trên toàn bộ các khóa).
2. **Frontend — Shared Component & State**:
   - Thêm `int filterXetTuyenNam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;` vào `frontend/AppUIState.h`.
   - Tách hàm dùng chung `RenderYearPickerButton(const char* popupId, int& selectedYear, int currentSystemYear, bool allowAll = true)` vào `frontend/components/dungchung/FormControls.h/.cpp` (tái sử dụng cho `AdmissionHeader.cpp`).
3. **Frontend — Nhóm Xét tuyển & Thống kê**:
   - `HoSoThiSinhView.cpp`:
     - Khi `filterNam != ql.getNamTuyenSinhHienHanh()`: ẩn nút `[+] Them moi` và `[+] Import du lieu mau` (tự tính lại `rightBtnWidth` để `[ Xuat Excel ]` vẫn căn phải đẹp); trên từng dòng dữ liệu chỉ hiện nút Xem chi tiết khi `filterNam != ql.getNamTuyenSinhHienHanh()` hoặc `ts.getNamTuyenSinh() != ql.getNamTuyenSinhHienHanh()`.
   - `AdmissionHeader.cpp`:
     - Đặt bộ lọc Năm tuyển sinh ngay trên thanh header (đổi năm tự reset `pagDiemChuan` và `pagTanSV` về trang 1).
     - Chỉ hiển thị nút `[ >> CHAY XET TUYEN & CHOT DIEM CHUAN DUT << ]` khi `st.filterXetTuyenNam == ql.getNamTuyenSinhHienHanh()`; nếu khác thì hiển thị nhãn `[Che do chi xem lich su]`.
   - `DiemChuanView.cpp`:
     - Lọc bảng & xuất Excel theo `st.filterXetTuyenNam` (`0` = tất cả các năm, `> 0` = đúng năm chọn).
     - Đặt `cfgDCN.showAdd = isCurrentYear; cfgDCN.showImport = false;`.
     - Gọi `RenderCommonActionCell(rId, onView, onEdit, onDelete, true, isCurrentYear, isCurrentYear);`.
   - `TanSinhVienView.cpp`:
     - Lọc bảng & xuất Excel theo `st.filterXetTuyenNam`.
     - Đặt `cfgTSV.showAdd = isCurrentYear; cfgTSV.showImport = false;`.
     - Gọi `RenderCommonActionCell(rId, onView, onEdit, onDelete, true, isCurrentYear, isCurrentYear);`.
   - `ThuKhoaPhoDiemView.cpp`:
     - Truyền `st.filterXetTuyenNam` vào cả `ql.getDanhSachThuKhoa(namLoc)` và `ql.tinhThongKeTrungTuyen(namLoc)`.
4. Biên dịch `build.bat --build-only` đảm bảo 0 lỗi.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Vào 3 màn hình *Xét tuyển & Thống kê* ở năm hiện hành (`2026`) | Có bộ lọc Năm (mặc định `2026`), thấy nút *Chạy xét tuyển*, thấy nút `[+] Them moi`, thấy đủ 3 nút Xem/Sửa/Xóa; **không còn** nút `[+] Import du lieu mau` |
| 2 | Đổi bộ lọc Năm sang năm khác (VD: `2025` hoặc `Tat ca cac nam`) | Nút *Chạy xét tuyển* biến mất (hiện nhãn chỉ xem); nút `[+] Them moi` ẩn; từng dòng chỉ còn duy nhất nút **Xem chi tiết** (ẩn Sửa & Xóa); dữ liệu 3 màn hình (Điểm chuẩn, Tân SV, Thủ khoa & Tỷ lệ) lọc đúng theo năm chọn |
| 3 | Kiểm tra *Hồ sơ thí sinh* và các màn hình *Danh mục hệ thống* | Vẫn giữ nguyên nút `[+] Import du lieu mau` như trước |

**Kết quả thực tế**:
- Đã mở rộng `XetTuyenService::getDanhSachThuKhoa(int namTuyenSinh = 0)` và ủy quyền qua `QuanLyThiSinh`.
- Đã thêm `filterXetTuyenNam` trong `AppUIState.h` và component dùng chung `RenderYearPickerButton(...)` trong `FormControls.h/.cpp`.
- Đã áp dụng bộ lọc Năm + chế độ Read-only đồng bộ cho **4 màn hình** (`HoSoThiSinhView`, `AdmissionHeader` + `DiemChuanView`, `TanSinhVienView`, `ThuKhoaPhoDiemView`): ẩn nút Chạy xét tuyển, ẩn `[+] Them moi`, ẩn nút Sửa/Xóa dòng khi chọn năm khác năm hiện hành.
- Đã ẩn nút `[+] Import du lieu mau` khỏi nhóm *Xét tuyển & Thống kê* (`DiemChuanView`, `TanSinhVienView`).
- Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**. Chờ đệ tử kiểm thử.
