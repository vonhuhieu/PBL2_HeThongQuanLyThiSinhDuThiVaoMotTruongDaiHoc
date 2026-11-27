# BUG-06: Thiếu kiểm tra ràng buộc tuổi tối thiểu 18 tuổi cho thí sinh
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Modal Thêm/Sửa thí sinh (`ThiSinhModals.cpp`), `HoSoThiSinhView.cpp`, `Utils.h/.cpp`, `ThiSinhService.cpp`, `Constants.h`.

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  - Khi thêm mới thí sinh, ô Ngày sinh đang khởi tạo mặc định là ngày hiện tại (`27/11/2026`, tức 0 tuổi).
  - Hệ thống chỉ gọi `Utils::kiemTraNgaySinh(ns)` để kiểm tra định dạng/lịch hợp lệ, hoàn toàn **không kiểm tra tuổi tối thiểu 18 tuổi**, cho phép lưu thí sinh sinh năm 2026 vào CSDL.
- **Kết quả mong đợi**:
  - Định nghĩa hằng số `AdmissionConst::TUOI_TOI_THIEU = 18` trong `backend/config/Constants.h` (không hardcode).
  - Khởi tạo mặc định năm sinh khi bấm `[+] Them moi` là `namHienTai - 18` (VD: `2008`).
  - Kiểm tra chặt chẽ điều kiện **đủ tối thiểu 18 tuổi** (tính chính xác theo năm/tháng/ngày hiện tại) ở **cả Frontend** (Modal Thêm & Modal Sửa thí sinh, hiển thị thông báo lỗi rõ ràng) và **Backend** (`ThiSinhService::them` và `ThiSinhService::capNhat`).

## 2. Giải pháp xử lý
1. Thêm `const int TUOI_TOI_THIEU = 18;` vào `backend/config/Constants.h`.
2. Bổ sung hàm `Utils::kiemTraDuTuoi(const string& ngaySinh, int tuoiToiThieu = AdmissionConst::TUOI_TOI_THIEU)` trong `backend/common/Utils.h/.cpp`:
   - Parse `dd/mm/yyyy`, đối chiếu với ngày hệ thống hiện tại (`tm_year + 1900`, `tm_mon + 1`, `tm_mday`).
   - Trả `true` khi `(curY - y > tuoiToiThieu) || (curY - y == tuoiToiThieu && (curM > m || (curM == m && curD >= d)))`.
3. Cập nhật `frontend/components/views/hoso/HoSoThiSinhView.cpp`: khi mở modal Thêm mới, đặt mặc định `formNam -= AdmissionConst::TUOI_TOI_THIEU` (VD: `27/11/2008`).
4. Cập nhật `frontend/components/views/hoso/ThiSinhModals.cpp` (cả Modal Thêm và Modal Sửa): kiểm tra `!Utils::kiemTraDuTuoi(ns)` → báo lỗi `"Thi sinh phai du toi thieu 18 tuoi!"`.
5. Cập nhật `backend/service/ThiSinhService.cpp` (`them()` và `capNhat()`): chặn ở tầng Service nếu `!Utils::kiemTraDuTuoi(ts.getNgaySinh())`.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Mở modal Thêm thí sinh | Năm sinh mặc định hiển thị năm hiện tại - 18 (VD: `2008`) |
| 2 | Nhập ngày sinh chưa đủ 18 tuổi (VD: `27/11/2026` hoặc `28/11/2008`) rồi bấm Lưu | Bị chặn, hiển thị cảnh báo đỏ `"Thi sinh phai du toi thieu 18 tuoi!"`, không ghi DB |
| 3 | Nhập ngày sinh đủ 18 tuổi (VD: `27/11/2008` hoặc `15/05/2007`) rồi bấm Lưu | Lưu thành công vào DB |
| 4 | Sửa hồ sơ thí sinh có sẵn sang ngày sinh < 18 tuổi | Bị chặn tương tự như khi thêm mới |

**Kết quả thực tế**: Đã thêm `TUOI_TOI_THIEU = 18` vào `Constants.h`, `Utils::kiemTraDuTuoi(...)`, đặt năm sinh mặc định `-18` khi mở modal Thêm mới, chặn ở cả Modal Thêm/Sửa (`ThiSinhModals.cpp`) và `ThiSinhService::them/capNhat`. Biên dịch `build.bat --build-only`: **Pass (0 lỗi)**. Chờ đệ tử kiểm thử.
