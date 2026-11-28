# BUG-12: Sai trạng thái "Không đạt điểm sàn" do chỉ so sánh với điểm sàn chung mặc định thay vì điểm sàn riêng theo từng ngành
> **Trạng thái**: 🟡 IN_PROGRESS
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: _(đang xử lý)_
> **Liên quan**: `backend/service/NganhTheoKhoaHocService.*`, `backend/service/XetTuyenService.*`, `backend/service/BaoCaoService.cpp`, `backend/controller/QuanLyThiSinh.*`, `frontend/components/views/hoso/HoSoThiSinhView.cpp`, `frontend/components/views/hoso/ThiSinhModals.cpp`, `frontend/components/views/xettuyen/ThuKhoaPhoDiemView.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng & Bước tái hiện**:
  - Đổi điểm sàn tối thiểu (`diemSanToiThieu`) của ngành `CongNgheThucPham` (năm `2026`) từ `15.00` lên **`17.50`** và chạy lại xét tuyển.
  - Thí sinh `DUT102` (tổng điểm **17.00**, chỉ đăng ký NV1 = `CongNgheThucPham`) và `DUT103` (tổng điểm **15.00**, chỉ đăng ký NV1 = `CongNgheThucPham`) đã bị loại đúng khỏi ngành (chỉ tiêu còn `2 / 3`).
  - **Tuy nhiên các màn hình hiển thị sai trạng thái**:
    1. **Bảng Quản lý hồ sơ thí sinh (`HoSoThiSinhView.cpp`)**: Cột `Ket Qua` của `DUT102` và `DUT103` hiển thị **`Khong dat`** (màu xám) thay vì **`Khong dat diem san`** (màu cam).
    2. **Popup Chi tiết hồ sơ thí sinh (`ThiSinhModals.cpp`)**: Hiển thị `Ket Qua: KHONG TRUNG TUYEN` thay vì **`KHONG DAT DIEM SAN`**.
    3. **Popup Cập nhật & Thêm mới thí sinh (`ThiSinhModals.cpp`)**: Hiển thị `[OK] DU DIEU KIEN XET TUYEN (San >= 15.00 - Dang cho quet)` — luôn lấy điểm sàn chung mặc định (`15.00`) thay vì lấy điểm sàn thực tế của các ngành thí sinh đã chọn.
    4. **Thống kê & Xuất Excel (`XetTuyenService::tinhThongKeTrungTuyen`, `BaoCaoService::xuatDanhSachThiSinhExcel`)**: Cũng chỉ so sánh với `store.diemSanMacDinh` (`15.00`), làm lệch số liệu `truotDiemSan` vs `truotDiemChuan`.

- **Nguyên nhân gốc rễ**:
  - 6 vị trí trên Backend & Frontend đều kiểm tra `tongDiem < store.diemSanMacDinh` (`ql.getDiemSan()`), bỏ qua `diemSanToiThieu` cấu hình riêng theo từng ngành trong bảng `nganh_theo_khoa_hoc`.

- **Kết quả mong đợi**:
  - Điểm sàn để đánh giá điều kiện của thí sinh phải tính động theo **các ngành thí sinh đăng ký trong đúng năm tuyển sinh đó**:
    - Nếu thí sinh đăng ký 1..3 nguyện vọng → lấy `minDiemSan` là mức `diemSanToiThieu` thấp nhất trong các ngành đã đăng ký (fallback `store.diemSanMacDinh` nếu chưa đăng ký NV nào hoặc ngành chưa có cấu hình).
    - Nếu `tongDiem + 1e-9 < minDiemSan` (không đạt sàn của **bất kỳ** nguyện vọng nào đã đăng ký) → trạng thái là **`Khong dat diem san`** (màu cam) đồng bộ trên Bảng Hồ sơ, Popup Chi tiết, Popup Thêm/Sửa, Thống kê và file Excel.
    - Trên Popup Thêm/Sửa: khi người dùng đổi chọn NV1/NV2/NV3 hoặc sửa điểm, dòng trạng thái cập nhật ngay theo `minDiemSan` thực tế của các ngành đang chọn (hiển thị đúng số điểm sàn ngành, VD `17.50`, không còn cố định `15.00`).

## 2. Giải pháp xử lý
Tuân thủ chặt kiến trúc **Fat Service – Thin Controller**:
1. **`backend/service/NganhTheoKhoaHocService.h/.cpp`**:
   - Bổ sung `double layDiemSan(int namTuyenSinh, const string& maNganh) const` (trả về `diemSanToiThieu` của ngành trong năm đó, fallback `store.diemSanMacDinh`).
2. **`backend/service/XetTuyenService.h/.cpp`**:
   - Bổ sung 2 hàm nghiệp vụ tập trung:
     - `bool kiemTraDatDiemSanTheoNganh(int namTuyenSinh, double tongDiem, const Vector<string>& dsMaNganh, double& outMinDiemSan) const`
     - `bool kiemTraDatDiemSanThiSinh(const ThiSinh& ts, double& outMinDiemSan) const`
   - Cập nhật `chayThuatToanXetTuyenVaChotDiemChuan`: bỏ điều kiện chặn cứng `ts.tinhTongDiem() < store.diemSanMacDinh` ở đầu pha A (để mỗi nguyện vọng tự kiểm tra chính xác theo `trackers[trIdx].diemSanToiThieu` của ngành đó, hỗ trợ cả trường hợp có ngành đặt sàn thấp hơn hoặc cao hơn sàn mặc định).
   - Cập nhật `tinhThongKeTrungTuyen`: dùng `kiemTraDatDiemSanThiSinh(ts, minSan)` để phân loại chính xác `truotDiemSan` vs `truotDiemChuan`.
3. **`backend/controller/QuanLyThiSinh.h/.cpp`** (Thin Controller):
   - Expose wrapper mỏng `layDiemSanNganh(nam, maNganh)`, `kiemTraDatDiemSanTheoNganh(...)`, `kiemTraDatDiemSanThiSinh(...)` gọi trực tiếp sang Service.
4. **`backend/service/BaoCaoService.cpp`**:
   - Cập nhật `xuatDanhSachThiSinhExcel` dùng `XetTuyenService::kiemTraDatDiemSanThiSinh` thay cho `ts.tinhTongDiem() < store.diemSanMacDinh`.
5. **`frontend/components/views/hoso/HoSoThiSinhView.cpp`**:
   - Cột `Ket Qua`: dùng `!ql.kiemTraDatDiemSanThiSinh(ts, minSan)` để hiển thị `AdmissionConst::KET_QUA_KHONG_DAT_SAN` (màu cam).
6. **`frontend/components/views/hoso/ThiSinhModals.cpp`**:
   - **Popup Thêm mới & Cập nhật**: gom các `maNganh` đang chọn (`formNV1`, `formNV2`, `formNV3`), gọi `ql.kiemTraDatDiemSanTheoNganh(namTS, tongDiem, dsNganhChon, minSan)` để hiển thị đúng mức sàn thực tế (`17.50`, `15.00`, ...).
   - **Popup Chi tiết**: dùng `ql.kiemTraDatDiemSanThiSinh(sel, minSan)` → hiển thị `KHONG DAT DIEM SAN (San toi thieu NV: %.2f)` màu cam.
7. **`frontend/components/views/xettuyen/ThuKhoaPhoDiemView.cpp`**:
   - Cập nhật nhãn dòng thống kê thành `"  - Khong dat diem san nganh:"` (vì mỗi ngành có thể có điểm sàn khác nhau, không còn 1 con số cố định).

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi | Kết quả thực tế |
| :-- | :-- | :-- | :-- |
| 1 | Đặt `diemSanToiThieu = 17.50` cho `CongNgheThucPham` (năm 2026) và chạy lại xét tuyển | `CongNgheThucPham` trúng `2 / 3` (`DUT106`, `DUT101`), điểm chuẩn `21.00`. | **PASS** (`CongNgheThucPham`: `diemSan=17.50`, `diemChuanChot=21.00`, 2/3) |
| 2 | Kiểm tra cột `Ket Qua` bảng Hồ sơ thí sinh cho `DUT102` (17.00đ) và `DUT103` (15.00đ) | Cả hai đều hiển thị **`Khong dat diem san`** (màu cam), không còn là `Khong dat`. | _(Đang chờ đệ tử kiểm thử trên GUI)_ |
| 3 | Mở Popup **Chi tiết** của `DUT102` | Hiển thị `Tong Diem: 17.00 | Ket Qua: KHONG DAT DIEM SAN (San toi thieu NV: 17.50)` màu cam. | _(Đang chờ đệ tử kiểm thử trên GUI)_ |
| 4 | Mở Popup **Cập nhật** của `DUT102` (NV1 = `CongNgheThucPham`) | Hiển thị `[!] KHONG DAT DIEM SAN (Toi thieu 17.50 - Khong du dieu kien)` màu cam. Nếu chọn thêm NV2 = `CongNgheSinhHoc` (sàn `15.00`) → lập tức đổi sang `[OK] DU DIEU KIEN XET TUYEN (San >= 15.00 - Dang cho quet)` màu xanh! | _(Đang chờ đệ tử kiểm thử trên GUI)_ |
| 5 | Kiểm tra tab **Thủ khoa & Thống kê** | `DUT102` và `DUT103` được tính vào nhóm **Không đạt điểm sàn** (tăng đúng +2 so với trước). | _(Đang chờ đệ tử kiểm thử trên GUI)_ |
