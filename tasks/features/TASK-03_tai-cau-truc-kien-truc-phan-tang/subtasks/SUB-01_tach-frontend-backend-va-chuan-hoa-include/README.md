# SUB-01: Tách 2 thư mục gốc `frontend/` & `backend/`, gộp `.h/.cpp` chống lặp và chuẩn hóa `#include` tuyệt đối
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Task cha [TASK-03](../../README.md) (Tái cấu trúc kiến trúc phân tầng Backend & Frontend).

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  1. Do chia 2 cây song song `include/` (chứa `.h`) và `src/` (chứa `.cpp`), nhiều thư mục bị lặp 2 lần (`gui/components/dungchung/`, `gui/components/views/`, `imgui/`...), nhìn Explorer rất rối mắt.
  2. Chưa có 2 thư mục lớn **`frontend/`** và **`backend/`** ở gốc `pbl2_MySQL/` để phân tách trực quan hai tầng nghiệp vụ.
  3. Các file `.cpp` ở tầng sâu đang phải viết đường dẫn tương đối dài dòng kiểu `#include "../../../../include/gui/AppUIState.h"`, khó đọc và dễ gãy khi di chuyển file.
- **Mục tiêu**:
  1. Tách rõ 3 thư mục gốc: **`backend/`**, **`frontend/`**, và **`vendor/imgui/`** (thư viện bên thứ 3).
  2. Đặt file `.h` và `.cpp` **nằm cạnh nhau trong cùng 1 thư mục module** (xóa hoàn toàn cây lặp `include/` + `src/`).
  3. Chuẩn hóa 100% lệnh `#include` sang dạng đường dẫn gốc tuyệt đối không `../` (tương đương `@/` trong VueJS):
     - `#include "backend/entity/ThiSinh.h"`
     - `#include "backend/config/Constants.h"`
     - `#include "frontend/AppUIState.h"`
     - `#include "frontend/components/dungchung/CommonTable.h"`
     - `#include "imgui.h"`
  4. Cấu hình `-I. -Ivendor/imgui` trong `build.bat` và `.vscode/c_cpp_properties.json` để cả trình biên dịch `g++` lẫn VSCode IntelliSense (`F12` nhảy định nghĩa) đều hoạt động trơn tru, không gạch đỏ.
- **Tiêu chuẩn đầu ra**:
  1. Không còn thư mục `include/` và `src/` lặp song song; toàn bộ mã nguồn nằm gọn trong `backend/`, `frontend/`, `vendor/imgui/`, và `main.cpp`.
  2. Không còn bất kỳ `#include "../..."` nào trong các file tự viết.
  3. Xóa file rác `main.o` trong `pbl2_MySQL/`.
  4. `build.bat --build-only` biên dịch thành công (0 lỗi).

## 2. Giải pháp xử lý
### 2.1. Cây thư mục mới trong `pbl2_MySQL/`
```text
pbl2_MySQL/
├── backend/                                <-- [TẦNG BACKEND]
│   ├── config/                             (Constants.h, MySQLConnector.h/.cpp)
│   ├── common/                             (Vector.h, Utils.h/.cpp)
│   ├── entity/                             (10 Entity .h + Nguoi.cpp, ThiSinh.cpp)
│   ├── query/                              (ThiSinhQuery.h)
│   ├── mapper/                             (10 Mapper .h)
│   ├── repository/                         (10 Repository .h)
│   ├── service/                            (12 Service .h)
│   └── controller/                         (11 Controller .h, AppContext.h, QuanLyThiSinh.h/.cpp)
│
├── frontend/                               <-- [TẦNG FRONTEND]
│   ├── AppGUI.h/.cpp                       (Entry point DirectX9 + ImGui + main loop)
│   ├── AppUIState.h                        (Store trạng thái UI)
│   ├── ConsoleUI.h/.cpp                    (Giao diện Console UTF-8)
│   └── components/
│       ├── dungchung/                      (TableState.h, FormControls.h/.cpp, CommonTable.h/.cpp, SidebarComponent.h/.cpp, ConfirmDeleteModal.h/.cpp)
│       └── views/
│           ├── hoso/                       (HoSoThiSinhView.h/.cpp, ThiSinhModals.h/.cpp)
│           ├── xettuyen/                   (AdmissionHeader, DiemChuanView, TanSinhVienView, ThuKhoaPhoDiemView .h/.cpp)
│           └── danhmuc/                    (KhoaView, DanhMucNganhView, ChiTieuView, TinhThanhView, GioiTinhView, CauHinhView, DanhMucModals .h/.cpp)
│
├── vendor/
│   └── imgui/                              <-- Thư viện bên thứ 3 Dear ImGui (.h + .cpp gom chung 1 nơi)
├── sql/                                    <-- Schema & seed SQL
├── data/                                   <-- Báo cáo xuất ra
├── main.cpp                                <-- Điểm khởi chạy chương trình
└── build.bat                               <-- Biên dịch với `-I. -Ivendor/imgui`
```

### 2.2. Giải thích kỹ thuật về đường dẫn `@/...` trong C++
- Trong VueJS/TS, `@/` là alias do bundler (Vite/Webpack) ánh xạ vào gốc dự án.
- Trong C++ (`g++`), cơ chế tương đương chuẩn quốc tế là thêm cờ `-I.` (root include path). Khi đó mọi `#include` đều viết trực tiếp từ gốc dự án (`"backend/..."`, `"frontend/..."`, `"imgui.h"`), **loại bỏ 100% `../../..`**, không cần tạo thư mục tên `@` vốn dễ gây lỗi trên Windows/Git.

### 2.3. Các bước triển khai
1. Di chuyển toàn bộ file từ `include/` và `src/` vào đúng cấu trúc `backend/`, `frontend/`, `vendor/imgui/`, `main.cpp`.
2. Chuẩn hóa toàn bộ câu lệnh `#include` trong các file `.h` và `.cpp` sang dạng `"backend/..."`, `"frontend/..."`, `"imgui.h"`.
3. Xóa thư mục `include/` và `src/` cũ (khi đã trống) + file rác `main.o`.
4. Cập nhật `build.bat` (dùng `-I. -Ivendor/imgui` và đường dẫn mới) và tạo/cập nhật `.vscode/c_cpp_properties.json` cho IntelliSense.
5. Biên dịch kiểm tra `build.bat --build-only` đảm bảo 0 lỗi.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Kiểm tra Explorer của `pbl2_MySQL/` | Chỉ còn `backend/`, `frontend/`, `vendor/imgui/`, `sql/`, `data/`, `main.cpp`; không còn lặp thư mục |
| 2 | Tìm kiếm `#include "..` trong toàn bộ `backend/` và `frontend/` | 0 kết quả (100% include sạch từ gốc) |
| 3 | Biên dịch `build.bat --build-only` | Thành công 0 lỗi, xuất `QuanLyThiSinh_PBL2.exe` |
| 4 | Mở chạy `QuanLyThiSinh_PBL2.exe` | Giao diện và mọi chức năng hoạt động bình thường |

**Kết quả thực tế**:
- Đã di chuyển toàn bộ dự án vào `backend/`, `frontend/`, `vendor/imgui/`, `main.cpp` và xóa sạch `include/`, `src/`, `main.o`.
- Chuẩn hóa `#include` trên **92 file**, kiểm tra còn **0** đường dẫn tương đối `../`.
- Cập nhật `build.bat` (`-I. -Ivendor/imgui`) và tạo `.vscode/c_cpp_properties.json` cho IntelliSense.
- Biên dịch thành công `QuanLyThiSinh_PBL2.exe` qua `build.bat --build-only` (**exit code 0, 0 lỗi**) ngày 27/11/2026.
- Kiểm thử thực tế: _(chờ đệ tử kiểm thử)_.
