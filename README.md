# ĐỒ ÁN CƠ SỞ LẬP TRÌNH (PBL2)
## ĐỀ TÀI 24: HỆ THỐNG QUẢN LÝ THÍ SINH DỰ THI VÀO TRƯỜNG ĐẠI HỌC BÁCH KHOA - ĐH ĐÀ NẴNG (DUT)

- **Trường**: Đại học Bách khoa - Đại học Đà Nẵng (DUT)
- **Khoa**: Công nghệ Thông tin
- **Học phần**: PBL2 - Đồ án Cơ sở Lập trình
- **Sinh viên thực hiện**: Võ Như Hiếu
- **Nhánh**: `mysql`

---

## 1. Điểm nổi bật của Kiến trúc Hệ thống

1. **Kiến trúc Phân tầng Sạch (Thin Controller – Fat Service – SRP)**:
   - **Backend (`backend/`)** tách triệt để 1-1 theo từng thực thể (10 bảng = 10 Entity, 10 Mapper, 10 Repository, 10+ Fat Services, Thin Controller `QuanLyThiSinh` 0 SQL / 0 thuật toán).
   - **Frontend (`frontend/`)** tách rõ shell `AppGUI.cpp`, store trạng thái `AppUIState.h`, `components/dungchung/` (Sidebar, CommonTable, FormControls, ConfirmDeleteModal) và `components/views/` (9 màn hình chia 3 nhóm).
2. **Cơ sở Dữ liệu MySQL 8.4 — 10 Bảng Chuẩn 3NF (`lowerCamelCase`)**:
   - Đầy đủ `tinh_thanh`, `gioi_tinh`, `khoa_hoc`, `khoa`, `danh_muc_nganh`, `nganh_theo_khoa_hoc` (hỗ trợ `soLop` động), `nguoi`, `thisinh`, `nguyen_vong`, `cau_hinh`.
   - Mọi bảng đều có dấu thời gian audit `ngayTao`, `ngaySua` và cơ chế **tự động nâng cấp schema (`migrateSchemaIfNeeded`)** khi khởi chạy trên máy có CSDL phiên bản cũ.
3. **Cấu trúc Dữ liệu & Giải thuật Tự cài đặt (DSA)**:
   - `Vector<T>` tự xây dựng đầy đủ **Rule of Five** và **QuickSort** $O(N \log N)$.
   - Thuật toán xét tuyển đa nguyện vọng (NV1 → NV2 → NV3), chốt điểm chuẩn động theo chỉ tiêu, phân lớp sinh hoạt theo phương pháp **Fair Remainder Distribution** và tự động sinh MSSV chuẩn DUT 9 chữ số.
4. **Giao diện Đồ họa & Console Kép**:
   - **Dear ImGui (DirectX 9)** với Sidebar thu gọn/mở rộng gồm 9 màn hình (Quản lý hồ sơ thí sinh, Điểm chuẩn & Chỉ tiêu, Tân sinh viên & Lớp SH, Thủ khoa & Thống kê, Khoa đào tạo, Danh mục ngành, Tỉnh/Thành phố, Giới tính, Tham số & Cấu hình), lọc năm tuyển sinh kèm chế độ Read-only lịch sử, và xuất báo cáo Excel `.xls`.
   - **Console UTF-8** điều hướng phím mũi tên (`.\QuanLyThiSinh_PBL2.exe --console`).

---

## 2. Cấu trúc Thư mục Dự án

```text
.
├── main.cpp                          # Điểm vào chương trình (GUI / --console / --test)
├── build.bat                         # Script biên dịch tự động MinGW64 (-std=c++11) + MySQL C API
├── GEMINI.md                         # Quy chuẩn đặt tên lowerCamelCase, audit timestamps & Constants
├── backend/
│   ├── config/                       # Constants.h, MySQLConnector.h/.cpp (kèm Auto-Migration)
│   ├── common/                       # DataStore.h, Vector.h, Utils.h/.cpp
│   ├── entity/                       # 10 Entity riêng biệt (Nguoi, ThiSinh, NguyenVong, Khoa...)
│   ├── query/                        # ThiSinhQuery.h (FilterThiSinhParams)
│   ├── mapper/                       # 10 Mapper ánh xạ MYSQL_ROW <-> Entity
│   ├── repository/                   # 10 Repository truy vấn SQL độc lập cho từng bảng
│   ├── service/                      # Fat Services: nghiệp vụ CRUD, XetTuyenService, BaoCaoService
│   └── controller/                   # Thin Controller QuanLyThiSinh + AppContext + module controllers
├── frontend/
│   ├── AppGUI.h/.cpp                 # Shell cửa sổ DX9 + Dear ImGui + Sidebar + Toast
│   ├── AppUIState.h                  # Store trạng thái giao diện dùng chung
│   ├── ConsoleUI.h/.cpp              # Giao diện Console màu sắc UTF-8
│   └── components/
│       ├── dungchung/                # SidebarComponent, CommonTable, FormControls, ConfirmDeleteModal
│       └── views/                    # hoso/ | xettuyen/ | danhmuc/
├── vendor/imgui/                     # Thư viện Dear ImGui (DX9 + Win32)
├── sql/                              # Bộ 6 kịch bản SQL (01_create_database -> 06_advanced_queries)
├── tasks/                            # Hồ sơ quản lý task & track log đệ quy (features/ & bugs/)
├── tools/                            # Script tiện ích (generate_100_students.ps1)
├── data/                             # Thư mục xuất báo cáo Excel (.xls) & văn bản (.txt)
└── docs/                             # Thư mục tài liệu báo cáo đồ án
```

---

## 3. Hướng dẫn Cài đặt & Khởi chạy

1. Khởi động **MySQL 8.4** trong **Laragon** (User: `root`, Password: trống, Port: `3306`).
2. Biên dịch và chạy bằng `build.bat` (nhấp đúp hoặc chạy trong PowerShell/CMD):

```powershell
# Chỉ biên dịch
.\build.bat --build-only

# Chạy giao diện đồ họa (Dear ImGui DirectX 9)
.\QuanLyThiSinh_PBL2.exe

# Chạy chế độ dòng lệnh Console UTF-8
.\QuanLyThiSinh_PBL2.exe --console

# Chạy chế độ kiểm thử tự động
.\QuanLyThiSinh_PBL2.exe --test
```

---
*Tác giả: Võ Như Hiếu — Đề tài 24, PBL2 Đồ án Cơ sở Lập trình, Trường ĐH Bách khoa - ĐH Đà Nẵng*
