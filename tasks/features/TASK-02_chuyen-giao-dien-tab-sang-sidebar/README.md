# TASK-02: Chuyển giao diện từ Tab sang Sidebar (kèm gỡ nhóm màn hình CSDL 3NF)
> **Trạng thái**: 🟢 DONE (toàn bộ sub-task đã hoàn tất: [SUB-01](subtasks/SUB-01_don-dep-man-hinh-thua/README.md) 🟢)
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: TASK-01 (đang tạm dừng, chờ đệ tử kiểm thử) — hai task độc lập, không phụ thuộc nhau.
> **Lịch sử**: v1 (27/11) lập kế hoạch ban đầu → v2 (27/11) cập nhật theo 4 góp ý của đệ tử: sidebar thu gọn được, gỡ nhóm CSDL 3NF, Thánh cô chốt màu sắc & tên mục → v3 (27/11) gỡ luôn màn Sơ đồ ERD, viết lại màn Hướng dẫn.

## 1. Mô tả yêu cầu
- **Hiện trạng**: `AppGUI.cpp` dùng 2 tầng tab lồng nhau.
  - Tầng 1 (`MainTabs`, 6 tab): Quản lý hồ sơ, CSDL 3NF, Xét tuyển & Thống kê, Danh mục hệ thống, Lưu trữ & Xuất báo cáo, Hướng dẫn.
  - Tầng 2 (sub-tab): `SubTabsCSDL` (11 mục), `SubTabsAdmissionDUT` (3 mục), `SubTabsDanhMuc` (6 mục).
  - Tên tab dài, hai hàng tab chồng nhau, khó nhìn và khó tìm chức năng.
- **Mục tiêu**:
  1. Thay thanh tab bằng **sidebar bên trái**, gom nhóm chức năng, **thu gọn được về dạng icon (~56px) bằng nút ☰**.
  2. **Gỡ toàn bộ nhóm màn hình "Cơ sở dữ liệu quan hệ 3NF"** (các màn hiển thị từng bảng), vì đã có phpMyAdmin / DBeaver để xem dữ liệu thô.
- **Tiêu chuẩn đầu ra**:
  1. Không còn `BeginTabBar` ở tầng chính; toàn bộ điều hướng qua sidebar.
  2. Sidebar có nhóm menu, mục đang chọn nổi bật, có hover; bấm ☰ để chuyển qua lại giữa chế độ đầy đủ (~240px) và chế độ icon (~56px, có tooltip tên mục).
  3. Nhóm CSDL 3NF bị gỡ khỏi menu **và khỏi mã nguồn** (không để code chết).
  4. **Nội dung các màn hình còn lại giữ nguyên 100%** (bảng chung, bộ lọc, phân trang, modal CRUD, Excel...). Màn Quản lý hồ sơ thí sinh (đã hoàn chỉnh) chỉ đổi vùng chứa, không đổi logic hay bố cục.
  5. Header trường và trạng thái MySQL vẫn hiển thị phía trên.
  6. Bảng dữ liệu tự co giãn theo vùng nội dung mới; mặc định mở màn "Quản lý hồ sơ thí sinh".

## 2. Giải pháp xử lý
### 2.1. Đánh giá đề xuất gỡ nhóm CSDL 3NF: **hợp lý, nên làm**
Thánh cô đã rà soát, các màn trong nhóm này **đều trùng chức năng** với màn khác:

| Màn CSDL 3NF (sẽ gỡ) | Đã có ở đâu |
| :-- | :-- |
| Bảng Người, Thí sinh, Nguyện vọng | Màn Quản lý hồ sơ thí sinh (đầy đủ CRUD, lọc, phân trang, Excel) |
| Bảng Khoa, Danh mục ngành, Ngành theo khóa học, Tỉnh thành, Giới tính, Cấu hình | Nhóm Danh mục hệ thống (đủ CRUD) |
| Bảng Khóa học | Chỉ xem ở màn CSDL; khóa hiện hành chọn ở bộ lọc/tham số, không mất chức năng nghiệp vụ |

→ Gỡ đi thì bớt khoảng **1.300 dòng** trong `AppGUI.cpp`, sidebar gọn từ 6 xuống 5 nhóm, người dùng không bị rối giữa hai nơi cùng sửa một dữ liệu.

**Về Sơ đồ ERD (đệ tử đã quyết định: gỡ luôn)**: màn ERD hiện tại thực chất chỉ là **chữ ASCII vẽ bằng ký tự `+---+`, `|`, `v`** (không phải diagram thật), nhìn rối và kém chuyên nghiệp. DBeaver cho ra diagram thật, có đường nối khóa ngoại rõ ràng (ảnh con gửi), nên **gỡ hoàn toàn màn ERD**, không chuyển đi đâu. Khi cần minh họa thiết kế 3NF với giảng viên, dùng diagram xuất từ DBeaver.

**Lưu ý còn lại:**
1. Các nút "Dong bo tu MySQL" nằm trong màn bị gỡ: chức năng nạp lại dữ liệu vẫn còn ở nút *Import* của màn Quản lý hồ sơ và khi kết nối lại MySQL ở header, nên không mất tính năng.
2. Màn *Hướng dẫn & Kiến trúc* hiện có nội dung mô tả cấu trúc tab cũ và nhóm CSDL 3NF → **phải viết lại cho khớp giao diện mới** (sidebar, 5 nhóm), đồng thời ghi chú "xem dữ liệu bảng/diagram bằng DBeaver hoặc phpMyAdmin".

### 2.2. Bố cục tổng thể
```text
┌───────────────────────────────────────────────────────────────┐
│ ☰  HEADER: tên trường / tên đề tài / trạng thái MySQL         │
├───────────────┬───────────────────────────────────────────────┤
│  SIDEBAR      │  VÙNG NỘI DUNG (render đúng 1 màn hình)       │
│  240px / 56px │                                               │
└───────────────┴───────────────────────────────────────────────┘
```
- Dùng 2 `ImGui::BeginChild` đặt cạnh nhau bằng `SameLine()`. Nút ☰ đặt ở đầu sidebar.
- Font mặc định của ImGui **không có glyph ☰ hay icon**, nên Thánh cô **vẽ bằng `ImDrawList`** (3 vạch ngang cho ☰) giống cách đã vẽ icon xem/sửa/xóa. Ở chế độ thu gọn, mỗi mục là một **huy hiệu bo tròn 2 chữ cái** (ví dụ `HS`, `DC`) kèm tooltip tên đầy đủ.

### 2.3. Cấu trúc menu (sau khi gỡ CSDL 3NF: 5 nhóm, 12 màn)
| Nhóm | Mục (tên ngắn không dấu, đồng nhất với toàn app) | Mã icon |
| :-- | :-- | :-- |
| **HO SO THI SINH** | Quan ly ho so thi sinh | `HS` |
| **XET TUYEN & THONG KE** | Diem chuan & Chi tieu · Tan sinh vien & Lop sinh hoat · Thu khoa & Pho diem | `DC` `TS` `TK` |
| **DANH MUC HE THONG** | Khoa dao tao · Danh muc nganh · Chi tieu tuyen sinh · Tinh / Thanh pho · Gioi tinh · Tham so & Cau hinh | `KH` `NG` `CT` `TT` `GT` `CH` |
| **LUU TRU & BAO CAO** | Luu tru & Xuat bao cao | `LT` |
| **HUONG DAN** | Huong dan & Kien truc (đã viết lại theo giao diện mới, không còn ERD) | `HD` |

**Chốt về tên mục**: dùng tên ngắn không dấu, vì toàn bộ app hiện chỉ dùng chữ không dấu (font ImGui mặc định không hiển thị dấu tiếng Việt), đổi riêng sidebar sẽ lệch tông. Tên được rút gọn bỏ tiền tố số thứ tự ("1.", "2.") và bỏ chữ thừa.

### 2.4. Phối màu (Thánh cô chốt, bám đúng bảng màu hiện có của app)
Bảng màu hiện tại: nền nội dung `(0.11, 0.14, 0.18)`, header `(0.12, 0.16, 0.24)`, nhấn xanh `(0.26, 0.44, 0.70)`, tiêu đề vàng `(1.0, 0.85, 0.35)`, chữ xanh lơ `(0.35, 0.75, 1.0)`.

| Thành phần | Màu | Lý do |
| :-- | :-- | :-- |
| Nền sidebar | `(0.08, 0.11, 0.16)` — tối hơn vùng nội dung một bậc | Tách vùng rõ ràng mà không lệch tông |
| Tiêu đề nhóm | Vàng `(1.0, 0.85, 0.35)` cỡ nhỏ, viết hoa | Trùng màu tiêu đề header, tạo nhận diện thương hiệu |
| Mục thường | Chữ xám sáng `(0.78, 0.82, 0.88)` | Dễ đọc trên nền tối |
| Mục hover | Nền `(0.16, 0.22, 0.32)` | Phản hồi nhẹ |
| Mục đang chọn | Nền xanh nhấn `(0.20, 0.40, 0.70)` + vạch dọc xanh lơ `(0.35, 0.75, 1.0)` bên trái, chữ trắng | Nổi bật, cùng họ màu với tab đang chọn hiện nay |
| Huy hiệu icon | Nền xanh đậm bo tròn, chữ trắng; mục chọn dùng nền xanh nhấn | Nhất quán cả hai chế độ |

### 2.5. Cách triển khai kỹ thuật
1. **Giai đoạn A – Gỡ nhóm CSDL 3NF**: xóa toàn bộ khối `BeginTabItem("2. Co so Du lieu Quan he...")` (khoảng 1.340 dòng, **gồm cả màn Sơ đồ ERD**), dọn các biến `static` chỉ phục vụ nhóm này (`searchCSDL[]`, `pagCSDL[]`, ...); **giữ lại** các modal và biến mà Danh mục hệ thống còn dùng chung. Biên dịch kiểm tra.
2. **Giai đoạn B – Dựng sidebar**:
   - Thêm `enum PageId` (12 giá trị) và `static PageId currentPage = PAGE_HOSO_THISINH;`, cùng `static bool sidebarCollapsed`.
   - Thêm hàm dùng chung `RenderSidebar(...)`, `RenderSidebarGroup`, `RenderSidebarItem` cạnh nhóm "Kiến trúc dùng chung".
   - Đổi lớp vỏ từng màn: `if (ImGui::BeginTabItem("...")) { ... ImGui::EndTabItem(); }` → `if (currentPage == PAGE_X) { ... }`; bỏ `BeginTabBar/EndTabBar` của `MainTabs` và 2 bộ sub-tab còn lại.
   - Khối "Quy trinh xet tuyen" (nút chạy xét tuyển, xuất DS trúng tuyển) giữ làm **thanh công cụ đầu trang**, hiện ở 3 màn thuộc nhóm Xét tuyển.
   - Chiều cao bảng đang tính bằng `GetWindowHeight() - 335 / - 250` → đổi sang tính theo `GetContentRegionAvail().y` trừ chiều cao thanh phân trang.
3. Hằng số UI (chiều rộng 240/56, chiều cao header, các màu) đưa vào `Constants.h` (namespace UI riêng), không hardcode trong code logic.

**File dự kiến sửa**: `src/AppGUI.cpp`, `include/Constants.h`. Không đụng backend, SQL hay schema.

### 2.6. Rủi ro và cách giảm thiểu
| Rủi ro | Giảm thiểu |
| :-- | :-- |
| `AppGUI.cpp` lớn, xóa/sửa diện rộng dễ lệch ngoặc | Làm theo 2 giai đoạn, biên dịch sau mỗi giai đoạn và sau từng nhóm màn |
| Xóa nhầm biến/modal đang dùng chung | Tìm tham chiếu từng biến trước khi xóa; build lỗi thì khôi phục |
| Chiều cao bảng sai sau khi lồng child | Dùng `GetContentRegionAvail`, kiểm tra từng màn |
| Mất khả năng xem bảng / diagram trong app | Chấp nhận (dùng DBeaver / phpMyAdmin); ghi chú trong màn Hướng dẫn |

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Mở app | Vào màn Quản lý hồ sơ thí sinh, mục này sáng trên sidebar |
| 2 | Bấm lần lượt cả 12 mục menu | Mỗi mục hiển thị đúng màn, không lỗi, không màn trắng |
| 3 | Bấm ☰ | Sidebar co về 56px chỉ còn huy hiệu; hover hiện tooltip; bấm vẫn chuyển màn đúng; bấm ☰ lần nữa mở rộng lại |
| 4 | Màn Quản lý hồ sơ: lọc 6 cấp, phân trang, thêm/sửa/xóa/xem, xuất Excel | Hoạt động y hệt trước khi đổi giao diện |
| 5 | Nhóm Danh mục hệ thống: CRUD Khoa, Ngành, Chỉ tiêu, Tỉnh, Giới tính, lưu tham số | Hoạt động bình thường sau khi gỡ nhóm CSDL 3NF |
| 6 | Chạy xét tuyển từ nhóm Xét tuyển | Thanh công cụ quy trình hiển thị, kết quả cập nhật đúng |
| 7 | Màn Hướng dẫn & Kiến trúc | Nội dung khớp giao diện sidebar mới, không còn nhắc tab cũ / ERD |
| 8 | Phóng to/thu nhỏ cửa sổ | Sidebar giữ bề rộng, vùng nội dung co giãn, bảng không tràn |
| 9 | Chuyển qua lại giữa các mục | Bộ lọc, ô tìm kiếm, trang hiện tại của từng màn được giữ nguyên |
| 10 | Biên dịch `build.bat` | 0 lỗi, không còn biến/hàm không dùng gây cảnh báo đáng kể |

**Kết quả thực tế**:
- Đã biên dịch thành công `QuanLyThiSinh_PBL2.exe` qua `build.bat --build-only` (exit code 0, 0 lỗi) ngày 27/11/2026.
- Các file đã sửa thực tế:
  - `pbl2_MySQL/include/Constants.h`: bổ sung `namespace SidebarUI` (kích thước 240/56, bảng màu, hằng số chiều cao bảng).
  - `pbl2_MySQL/src/AppGUI.cpp`: gỡ 1.343 dòng nhóm CSDL 3NF + ERD + biến thừa (`searchCSDL`, `pagCSDL`); thêm `enum PageId`, `CalcAvailHeight`, `RenderHamburgerButton`, `RenderSidebarGroupHeader`, `RenderSidebarItem`, `RenderSidebar`; chuyển toàn bộ 12 màn hình sang bố cục `LeftSidebar` + `ContentArea`; cập nhật chiều cao bảng responsive theo `GetContentRegionAvail().y`; viết lại nội dung màn Hướng dẫn.
- Kiểm thử giao diện: _(chờ đệ tử kiểm thử thực tế trên `QuanLyThiSinh_PBL2.exe`)_.
