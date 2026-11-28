# SUB-01: Tự động xổ cây khi tìm kiếm match cấp con & Bổ sung bộ lọc Khoa/Ngành/Lớp (khóa theo cấp cây)
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: [TASK-08](../../README.md)

## 1. Mô tả yêu cầu
Phát sinh từ góp ý kiểm thử `TASK-08`:
1. **Cây tổ chức bên trái — Tự động xổ (expand) khi từ khóa khớp cấp con**:
   - Hiện tại khi cán bộ nhập từ khóa vào ô lọc cây (vd `CNSH`), node Khoa cha (vd `[HOA]`) khớp qua cấp con nhưng vẫn giữ trạng thái đóng (do `ImGuiTreeNodeFlags_DefaultOpen` chỉ có tác dụng lần render đầu tiên).
   - **Yêu cầu**: Khi từ khóa tìm kiếm khớp với dữ liệu cấp con (Ngành hoặc Lớp sinh hoạt), tự động mở rộng (xổ xuống) các node Khoa / Ngành chứa kết quả khớp để cán bộ nhìn thấy ngay nhánh con mà không cần bấm tay.
2. **Phần bảng chi tiết bên phải — Chuẩn hóa ô tìm kiếm & thêm 3 dropdown lọc Khoa / Ngành / Lớp khóa theo cấp cây**:
   - **Ô tìm kiếm từ khóa (`searchTanSV`)**: Chỉ tìm theo **Mã SV (`maSinhVien`)** và **Họ và tên (`hoTen`)** (hint: `"Tim theo Ma SV, Ho va ten..."`).
   - **Bổ sung 3 bộ lọc dropdown trên thanh công cụ bên phải**: `Khoa`, `Ngành`, `Lớp` (liên kết tầng nhau — chọn Khoa sẽ thu hẹp danh sách Ngành và Lớp; chọn Ngành sẽ thu hẹp danh sách Lớp).
   - **Cơ chế khóa (`BeginDisabled`) đồng bộ theo cấp đang chọn ở Cây bên trái**:
     - Chọn **Tất cả Tân sinh viên** (cấp 0): Cả 3 bộ lọc `Khoa`, `Ngành`, `Lớp` đều **mở** để lọc tự do.
     - Chọn **1 Khoa** (cấp 1): **Khóa (`disabled`)** bộ lọc `Khoa` (cố định theo Khoa đã chọn); mở `Ngành` và `Lớp`.
     - Chọn **1 Ngành** (cấp 2): **Khóa (`disabled`)** bộ lọc `Khoa` và `Ngành`; mở `Lớp`.
     - Chọn **1 Lớp** (cấp 3): **Khóa (`disabled`)** cả 3 bộ lọc `Khoa`, `Ngành`, `Lớp`.
   - Khi bấm vào cấp cha trên **Breadcrumb**, cấp khóa cũng tự động lùi theo tương ứng (vd đang ở Lớp bấm Khoa trên Breadcrumb → lùi về cấp 1, mở khóa lại `Ngành` và `Lớp`).

## 2. Giải pháp xử lý
1. [AppUIState.h](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/AppUIState.h):
   - Bổ sung `int tanSVTreeDepth = 0;` để lưu cấp đang khóa từ Cây bên trái (`0`: Tất cả, `1`: Khoa, `2`: Ngành, `3`: Lớp).
   - Bổ sung `std::string lastSearchTanSVTree = "";` để phát hiện khi từ khóa tìm cây thay đổi.
2. [TanSinhVienView.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/views/xettuyen/TanSinhVienView.cpp):
   - **Tự động xổ cây khi tìm kiếm**:
     - So sánh `treeKw != st.lastSearchTanSVTree`; khi từ khóa không rỗng và node Khoa có con khớp (Ngành hoặc Lớp khớp `treeKw`), gọi `ImGui::SetNextItemOpen(true, ImGuiCond_Always)` trước `ImGui::TreeNodeEx` của Khoa (và tương tự cho Ngành khi có Lớp khớp `treeKw`). Nhờ bám theo sự kiện đổi từ khóa (`treeKwChanged`), cây tự xổ ngay khi gõ nhưng cán bộ vẫn có thể bấm thu gọn tay sau đó nếu muốn.
   - **Đồng bộ `tanSVTreeDepth` khi click Cây / Breadcrumb / Đổi năm**:
     - Click `Tất cả` hoặc gốc Breadcrumb → `tanSVTreeDepth = 0`, reset cả 3 filter về `"ALL"`.
     - Click `Khoa` trên cây hoặc Breadcrumb → `tanSVTreeDepth = 1`, set `filterTanSVKhoa`, reset `Ngành`/`Lớp` về `"ALL"`.
     - Click `Ngành` trên cây hoặc Breadcrumb → `tanSVTreeDepth = 2`, set `Khoa` + `Ngành`, reset `Lớp` về `"ALL"`.
     - Click `Lớp` trên cây → `tanSVTreeDepth = 3`, set đủ `Khoa` + `Ngành` + `Lớp`.
     - Khi đổi năm tuyển sinh (`st.lastTanSVNam != namLoc`) → reset `tanSVTreeDepth = 0` và `filterTanSVKhoa/Nganh/Lop = "ALL"`.
   - **Thu hẹp tìm kiếm bảng bên phải**:
     - Chỉ khớp `ts.getMaSinhVien()` và `ts.getHoTen()`.
   - **3 bộ lọc dropdown `Khoa` / `Ngành` / `Lớp` trên toolbar bên phải**:
     - Sinh danh sách tùy chọn trực tiếp từ `treeData` của năm đang lọc (chỉ hiển thị các Khoa/Ngành/Lớp thực sự có tân sinh viên):
       - Dropdown `Khoa`: `ImGui::BeginDisabled(tanSVTreeDepth >= 1)`. Đổi Khoa → reset `Ngành = "ALL"`, `Lớp = "ALL"`, `pagTanSV.resetToFirstPage()`.
       - Dropdown `Ngành`: `ImGui::BeginDisabled(tanSVTreeDepth >= 2)`. Nếu `filterTanSVKhoa != "ALL"` thì chỉ liệt kê Ngành thuộc Khoa đó; nếu `"ALL"` thì liệt kê mọi Ngành trong `treeData`. Đổi Ngành → reset `Lớp = "ALL"`, `pagTanSV.resetToFirstPage()`.
       - Dropdown `Lớp`: `ImGui::BeginDisabled(tanSVTreeDepth >= 3)`. Liệt kê các Lớp thuộc phạm vi `Khoa` / `Ngành` đang chọn. Đổi Lớp → `pagTanSV.resetToFirstPage()`.
     - Giữ nguyên nút `[+ Them moi]` và `[Xuat Excel]` căn phải gọn gàng cùng hàng.

## 3. Hướng kiểm thử
1. **Tự động xổ cây khi tìm kiếm**:
   - Đóng tất cả các Khoa trên cây bên trái. Gõ `CNSH` vào ô tìm cây → Khoa `[HOA]` và Ngành chứa lớp `26CNSH1` tự động xổ xuống hiển thị ngay lớp `26CNSH1`.
   - Xóa từ khóa rồi gõ tên 1 Ngành (vd `Thuc pham`) → Khoa `[HOA]` tự động xổ xuống thấy ngay Ngành `Cong nghe thuc pham`.
2. **Tìm kiếm bảng bên phải chỉ theo Mã SV & Họ tên**:
   - Gõ tên lớp (vd `26CNSH1`) hoặc SBD vào ô tìm bảng bên phải → không lọc theo lớp/SBD nữa.
   - Gõ Mã SV (vd `107260001`) hoặc Họ tên (vd `Hung`) → lọc ra đúng sinh viên.
3. **3 bộ lọc Khoa / Ngành / Lớp & trạng thái Disabled theo cấp cây**:
   - Chọn `Tất cả Tân sinh viên` → cả 3 dropdown Khoa, Ngành, Lớp đều bật; chọn Khoa → danh sách Ngành/Lớp thu hẹp tương ứng; bảng, Mini Stats và nút Xuất Excel cập nhật đúng.
   - Chọn 1 Khoa trên cây (vd `HOA`) → dropdown `Khoa` bị `disabled` (hiển thị `HOA`), dropdown `Ngành` và `Lớp` vẫn chọn được.
   - Chọn 1 Ngành trên cây → `Khoa` và `Ngành` bị `disabled`, chỉ `Lớp` chọn được.
   - Chọn 1 Lớp trên cây → cả 3 dropdown `Khoa`, `Ngành`, `Lớp` đều bị `disabled`.
   - Bấm lùi cấp trên Breadcrumb → các dropdown cấp dưới được mở khóa lại đúng tương ứng.
4. **Biên dịch**: `build.bat --build-only` thành công không lỗi.
