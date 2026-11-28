# BUG-10: Lỗi thuật toán xét tuyển ưu tiên thứ tự nguyện vọng (NV1) thay vì điểm số — thí sinh điểm cao NV2 bị rớt trước thí sinh điểm thấp NV1
> **Trạng thái**: 🟡 IN_PROGRESS
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: _(đang xử lý)_
> **Liên quan**: `backend/service/XetTuyenService.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng & Bước tái hiện (dữ liệu thực tế trên DB)**:
  - Ngành `CongNgheSinhHoc` (chỉ tiêu `1`): `DUT105` (25.00đ, NV1) trúng tuyển → hết chỉ tiêu, điểm chuẩn `25.00`.
  - Ngành `CongNgheThucPham` (chỉ tiêu `3`): có `DUT101` (21.00đ, NV1), `DUT102` (17.00đ, NV1), `DUT103` (15.00đ, NV1).
  - Thí sinh `DUT106` đạt **24.00 điểm**, đăng ký:
    - NV1: `CongNgheSinhHoc`
    - NV2: `CongNgheThucPham`
    - NV3: `7520216` (Kỹ thuật Điều khiển & Tự động hóa)
  - **Kết quả thực tế (SAI)**: Sau khi chạy xét tuyển, `DUT106` (24.00đ) bị đánh rớt cả NV1 lẫn NV2 (`CongNgheThucPham` có điểm chuẩn chỉ `15.00`) và bị đẩy xuống trúng tuyển NV3 (`7520216`).
  - **Kết quả mong đợi (ĐÚNG theo quy chế Bộ GD&ĐT)**: Mọi nguyện vọng vào cùng một ngành phải được xét **bình đẳng theo điểm số từ cao xuống thấp**. `DUT106` (24.00đ, NV2) phải **trúng tuyển `CongNgheThucPham` (NV2)** cùng với `DUT101` (21.00đ, NV1) và `DUT102` (17.00đ, NV1); điểm chuẩn `CongNgheThucPham` chốt là **`17.00`**; còn `DUT103` (15.00đ, NV1) bị đẩy xuống xét tiếp NV2/NV3 của mình (nếu không có thì trượt).

- **Nguyên nhân gốc rễ (`backend/service/XetTuyenService.cpp`, dòng 58–89)**:
  - Vòng lặp hiện tại đặt `for (int round = 1..3)` **ở ngoài**, `for (thiSinh)` **ở trong**:
    ```cpp
    for (int round = 1; round <= AdmissionConst::MAX_NGUYEN_VONG; ++round) {
        for (size_t i = 0; i < store.dsThiSinh.size(); ++i) { ... }
    }
    ```
  - Cách duyệt này xét hết NV1 của **toàn bộ thí sinh** (kể cả thí sinh chỉ 15.00 điểm) trước khi xét đến NV2 của thí sinh 24.00 điểm → làm cạn chỉ tiêu ngành bằng thí sinh điểm thấp đặt NV1.

## 2. Giải pháp xử lý
- **Áp dụng Thuật toán Lọc ảo Gale-Shapley (Deferred Acceptance) kết hợp Tiêu chí phụ chuẩn DUT** trong `XetTuyenService::chayThuatToanXetTuyenVaChotDiemChuan` (đã chốt Phương án 1):
  1. **Quy tắc xếp hạng ứng viên trong mỗi ngành (`cmpUngVienDUT`, so sánh số thực với ngưỡng `1e-9`)**:
     - Tiêu chí chính: **Tổng điểm 3 môn** giảm dần (`diemToan + diemLy + diemHoa`).
     - Tiêu chí phụ 1: **Điểm Toán** giảm dần (môn cốt lõi khối A00 ĐH Bách khoa).
     - Tiêu chí phụ 2: **Thứ tự nguyện vọng** tăng dần (`NV1` ưu tiên hơn `NV2`, `NV2` ưu tiên hơn `NV3`).
     - Tiêu chí phụ 3: **Điểm Lý** giảm dần → **Điểm Hóa** giảm dần → **SBD** tăng dần.
  2. **Vòng lặp lọc ảo hội tụ (`while (coThayDoi)`)**:
     - **Pha Đề xuất (Propose)**: Mỗi thí sinh đủ điều kiện (không điểm liệt `store.diemLietHienTai`, tổng điểm $\ge$ `store.diemSanMacDinh`) chưa được ngành nào giữ tạm sẽ nộp vào nguyện vọng ưu tiên cao nhất kế tiếp (`nextRound` từ `1 → MAX_NGUYEN_VONG`). Nếu ngành không đạt điểm sàn hoặc chỉ tiêu $\le 0$ thì đánh dấu `KHONG TRUNG TUYEN` và chuyển ngay sang nguyện vọng sau.
     - **Pha Lọc chỉ tiêu (Defer / Reject)**: Mỗi ngành có số ứng viên đang giữ vượt `chiTieu` sẽ sắp xếp danh sách bằng `Vector::sort(cmpUngVienDUT)`, giữ lại đúng `chiTieu` ứng viên dẫn đầu và loại các ứng viên dư ra (`KHONG TRUNG TUYEN`, đẩy sang xét `thuTuNV + 1` ở vòng kế tiếp).
     - Dừng khi không còn ứng viên nào bị loại thêm (hội tụ tuyệt đối).
  3. **Chốt kết quả & Điểm chuẩn**:
     - Các ứng viên còn lại trong mỗi ngành chính thức `TRUNG TUYEN`, cập nhật `nganhTrungTuyen` và `nguyenVongTrungTuyen`.
     - Điểm chuẩn chốt = tổng điểm thấp nhất trong nhóm trúng tuyển của ngành (hoặc `diemSanToiThieu` nếu chưa có thí sinh trúng tuyển).
     - Tự động phân lớp sinh hoạt `tuDongXepLopSinhHoatDUT` và đồng bộ lên MySQL qua `NganhTheoKhoaHocRepository` + `ThiSinhService`.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi | Kết quả thực tế |
| :-- | :-- | :-- | :-- |
| 1 | Biên dịch `build.bat --build-only` | Exit code 0, 0 lỗi | **PASS** (Exit code 0, `QuanLyThiSinh_PBL2.exe`) |
| 2 | Chạy xét tuyển trên dữ liệu thực tế hiện có (`DUT101..DUT106`) | `DUT105` (25đ) đậu CNSH NV1 (điểm chuẩn `25.00`); **`DUT106` (24đ) đậu `CongNgheThucPham` NV2**; `DUT101` (21đ) & `DUT102` (17đ) đậu CNTP NV1; điểm chuẩn CNTP = **`17.00`**; `DUT103` (15đ) rớt CNTP (NV1 = `KHONG TRUNG TUYEN`) | **PASS** (`DUT105` CNSH NV1 25đ; `DUT106` CNTP NV2 24đ; `DUT101` CNTP NV1 21đ; `DUT102` CNTP NV1 17đ; `DUT104` trượt điểm liệt; `DUT103` trượt CNTP; điểm chuẩn CNSH `25.00`, CNTP `17.00`) |
| 3 | Kiểm tra 106 thí sinh năm 2026 | Không có thí sinh nào điểm cao hơn điểm chuẩn của ngành ở NV cao hơn mà bị đẩy xuống NV thấp hơn | **PASS** (`soViPhamCongBangDiem = 0` trên toàn bộ bảng `nguyen_vong` năm 2026) |
| 4 | Kiểm tra DBeaver bảng `nguyen_vong` của `DUT106` | NV1 (`CongNgheSinhHoc`): `KHONG TRUNG TUYEN`, NV2 (`CongNgheThucPham`): `TRUNG TUYEN`, NV3 (`7520216`): `DANG XET` | **PASS** (đã xác nhận trực tiếp trên MySQL) |
| 5 | **Kịch bản đồng điểm tại ranh giới chỉ tiêu** (tương đương 30 chỉ tiêu nhưng thí sinh hạng 30..36 cùng điểm chuẩn): Chọn 1 ngành có chỉ tiêu nhỏ (VD: `chiTieu = 3`) và tạo 5 thí sinh cùng đạt tổng điểm **24.00** (không điểm liệt, đạt sàn):<br>- TS A: Toán 9.0, Lý 8.0, Hóa 7.0, **NV2**<br>- TS B: Toán 8.5, Lý 8.0, Hóa 7.5, **NV1**<br>- TS C: Toán 8.5, Lý 8.0, Hóa 7.5, **NV2**<br>- TS D: Toán 8.5, Lý 7.5, Hóa 8.0, **NV1**<br>- TS E: Toán 8.0, Lý 8.0, Hóa 8.0, **NV1** | Thuật toán giữ chặt đúng **3 chỉ tiêu**, chọn theo 6 bậc tiêu chí phụ DUT (`Tổng ↓ → Toán ↓ → NV ↑ → Lý ↓ → Hóa ↓ → SBD ↑`):<br>1. **TS A** (Toán 9.0 cao nhất, dù NV2) → **TRÚNG**<br>2. **TS B** (Toán 8.5, NV1, Lý 8.0) → **TRÚNG**<br>3. **TS D** (Toán 8.5, NV1, Lý 7.5 — thắng TS C vì NV1 < NV2) → **TRÚNG**<br>4. **TS C** (Toán 8.5, NV2) & **TS E** (Toán 8.0) → **LOẠI** (chuyển sang xét NV kế tiếp nếu có). Điểm chuẩn chốt = `24.00`, sĩ số trúng tuyển = `3 / 3`. | _(Hướng dẫn đệ tử kiểm thử trực tiếp trên GUI)_ |
| 6 | Kiểm thử trên giao diện GUI (`QuanLyThiSinh_PBL2.exe`) | Hiển thị đúng điểm chuẩn, trạng thái `DUT101..DUT106` và bấm chạy xét tuyển lại ổn định | **PASS** (đệ tử đã xác nhận chạy lại OK; chờ chốt xong cùng kịch bản 5) |
