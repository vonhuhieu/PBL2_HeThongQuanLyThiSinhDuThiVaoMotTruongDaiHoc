# BUG-09: Hotfix tự động Migration Schema MySQL, tách sạch SQL từ Service về Repository, sửa lỗi ThiSinhMapper & đồng bộ tài liệu/UI
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: Phát hiện sau khi hoàn tất [TASK-01](../../features/TASK-01_phan-lop-dong-theo-nganh/README.md), [TASK-03/SUB-02](../../features/TASK-03_tai-cau-truc-kien-truc-phan-tang/subtasks/SUB-02_chuyen-logic-sang-service-va-don-file-thua/README.md), [BUG-05](../../bugs/BUG-05_thieu-ngayTao-ngaySua-va-loi-xoa-lien-ket-nganh/README.md).

## 1. Mô tả yêu cầu
- **Hiện trạng & Bước tái hiện (trên máy mới / laptop merge code từ PC)**:
  1. Khởi chạy ứng dụng trên máy có sẵn CSDL `pbl2_tuyensinh` tạo từ phiên bản cũ (chưa chạy lại `sql/01_create_database.sql`), hoặc tạo mới DB thông qua `MySQLConnector::initSchemaAndTables()`.
  2. Nhấn `[+] Import du lieu mau` ở màn *Quản lý hồ sơ thí sinh*: hiện 100 thí sinh nhưng cột Quê quán chỉ hiện mã (`48`, `19`, `42`...), Giới tính hiện mã (`NAM`, `NU`).
  3. Mở toàn bộ các màn hình còn lại (*Điểm chuẩn & Chỉ tiêu*, *Tân sinh viên & Lớp SH*, *Khoa đào tạo*, *Danh mục ngành*, *Tỉnh / Thành phố*, *Giới tính*) → **tất cả đều trắng trơn (0 bản ghi)**.
  4. Nhấn `[ >> CHAY XET TUYEN & CHOT DIEM CHUAN DUT << ]` → báo thành công nhưng 0/100 thí sinh trúng tuyển, toàn bộ bị chuyển thành `Khong dat` (100% trượt).
- **Nguyên nhân gốc rễ (4 nhóm vấn đề cần hotfix dứt điểm)**:
  1. **Lệch Schema & thiếu Auto-Migration trong `MySQLConnector.cpp`**:
     - `MySQLConnector::initSchemaAndTables()` tạo 9 bảng danh mục **thiếu 2 cột `ngayTao`, `ngaySua`**, bảng `nganh_theo_khoa_hoc` **thiếu cột `soLop`** và khóa ngoại `fk_ntkh_nganh` vẫn là `ON DELETE RESTRICT` (khác với `sql/01_create_database.sql`).
     - Không có bước kiểm tra & tự động `ALTER TABLE` nâng cấp schema cho CSDL cũ đã tồn tại sẵn trên máy khác.
     - Kết quả: mọi `Repository::findAll()` truy vấn `soLop` và `ORDER BY ngaySua DESC, ngayTao DESC` đều lỗi SQL âm thầm → trả về rỗng → mất sạch danh mục, `trackers` khi chạy xét tuyển rỗng nên 100% thí sinh trượt.
  2. **Vi phạm tách tầng Service ↔ Repository**:
     - Dù đã có đủ 10 `Repository`, các file `backend/service/*.cpp` (`TinhThanhService`, `GioiTinhService`, `KhoaService`, `DanhMucNganhService`, `NganhTheoKhoaHocService`, `CauHinhService`, `NguyenVongService`, `ThiSinhService`, `XetTuyenService`) vẫn gọi trực tiếp `store.db.query(...)` / `store.db.execute(...)` thay vì ủy quyền truy vấn CSDL cho `Repository` tương ứng.
  3. **Lỗi đảo tham số constructor trong `ThiSinhMapper::fromJoinedRow`**:
     - `backend/mapper/ThiSinhMapper.h` đang gọi `ThiSinh(sbd, cccd, ...)` ngược thứ tự so với `ThiSinh(cccd, hoTen, ngaySinh, queQuan, gioiTinh, sbd, ...)`.
  4. **Các điểm chưa đồng bộ & lỗi phát sinh ẩn sau đợt merge `040557b`**:
     - `README.md` và dòng tiêu đề trong `build.bat` vẫn ghi kiến trúc cũ ("5 bảng 3NF", `include/`, `src/`, `.txt` cache).
     - `HoSoThiSinhView.cpp` vẫn tự vẽ `PopupYearPicker` lặp lại thay vì dùng chung `RenderYearPickerButton` trong `FormControls`.
     - **Nút `[+] Import du lieu mau` trên 4 màn Danh mục** (`KhoaView`, `DanhMucNganhView`, `TinhThanhView`, `GioiTinhView`) hiện chỉ hiện Toast giả, không gọi `ql.khoiTaoDuLieuMauMySQL()` / nạp lại DB; đồng thời `seedDefaultData()` chỉ kiểm tra `COUNT(*) FROM tinh_thanh` nên nếu các bảng danh mục khác trống sẽ không tự nạp lại được.
     - **`TanSinhVienView.cpp`**: click `[+] Them moi` chỉ bật `showAddModal = true` mà không reset buffer form & tự sinh SBD mới (dễ dính dữ liệu cũ); xuất Excel ở cả `DiemChuanView.cpp` và `TanSinhVienView.cpp` vẫn ghi cứng năm hiện hành thay vì năm đang lọc (`namLoc`).
     - **`DiemChuanView.cpp`**: thiếu `case 8:` khi sắp xếp cột `Da Trung` (rơi vào `default` sort nhầm theo `chiTieu`).
     - **`KhoaView.cpp` & `DanhMucNganhView.cpp`**: hardcode hậu tố khóa `"26"` trong cột `Quy Uoc Ma SV` / `Mau Lop K26` thay vì lấy động từ `ql.getNamTuyenSinhHienHanh() % 100`.
     - **`main.cpp` (Console mode)**: `ts.xetTrungTuyen(ql.getDiemChuan())` chưa truyền ngưỡng điểm liệt động `ql.getDiemLiet()`.
- **Tiêu chuẩn đầu ra (Acceptance Criteria)**:
  1. Khởi chạy trên cả CSDL cũ (chưa có `ngayTao`/`ngaySua`/`soLop`) lẫn CSDL mới tạo hoàn toàn tự động nâng cấp schema mượt mà; toàn bộ 9 màn hình hiển thị đủ dữ liệu danh mục, Quê quán/Giới tính hiển thị đúng tên, Chạy xét tuyển ra đúng điểm chuẩn, số lớp và MSSV DUT.
  2. **0 câu lệnh SQL** trong toàn bộ `backend/service/*.cpp` — mọi truy vấn SQL nằm 100% trong `backend/repository/*.h` (1 Repository = 1 bảng) và gọi `Mapper` tương ứng.
  3. `ThiSinhMapper::fromJoinedRow` truyền đúng thứ tự tham số và được sử dụng trực tiếp trong `ThiSinhRepository`.
  4. `README.md`, `build.bat` phản ánh đúng kiến trúc 10 bảng 3NF phân tầng `backend/` + `frontend/`; `HoSoThiSinhView.cpp` tái sử dụng `RenderYearPickerButton`.
  5. Biên dịch `build.bat --build-only` đạt 0 lỗi và kiểm thử thành công trên MySQL live.

## 2. Giải pháp xử lý

### 2.1. Đồng bộ Schema & Tự động Migration trong `backend/config/MySQLConnector.cpp`
- Cập nhật toàn bộ câu `CREATE TABLE IF NOT EXISTS` trong `initSchemaAndTables()` khớp 100% với `sql/01_create_database.sql`:
  - Bổ sung `ngayTao DATETIME DEFAULT CURRENT_TIMESTAMP` và `ngaySua DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP` cho cả 10 bảng.
  - Bổ sung `soLop INT NOT NULL DEFAULT 1` vào bảng `nganh_theo_khoa_hoc` và đổi `fk_ntkh_nganh` sang `ON DELETE CASCADE`.
  - Cập nhật `seedDefaultData()` cho bảng `nganh_theo_khoa_hoc` điền đủ `soLop` chuẩn theo `sql/04_seed_khoa_nganh.sql`.
- Viết hàm helper tự động migration `migrateSchemaIfNeeded()` gọi ngay sau khi tạo bảng trong `initSchemaAndTables()`:
  - Kiểm tra lần lượt 10 bảng qua `SHOW COLUMNS FROM <table> LIKE '<col>'`:
    - Nếu thiếu `ngayTao` → `ALTER TABLE <table> ADD COLUMN ngayTao DATETIME DEFAULT CURRENT_TIMESTAMP;`
    - Nếu thiếu `ngaySua` → `ALTER TABLE <table> ADD COLUMN ngaySua DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;`
  - Kiểm tra bảng `nganh_theo_khoa_hoc`:
    - Nếu thiếu `soLop` → `ALTER TABLE nganh_theo_khoa_hoc ADD COLUMN soLop INT NOT NULL DEFAULT 1 AFTER chiTieu;` và cập nhật giá trị `soLop` hợp lý theo `GREATEST(1, CEIL(chiTieu / 30))` cho các dòng đang có `soLop = 1` nếu `chiTieu > 30`.
  - Kiểm tra ràng buộc `fk_ntkh_nganh` trong `information_schema.REFERENTIAL_CONSTRAINTS`: nếu `DELETE_RULE != 'CASCADE'` thì drop và add lại constraint `ON UPDATE CASCADE ON DELETE CASCADE`.

### 2.2. Sửa lỗi `ThiSinhMapper.h`
- Sửa `ThiSinhMapper::fromJoinedRow(MYSQL_ROW row)` sang đúng thứ tự tham số của constructor `ThiSinh`:
  ```cpp
  ThiSinh ts(cccd, hoTen, ngaySinh, queQuan, gioiTinh, sbd, toan, ly, hoa, nam);
  ```

### 2.3. Tách sạch 100% SQL từ `backend/service/` về `backend/repository/`
- Bổ sung đầy đủ các hàm truy vấn còn thiếu vào đúng từng Repository (đảm bảo **1 Repository = 1 bảng**):
  - `NguoiRepository.h`: `upsert`, `update`, `removeByCCCD`.
  - `ThiSinhRepository.h`: `findAllJoined` (dùng `ThiSinhMapper::fromJoinedRow`), `upsert`, `update`, `removeBySBD`, `countFiltered`, `findPageFiltered`, `findDistinctLopSinhHoat`.
  - `NguyenVongRepository.h`: `findAll`, `findBySBD`, `findBySBDList`, `replaceForSBD`.
  - `NganhTheoKhoaHocRepository.h`: bổ sung `updateChiTieu`, `updateDiemChuanChot`.
  - `CauHinhRepository.h`: giữ `findAll`, `upsert`.
  - `TinhThanhRepository.h`, `GioiTinhRepository.h`, `KhoaRepository.h`, `DanhMucNganhRepository.h`: đã có đủ `findAll`, `save`, `update`, `removeById`.
- Refactor toàn bộ `backend/service/*.cpp` để **không còn bất kỳ lời gọi `store.db.query(...)` hay `store.db.execute(...)` nào** (trừ quản lý transaction `beginTransaction`/`commit`/`rollback` ở tầng Service điều phối nhiều bảng):
  - `TinhThanhService.cpp` → gọi `TinhThanhRepository`
  - `GioiTinhService.cpp` → gọi `GioiTinhRepository`
  - `KhoaService.cpp` → gọi `KhoaRepository`
  - `DanhMucNganhService.cpp` → gọi `DanhMucNganhRepository`
  - `NganhTheoKhoaHocService.cpp` → gọi `NganhTheoKhoaHocRepository`
  - `CauHinhService.cpp` → gọi `CauHinhRepository`
  - `NguyenVongService.cpp` → gọi `NguyenVongRepository`
  - `ThiSinhService.cpp` → gọi `ThiSinhRepository`, `NguoiRepository`, `NguyenVongRepository`
  - `XetTuyenService.cpp` → gọi `NganhTheoKhoaHocRepository::updateDiemChuanChot`

### 2.4. Đồng bộ tài liệu, dọn lặp UI & vá các lỗi phát sinh sau merge `040557b`
- `frontend/components/views/hoso/HoSoThiSinhView.cpp`: thay khối code vẽ `PopupYearPicker` lặp lại (~75 dòng) bằng lời gọi dùng chung `RenderYearPickerButton("PopupYearPicker", filterNam, ql.getNamTuyenSinhHienHanh(), true)`.
- `backend/config/MySQLConnector.cpp` (`seedDefaultData`): bỏ điều kiện chặn sớm chỉ theo `COUNT(*) FROM tinh_thanh`; chạy `INSERT IGNORE` an toàn cho tất cả bảng danh mục để bất kỳ bảng nào trống đều được khôi phục đầy đủ khi bấm Import mẫu.
- `KhoaView.cpp`, `DanhMucNganhView.cpp`, `TinhThanhView.cpp`, `GioiTinhView.cpp`: đấu nối nút `[+] Import du lieu mau` gọi thực sự `ql.khoiTaoDuLieuMauMySQL()`; bỏ hardcode `"26"` sang `to_string(ql.getNamTuyenSinhHienHanh() % 100)`.
- `TanSinhVienView.cpp`: thêm helper khởi tạo form thêm mới sạch (tự sinh SBD mới + reset buffer) khi bấm `[+] Them moi`; đồng bộ tên file & tiêu đề Excel theo `namLoc` ở cả `DiemChuanView.cpp` và `TanSinhVienView.cpp`.
- `DiemChuanView.cpp`: bổ sung `case 8:` sắp xếp chính xác theo số thí sinh `Da Trung`.
- `main.cpp`: truyền đủ `ql.getDiemLiet()` vào `ts.xetTrungTuyen(ql.getDiemChuan(), ql.getDiemLiet())`.
- `build.bat`: cập nhật dòng thông báo từ `5 Bang` sang `10 Bang 3NF - Thin Controller / Fat Service`.
- `README.md`: cập nhật lại mô tả chính xác theo kiến trúc hiện tại (10 bảng 3NF, phân tầng `backend/` + `frontend/`, Sidebar 9 màn hình, `tasks/` track log).

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Kiểm tra không còn SQL trong `backend/service/` (`Select-String` tìm `store.db.query\|store.db.execute`) | 0 kết quả khớp trong toàn bộ `backend/service/*.cpp` |
| 2 | Biên dịch `build.bat --build-only` | Exit code 0, 0 lỗi, xuất `QuanLyThiSinh_PBL2.exe` |
| 3 | Chạy trên **MySQL live hiện tại của laptop** (đang thiếu `ngayTao`/`ngaySua`/`soLop`) bằng `QuanLyThiSinh_PBL2.exe --test` | Tự động `ALTER TABLE` nâng cấp cả 10 bảng; đọc đủ 33 Tỉnh/TP, 3 Giới tính, 6 Khoa, 12 Ngành, 12 Chỉ tiêu K26, 100 Thí sinh; chạy xét tuyển thành công có thí sinh trúng tuyển & MSSV DUT |
| 4 | Mở ứng dụng GUI kiểm tra cả 9 màn hình | Quê quán/Giới tính hiển thị tên đầy đủ; toàn bộ 6 màn danh mục & xét tuyển có đầy đủ dữ liệu; Chạy xét tuyển ra đúng điểm chuẩn, danh sách Tân SV & tỷ lệ đậu/trượt; lọc năm trên Hồ sơ thí sinh hoạt động y hệt trước |

**Kết quả thực tế**:
- Kiểm tra SQL trong tầng Service & Controller: **0** lời gọi `store.db.query(...)` / `store.db.execute(...)` trong toàn bộ `backend/service/*.cpp` và `backend/controller/*.cpp` (tất cả truy vấn đã chuyển 100% về `backend/repository/*.h`).
- Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**, xuất `QuanLyThiSinh_PBL2.exe`.
- Kiểm thử trên MySQL live của laptop (`QuanLyThiSinh_PBL2.exe --test`):
  - Tự động migration `ALTER TABLE` nâng cấp đủ `ngayTao`, `ngaySua` cho cả 10/10 bảng, thêm `soLop` vào `nganh_theo_khoa_hoc`, đổi `fk_ntkh_nganh` sang `ON DELETE CASCADE`.
  - Đọc đủ 100 thí sinh, 33 tỉnh/TP, 3 giới tính, 6 khoa, 12 ngành, 12 chỉ tiêu K26.
  - Chạy xét tuyển đa nguyện vọng DUT thành công: **97/100 thí sinh trúng tuyển** (`7480201A: 18.50`, `7480201B: 15.45`, `7480201: 15.10`, 3 thí sinh trượt do điểm liệt / dưới sàn).
- Kiểm thử GUI thực tế: **PASS** (đệ tử đã kiểm thử cả 9 màn hình và xác nhận chốt DONE ngày 28/11/2026).
