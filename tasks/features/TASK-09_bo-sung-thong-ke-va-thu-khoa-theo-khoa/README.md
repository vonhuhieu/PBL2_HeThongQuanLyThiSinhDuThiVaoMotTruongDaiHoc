# TASK-09: Bổ sung Thống kê & Thủ khoa theo từng Khoa tại màn hình Thủ khoa & Thống kê
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: [TASK-04](../TASK-04_tinh-gon-header-xet-tuyen-va-thong-ke-ty-le-trung-tuyen/README.md), [TASK-06](../TASK-06_bo-loc-nam-xet-tuyen-readonly-va-an-import-mau/README.md)

## 1. Mô tả yêu cầu
- **Hiện trạng**: Ở màn hình `Thủ khoa & Thống kê` (`ThuKhoaPhoDiemView`), cột trái hiện chỉ hiển thị duy nhất bảng **Danh sách Thủ khoa toàn khóa** (thường chỉ có 1–2 thí sinh) nhưng lại chiếm toàn bộ chiều cao màn hình, khiến phần dưới cột trái trống trải và chưa cung cấp cái nhìn phân tích theo từng Khoa đào tạo.
- **Mục tiêu**:
  - Thu gọn bảng **Thủ khoa Toàn khóa** ở phần trên cột trái với chiều cao vừa khít dữ liệu (tối đa ~130px, có cuộn nếu nhiều đồng thủ khoa).
  - Bổ sung ngay bên dưới bảng **Thủ khoa & Thống kê theo từng Khoa đào tạo** (chiếm phần chiều cao còn lại của cột trái), hiển thị đầy đủ các chỉ số cốt lõi cho từng Khoa có thí sinh trúng tuyển trong năm đang lọc:
    - `Khoa` (Mã Khoa + tooltip tên đầy đủ Khoa).
    - `Trúng tuyển` (Số lượng SV trúng tuyển vào Khoa).
    - `Điểm TB` (Điểm trung bình trúng tuyển của Khoa).
    - `Thủ khoa Khoa` (Họ tên thí sinh điểm cao nhất của Khoa; nếu có đồng thủ khoa sẽ hiển thị kèm `(+k)` và tooltip liệt kê đủ tất cả đồng thủ khoa + SBD + Ngành trúng tuyển).
    - `Điểm Cao nhất` (Tổng điểm của Thủ khoa Khoa).
  - Tuân thủ kiến trúc **Thin Controller – Fat Service**: Toàn bộ logic tổng hợp thống kê & tìm thủ khoa theo Khoa đặt tại `XetTuyenService`, Controller chỉ chuyển tiếp, Frontend chỉ hiển thị.

## 2. Giải pháp xử lý
- **Không thay đổi CSDL** (dữ liệu Khoa, Ngành, Thí sinh trúng tuyển đã sẵn có trong `DataStore`).
- **Các file cần cập nhật**:
  1. [XetTuyenService.h](file:///d:/HOCTAP/pbl2/pbl2_MySQL/backend/service/XetTuyenService.h) & [XetTuyenService.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/backend/service/XetTuyenService.cpp):
     - Định nghĩa struct `ThongKeKhoaItem` (`maKhoa`, `tenKhoa`, `soTrungTuyen`, `diemTrungBinh`, `diemCaoNhat`, `diemThapNhat`, `dsThuKhoaKhoa`).
     - Viết hàm `Vector<ThongKeKhoaItem> tinhThongKeTheoKhoa(int namTuyenSinh) const;`:
       - Lọc các thí sinh trúng tuyển (`daTrungTuyen()`) theo `namTuyenSinh` (nếu `namTuyenSinh == 0` thì tính tất cả các khóa).
       - Gom nhóm theo `maKhoa` (lấy qua `DanhMucNganhService` / `KhoaService`), tính tổng số trúng tuyển, điểm trung bình, điểm thấp nhất, điểm cao nhất và danh sách đồng thủ khoa của từng Khoa.
       - Sắp xếp danh sách Khoa theo `diemCaoNhat` giảm dần (nếu bằng nhau thì theo `soTrungTuyen` giảm dần).
  2. [QuanLyThiSinh.h](file:///d:/HOCTAP/pbl2/pbl2_MySQL/backend/controller/QuanLyThiSinh.h) & [QuanLyThiSinh.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/backend/controller/QuanLyThiSinh.cpp):
     - Bổ sung hàm chuyển tiếp mỏng `Vector<ThongKeKhoaItem> tinhThongKeTheoKhoa(int namTuyenSinh) const;` gọi `xetTuyenSvc.tinhThongKeTheoKhoa(namTuyenSinh)`.
  3. [ThuKhoaPhoDiemView.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/views/xettuyen/ThuKhoaPhoDiemView.cpp):
     - Cột trái chia làm 2 khối dọc:
       - **Khối 1 (trên)**: `DANH SACH THU KHOA TOAN KHOA` với chiều cao linh hoạt vừa đủ số dòng (tối thiểu ~68px, tối đa ~135px).
       - **Khối 2 (dưới)**: `THONG KE & THU KHOA THEO TUNG KHOA DAO TAO` chiếm toàn bộ phần chiều cao còn lại (`CalcAvailHeight(8.0f)`), hiển thị bảng 5 cột (`Khoa`, `Trung tuyen`, `Diem TB`, `Thu khoa Khoa`, `Cao nhat`), có hover tooltip chi tiết (Tên Khoa đầy đủ, Điểm thấp nhất, danh sách đầy đủ Thủ khoa Khoa + SBD + Ngành trúng tuyển).

## 3. Hướng kiểm thử
1. **Hiển thị cân đối 2 cột**:
   - Mở màn hình `Thủ khoa & Thống kê`: cột trái hiển thị gọn bảng Thủ khoa toàn khóa ở trên và bảng Thống kê & Thủ khoa theo Khoa ở dưới, không còn khoảng trống thừa.
2. **Độ chính xác số liệu theo Khoa**:
   - Kiểm tra tổng cột `Trung tuyen` của tất cả các Khoa phải khớp đúng với `soTrungTuyen` ở cột phải.
   - Kiểm tra `Thu khoa Khoa` và `Cao nhat` của một vài Khoa (vd `CNTT`, `HOA`) khớp với điểm cao nhất khi lọc Khoa đó ở màn hình `Tân sinh viên & Lớp SH`.
   - Rê chuột vào từng dòng Khoa → tooltip hiển thị đầy đủ Tên Khoa, Điểm cao nhất / TB / thấp nhất và danh sách Thủ khoa Khoa (kể cả trường hợp đồng thủ khoa).
3. **Đổi năm tuyển sinh**:
   - Chuyển bộ lọc năm trên `AdmissionHeader` sang khóa cũ (vd 2025) hoặc `Tat ca` → cả 2 bảng cột trái và biểu đồ cột phải tự động cập nhật đồng bộ.
4. **Biên dịch**: `build.bat --build-only` thành công không lỗi.
