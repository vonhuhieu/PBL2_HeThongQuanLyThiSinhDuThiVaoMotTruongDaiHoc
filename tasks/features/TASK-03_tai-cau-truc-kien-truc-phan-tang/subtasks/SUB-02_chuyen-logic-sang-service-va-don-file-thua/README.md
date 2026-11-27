# SUB-02: Chuyển 100% logic nghiệp vụ từ `QuanLyThiSinh` (Controller) sang tầng Service và dọn file thừa ở gốc dự án
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Task cha [TASK-03](../../README.md); kế thừa [SUB-01](../SUB-01_tach-frontend-backend-va-chuan-hoa-include/README.md).

## 1. Mô tả yêu cầu
- **Hiện trạng 1 (Fat Controller)**:
  - `backend/controller/QuanLyThiSinh.cpp` hiện vẫn chứa ~2.380 dòng logic nghiệp vụ (xét tuyển đa nguyện vọng, phân lớp DUT, CRUD 10 bảng, xuất Excel/TXT, truy vấn phân trang SQL), vi phạm nguyên tắc **Thin Controller – Fat Service**.
  - Các file trong `backend/service/` hiện chỉ mới là lớp bọc mỏng chưa thực sự giữ logic.
- **Hiện trạng 2 (File thừa ở gốc `pbl2_MySQL/`)**:
  - `implementation_plan.md`: file kế hoạch cũ (đã thay thế hoàn toàn bởi thư mục `tasks/`).
  - `DUT_ADMISSION_PLAN.md`, `TAI_LIEU_TOAN_DIEN_PBL2.md`: tài liệu tham khảo đồ án, để ở gốc gây rối.
  - `generate_100_students.ps1`: script sinh dữ liệu mẫu 1 lần, nên dời vào `tools/`.
- **Mục tiêu**:
  1. Đưa **100% logic nghiệp vụ** ra khỏi `backend/controller/QuanLyThiSinh.cpp` vào đúng các file `.h/.cpp` trong **`backend/service/`** (và SQL vào **`backend/repository/`**).
  2. `backend/controller/QuanLyThiSinh.h/.cpp` chỉ còn là **Thin Controller / Facade mỏng** (~150–200 dòng), chỉ nhận lời gọi từ Frontend và ủy quyền sang đúng Service tương ứng — **0 câu lệnh SQL, 0 vòng lặp tính toán nghiệp vụ**.
  3. Dọn gọn thư mục gốc `pbl2_MySQL/`: xóa `implementation_plan.md`, `DUT_ADMISSION_PLAN.md`, `TAI_LIEU_TOAN_DIEN_PBL2.md`; tạo sẵn thư mục `docs/` (kèm `.gitkeep`) để viết lại báo cáo hoàn chỉnh sau; dời `generate_100_students.ps1` vào `tools/`.
- **Tiêu chuẩn đầu ra**:
  1. `backend/controller/QuanLyThiSinh.cpp` không còn bất kỳ câu lệnh SQL hay thuật toán nghiệp vụ nào, chỉ gọi Service.
  2. Logic nghiệp vụ nằm đúng chỗ trong `backend/service/`:
     - `ThiSinhService.cpp` (CRUD, validate, phân trang, tìm kiếm hồ sơ)
     - `NguyenVongService.cpp` (cập nhật, tra cứu nguyện vọng)
     - `KhoaService.cpp`, `DanhMucNganhService.cpp`, `NganhTheoKhoaHocService.cpp`, `TinhThanhService.cpp`, `GioiTinhService.cpp`, `CauHinhService.cpp` (CRUD + kiểm tra ràng buộc toàn vẹn từng module)
     - `XetTuyenService.cpp` (thuật toán xét tuyển đa nguyện vọng, chốt điểm chuẩn, phân lớp Fair Remainder Distribution, sinh MSSV DUT, thủ khoa & phổ điểm)
     - `BaoCaoService.cpp` (xuất Excel `.xls` & báo cáo `.txt`)
  3. Gốc `pbl2_MySQL/` sạch gọn, giữ nguyên 3 DLL MySQL (`libmysql.dll`, `libcrypto-3-x64.dll`, `libssl-3-x64.dll`), `build.bat`, `main.cpp`, `.gitignore`, `README.md`.
  4. Biên dịch `build.bat --build-only` thành công (0 lỗi).

## 2. Giải pháp xử lý
1. Tạo `backend/common/DataStore.h` (chứa `MySQLConnector db` + 7 `Vector` cache + các tham số cấu hình đang nạp) để các Service dùng chung cùng một nguồn dữ liệu nhất quán trong bộ nhớ mà không sao chép dữ liệu.
2. Di chuyển toàn bộ thân hàm nghiệp vụ từ `backend/controller/QuanLyThiSinh.cpp` vào các file `.cpp` tương ứng trong `backend/service/`:
   - `backend/service/TinhThanhService.cpp`
   - `backend/service/GioiTinhService.cpp`
   - `backend/service/KhoaService.cpp`
   - `backend/service/DanhMucNganhService.cpp`
   - `backend/service/NganhTheoKhoaHocService.cpp`
   - `backend/service/CauHinhService.cpp`
   - `backend/service/NguyenVongService.cpp`
   - `backend/service/ThiSinhService.cpp`
   - `backend/service/XetTuyenService.cpp`
   - `backend/service/BaoCaoService.cpp`
3. Rút gọn `backend/controller/QuanLyThiSinh.cpp` thành **Thin Controller** chỉ khởi tạo `DataStore` + các Service và ủy quyền 1 dòng cho mỗi method.
4. Dọn file ở gốc `pbl2_MySQL/`:
   - Xóa `implementation_plan.md`.
   - Dời `generate_100_students.ps1` → `tools/generate_100_students.ps1`.
   - Xóa hẳn `DUT_ADMISSION_PLAN.md` và `TAI_LIEU_TOAN_DIEN_PBL2.md`.
   - Tạo sẵn thư mục `docs/` (kèm file `.gitkeep`) để sẵn sàng viết lại báo cáo đồ án hoàn chỉnh sau.
5. Cập nhật `build.bat` thêm các file `backend/service/*.cpp` và biên dịch kiểm tra.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Kiểm tra `backend/controller/QuanLyThiSinh.cpp` | Chỉ còn các lời gọi ủy quyền sang Service (~150–250 dòng), 0 câu SQL, 0 logic thuật toán |
| 2 | Biên dịch `build.bat --build-only` | 0 lỗi, xuất `QuanLyThiSinh_PBL2.exe` |
| 3 | Chạy app: CRUD hồ sơ, CRUD danh mục, chạy xét tuyển, xuất Excel | Mọi tính năng hoạt động chính xác 100%, không hồi quy |
| 4 | Kiểm tra gốc `pbl2_MySQL/` | Gọn sạch, chỉ còn file thực sự cần thiết |

**Kết quả thực tế**:
- `backend/controller/QuanLyThiSinh.cpp` rút gọn từ **2.395 dòng → 153 dòng** (100% ủy quyền 1 dòng sang Service, **0 câu SQL**, **0 thuật toán**).
- Tạo `backend/common/DataStore.h` và triển khai trọn bộ **10 Fat Services** (`TinhThanhService`, `GioiTinhService`, `KhoaService`, `DanhMucNganhService`, `NganhTheoKhoaHocService`, `CauHinhService`, `NguyenVongService`, `ThiSinhService`, `XetTuyenService`, `BaoCaoService`).
- Dọn gọn gốc `pbl2_MySQL/`: xóa `implementation_plan.md`, `DUT_ADMISSION_PLAN.md`, `TAI_LIEU_TOAN_DIEN_PBL2.md`; tạo `docs/.gitkeep`; dời `generate_100_students.ps1` → `tools/generate_100_students.ps1`.
- Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**, xuất `QuanLyThiSinh_PBL2.exe`. Chờ đệ tử chạy kiểm thử thực tế.
