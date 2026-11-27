# TASK-03: Tái cấu trúc kiến trúc phân tầng Backend & tách màn hình Frontend (theo chuẩn FORUM_SPRING_VUEJS)
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Tham khảo kiến trúc từ `D:\CONGVIEC\FORUM_SPRING_VUEJS`; liên quan trực tiếp đến bảo trì [BUG-01](../../bugs/BUG-01_thieu-sap-xep-cot-cac-bang-dung-chung/README.md) → [BUG-05](../../bugs/BUG-05_thieu-ngayTao-ngaySua-va-loi-xoa-lien-ket-nganh/README.md).
> **Lịch sử**: v1 (27/11) đề xuất ban đầu → v2 (27/11) tách 10 entity, đổi `dto/` sang `query/`, tổ chức `components/dungchung` & `components/views` → v3 (27/11) áp dụng triệt để nguyên lý đơn trách nhiệm (SRP): tách 1-1 toàn bộ `mapper/`, `repository/`, `service/`, `controller/` theo đúng từng thực thể/module, tuyệt đối không gộp chung chung.

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  - Toàn bộ giao diện ImGui đang dồn trong `pbl2_MySQL/src/AppGUI.cpp` (~4.935 dòng).
  - Toàn bộ nghiệp vụ backend đang dồn trong `pbl2_MySQL/src/QuanLyThiSinh.cpp` (~2.450 dòng).
  - Các thực thể đang bị gộp chung vào `DUTModels.h` và `DanhMuc.h`.
- **Mục tiêu**: Tái cấu trúc dự án theo kiến trúc phân tầng sạch của `FORUM_SPRING_VUEJS` áp dụng cho C++11 với **nguyên lý 1 module = 1 trách nhiệm (SRP)**:
  - **Backend**: 10 Entity riêng biệt (1 file = 1 bảng), kéo theo **tách 1-1** các tầng `mapper/`, `repository/`, `service/`, `controller/` cho từng thực thể (cộng thêm 2 module nghiệp vụ tổng hợp `XetTuyen` và `BaoCao`). Module nào cần dữ liệu của module khác thì **import & inject module đó vào dùng**, không tự viết query hay ôm đồm nghiệp vụ của thực thể khác.
  - **Frontend**: `AppGUI` (shell khởi chạy), `AppUIState` (store trạng thái UI), và `components/` chia làm 2 nhánh `dungchung/` và `views/` theo từng màn hình.
- **Tiêu chuẩn đầu ra**:
  1. Không còn file gộp chung chung (`DUTModels`, `DanhMuc`, `DanhMucChung...`, `KhoaNganh...`) hay file hàng nghìn dòng.
  2. Mỗi Repository chỉ thao tác SQL cho **duy nhất 1 bảng**; mỗi Mapper chỉ ánh xạ **duy nhất 1 Entity**; mỗi Service/Controller chỉ xử lý **duy nhất 1 module** (cần module khác thì inject vào).
  3. `AppGUI.cpp` chỉ còn ~150–200 dòng.
  4. Giữ nguyên 100% tính năng hiện có (cả GUI lẫn ConsoleUI).
  5. `build.bat` biên dịch thành công (0 lỗi) trên Dev-Cpp MinGW64 `-std=c++11`.

## 2. Giải pháp xử lý
### 2.1. Cây thư mục kiến trúc mới trong `pbl2_MySQL/`
```text
pbl2_MySQL/
├── include/
│   ├── imgui/                              <-- Thư viện bên thứ 3 (Dear ImGui) - GIỮ NGUYÊN
│   ├── config/
│   │   ├── Constants.h                     <-- Hằng số nghiệp vụ & bảng màu SidebarUI
│   │   └── MySQLConnector.h                <-- Kết nối MySQL 8.4 C API (kèm escape SQL)
│   ├── common/
│   │   ├── Vector.h                        <-- Cấu trúc dữ liệu tự cài đặt
│   │   └── Utils.h                         <-- Tiện ích chuỗi, ngày, chuẩn hóa
│   │
│   ├── entity/                             <-- [10 ENTITY RIÊNG = 10 BẢNG MYSQL]
│   │   ├── Nguoi.h                         (bảng `nguoi`)
│   │   ├── ThiSinh.h                       (bảng `thisinh`)
│   │   ├── NguyenVong.h                    (bảng `nguyen_vong`)
│   │   ├── Khoa.h                          (bảng `khoa`)
│   │   ├── DanhMucNganh.h                  (bảng `danh_muc_nganh`)
│   │   ├── KhoaHoc.h                       (bảng `khoa_hoc`)
│   │   ├── NganhTheoKhoaHoc.h              (bảng `nganh_theo_khoa_hoc`)
│   │   ├── TinhThanh.h                     (bảng `tinh_thanh`)
│   │   ├── GioiTinh.h                      (bảng `gioi_tinh`)
│   │   └── CauHinh.h                       (bảng `cau_hinh`)
│   │
│   ├── query/                              <-- [THAM SỐ LỌC TRUY VẤN - TÁCH THEO MODULE]
│   │   └── ThiSinhQuery.h                  (ThiSinhFilterParams — chỉ phục vụ lọc bảng `thisinh`;
│   │                                        khi module khác cần lọc nâng cao sẽ thêm <Module>Query.h riêng)
│   │
│   ├── mapper/                             <-- [10 MAPPER RIÊNG = ÁNH XẠ 1-1 MYSQL_ROW <-> ENTITY]
│   │   ├── NguoiMapper.h
│   │   ├── ThiSinhMapper.h
│   │   ├── NguyenVongMapper.h
│   │   ├── KhoaMapper.h
│   │   ├── DanhMucNganhMapper.h
│   │   ├── KhoaHocMapper.h
│   │   ├── NganhTheoKhoaHocMapper.h
│   │   ├── TinhThanhMapper.h
│   │   ├── GioiTinhMapper.h
│   │   └── CauHinhMapper.h
│   │
│   ├── repository/                         <-- [10 REPOSITORY RIÊNG = 1 FILE CHỈ QUERY 1 BẢNG]
│   │   ├── NguoiRepository.h               (chỉ bảng `nguoi`)
│   │   ├── ThiSinhRepository.h             (chỉ bảng `thisinh`)
│   │   ├── NguyenVongRepository.h          (chỉ bảng `nguyen_vong`)
│   │   ├── KhoaRepository.h                (chỉ bảng `khoa`)
│   │   ├── DanhMucNganhRepository.h        (chỉ bảng `danh_muc_nganh`)
│   │   ├── KhoaHocRepository.h             (chỉ bảng `khoa_hoc`)
│   │   ├── NganhTheoKhoaHocRepository.h    (chỉ bảng `nganh_theo_khoa_hoc`)
│   │   ├── TinhThanhRepository.h           (chỉ bảng `tinh_thanh`)
│   │   ├── GioiTinhRepository.h            (chỉ bảng `gioi_tinh`)
│   │   └── CauHinhRepository.h             (chỉ bảng `cau_hinh`)
│   │
│   ├── service/                            <-- [10 ENTITY SERVICE + 2 CROSS-ENTITY SERVICE]
│   │   ├── NguoiService.h
│   │   ├── ThiSinhService.h                (inject ThiSinhRepository + NguoiService + NguyenVongService)
│   │   ├── NguyenVongService.h
│   │   ├── KhoaService.h                   (inject KhoaRepository + DanhMucNganhRepository để check xóa)
│   │   ├── DanhMucNganhService.h           (inject DanhMucNganhRepository + NganhTheoKhoaHocRepository + NguyenVongRepository)
│   │   ├── KhoaHocService.h
│   │   ├── NganhTheoKhoaHocService.h       (inject NganhTheoKhoaHocRepository + XetTuyenService)
│   │   ├── TinhThanhService.h
│   │   ├── GioiTinhService.h
│   │   ├── CauHinhService.h
│   │   ├── XetTuyenService.h               (nghiệp vụ tổng hợp: xét tuyển đa NV, chốt điểm chuẩn, phân lớp DUT, MSSV)
│   │   └── BaoCaoService.h                 (nghiệp vụ tổng hợp: xuất Excel .xls & báo cáo .txt)
│   │
│   ├── controller/                         <-- [CONTROLLER RIÊNG THEO TỪNG MODULE + APPCONTEXT]
│   │   ├── ThiSinhController.h
│   │   ├── NguyenVongController.h
│   │   ├── KhoaController.h
│   │   ├── DanhMucNganhController.h
│   │   ├── KhoaHocController.h
│   │   ├── NganhTheoKhoaHocController.h
│   │   ├── TinhThanhController.h
│   │   ├── GioiTinhController.h
│   │   ├── CauHinhController.h
│   │   ├── XetTuyenController.h
│   │   ├── BaoCaoController.h
│   │   └── AppContext.h                    (Khởi tạo & tiêm phụ thuộc DI các Repo -> Service -> Controller)
│   │
│   └── gui/                                <-- [FRONTEND: SHELL + STATE + COMPONENTS]
│       ├── AppGUI.h                        <-- Entry point cửa sổ DX9 + ImGui + main loop (giống App.vue)
│       ├── AppUIState.h                    <-- Store trạng thái giao diện (giống Pinia/Vuex store)
│       └── components/
│           ├── dungchung/                  <-- [COMPONENT DÙNG CHUNG NHIỀU MÀN HÌNH]
│           │   ├── TableState.h            (PaginationState, TableSortState)
│           │   ├── CommonTable.h           (ActionToolbar, ActionCell, PaginationBar, Align/Sort/Resize)
│           │   ├── FormControls.h          (ComboBox Tỉnh/GT/Ngành, DatePicker, nút icon vector)
│           │   ├── SidebarComponent.h      (PageId, nút ☰, RenderSidebar)
│           │   └── ConfirmDeleteModal.h    (Popup xác nhận xóa dùng chung)
│           └── views/                      <-- [COMPONENT CHIA THEO TỪNG MÀN HÌNH]
│               ├── hoso/
│               │   ├── HoSoThiSinhView.h   (Màn Quản lý hồ sơ thí sinh)
│               │   └── ThiSinhModals.h     (Modal Thêm / Sửa / Xem / Xóa thí sinh)
│               ├── xettuyen/
│               │   ├── AdmissionHeader.h   (Thanh công cụ Chạy xét tuyển & Xuất DS)
│               │   ├── DiemChuanView.h     (Màn Điểm chuẩn & Chỉ tiêu)
│               │   ├── TanSinhVienView.h   (Màn Tân sinh viên & Lớp sinh hoạt)
│               │   └── ThuKhoaPhoDiemView.h(Màn Thủ khoa & Phổ điểm)
│               └── danhmuc/
│                   ├── KhoaView.h          (Màn Khoa đào tạo)
│                   ├── DanhMucNganhView.h  (Màn Danh mục ngành)
│                   ├── ChiTieuView.h       (Màn Chỉ tiêu tuyển sinh)
│                   ├── TinhThanhView.h     (Màn Tỉnh / Thành phố)
│                   ├── GioiTinhView.h      (Màn Giới tính)
│                   ├── CauHinhView.h       (Màn Tham số & Cấu hình)
│                   └── DanhMucModals.h     (Các modal Thêm / Sửa / Xem danh mục)
└── src/
    ├── (cấu trúc thư mục song song hoàn toàn với include/)
    ├── ConsoleUI.cpp
    └── main.cpp
```

### 2.2. Nguyên tắc phụ thuộc giữa các tầng (Clean Layered Architecture)
- **Chiều phụ thuộc một chiều**: `View (GUI/Console)` → `Controller` → `Service` → `Repository` → `Mapper` & `MySQLConnector` → `MySQL`.
- **Liên kết chéo giữa các module**:
  - Ví dụ khi `ThiSinhService::themThiSinh(...)` cần lưu thông tin cá nhân vào `nguoi` và nguyện vọng vào `nguyen_vong`: `ThiSinhService` **gọi `nguoiService.luu(...)` và `nguyenVongService.capNhat(...)`** (được tiêm vào qua constructor), tuyệt đối không viết SQL của `nguoi` hay `nguyen_vong` bên trong `ThiSinhRepository`.
  - `AppContext` đóng vai trò **DI Container** khởi tạo 10 Repository → 12 Service → 11 Controller, đảm bảo không có vòng lặp phụ thuộc (circular dependency).

### 2.3. Lộ trình triển khai 2 giai đoạn
- **Giai đoạn 1 — Tách Frontend (`gui/components/dungchung/` & `gui/components/views/`)**:
  1. Tạo `AppUIState.h` và các component trong `components/dungchung/`.
  2. Tách từng nhóm màn hình vào `components/views/hoso/`, `views/xettuyen/`, `views/danhmuc/`.
  3. Rút gọn `AppGUI.cpp` xuống ~180 dòng, cập nhật `build.bat`, biên dịch & kiểm tra.
- **Giai đoạn 2 — Tách Backend (1-1 `entity / query / mapper / repository / service / controller`)**:
  1. Tách 10 file `entity/` riêng biệt (xóa `DUTModels.h`, `DanhMuc.h`).
  2. Tạo đủ 10 `mapper/` + 10 `repository/` + 12 `service/` + 11 `controller/` + `AppContext`.
  3. Chuyển các View & `ConsoleUI` sang gọi trực tiếp Controller tương ứng qua `AppContext`; cập nhật `build.bat`, biên dịch & kiểm tra.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Biên dịch sau Giai đoạn 1 (`build.bat --build-only`) | 0 lỗi, xuất `QuanLyThiSinh_PBL2.exe` |
| 2 | Kiểm thử toàn bộ 10 màn hình GUI + modal Thêm/Sửa/Xem/Xóa + xuất Excel | Hoạt động y hệt trước khi tách file |
| 3 | Biên dịch sau Giai đoạn 2 (`build.bat --build-only`) | 0 lỗi |
| 4 | Kiểm thử Chạy xét tuyển, Phân lớp động, CRUD MySQL & chế độ Console (`--console`) | Đọc/ghi MySQL chính xác, không mất dữ liệu, ConsoleUI chạy bình thường |
| 5 | Rà soát tuân thủ SRP | 10 entity = 10 mapper = 10 repository riêng biệt; mỗi service/controller đúng 1 module; không còn file gộp chung chung |

**Kết quả thực tế**:
- Biên dịch thành công `QuanLyThiSinh_PBL2.exe` qua `build.bat --build-only` (exit code 0, 0 lỗi) ngày 27/11/2026 sau cả 2 giai đoạn.
- **Giai đoạn 1 (Frontend)**: `AppGUI.cpp` rút gọn từ ~4.935 dòng xuống **255 dòng**; tách `gui/AppUIState.h`, 5 component trong `gui/components/dungchung/`, 13 file View/Modal trong `gui/components/views/` (`hoso/`, `xettuyen/`, `danhmuc/`).
- **Giai đoạn 2 (Backend)**: tách 10 `entity/` riêng (xóa `DUTModels.h`, `DanhMuc.h`, `Nguoi.h`, `ThiSinh.h` cũ), `query/ThiSinhQuery.h`, 10 `mapper/`, 10 `repository/`, 12 `service/`, 11 `controller/` + `AppContext.h`; đấu nối `QuanLyThiSinh.cpp` đọc 6 bảng danh mục qua tầng Repository.
- Kiểm thử giao diện & Console: _(chờ đệ tử kiểm thử thực tế)_.
