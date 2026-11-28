# TASK-08: Thiết kế lại màn hình Tân sinh viên & Lớp sinh hoạt theo bố cục Master–Detail (Cây phân cấp từ ngoài vào trong)
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: [TASK-01](../TASK-01_phan-lop-dong-theo-nganh/README.md), [TASK-06](../TASK-06_bo-loc-nam-xet-tuyen-readonly-va-an-import-mau/README.md), [TASK-07](../TASK-07_chuan-hoa-va-dung-chung-xuat-excel-toan-he-thong/README.md)

## 1. Mô tả yêu cầu
- **Hiện trạng**: Màn hình `Tân sinh viên & Lớp SH` (`TanSinhVienView`) hiện hiển thị toàn bộ thí sinh trúng tuyển (100+ bản ghi) chung trong một bảng phẳng duy nhất, chỉ có dropdown chọn Khoa và ô tìm kiếm tự do. Người quản lý khó bao quát toàn trường có bao nhiêu Khoa/Ngành/Lớp sinh hoạt, sĩ số từng lớp, điểm trung bình của từng lớp, và phải gõ tay để lọc riêng từng lớp.
- **Mục tiêu**: Thiết kế lại màn hình theo bố cục **Master–Detail 2 cột (đi từ ngoài vào trong)**:
  - **Cột trái (~26–28% chiều ngang) — Cây tổ chức phân cấp**:
    - Ô tìm kiếm nhanh Khoa / Ngành / Lớp sinh hoạt ngay trên đầu cây.
    - Nút gốc **`Tất cả Tân sinh viên (N SV)`** để tra cứu toàn trường bất kỳ lúc nào.
    - Cây `TreeNode` 3 tầng: **Khoa (X SV · Y lớp)** → **Ngành (Z SV)** → **Lớp Sinh Hoạt (vd `26T-N1` — 13 SV)**.
    - Click vào bất kỳ cấp nào (Tất cả / Khoa / Ngành / Lớp) sẽ tự động lọc bảng bên phải tương ứng và đưa về trang 1.
  - **Cột phải (~72–74% chiều ngang) — Chi tiết danh sách & Thống kê**:
    - **Thanh Breadcrumb (đường dẫn cấp đang chọn)**: vd `Khoa 2026 > Khoa CNTT > Cong nghe Thong tin > 26T-N1` (có thể click nhanh vào các cấp cha trên breadcrumb hoặc trên cây).
    - **Thanh thống kê nhanh (Mini Stats Strip)** cho phạm vi đang chọn: `Sĩ số (SV)`, `Điểm TB`, `Cao nhất`, `Nam / Nữ`.
    - **Thanh công cụ**: Ô tìm kiếm sinh viên (Họ tên, SBD, MSSV, Lớp) + nút `[+ Them moi]` (ẩn khi xem khóa cũ — giữ nguyên Read-only của `TASK-06`) + nút `[Xuat Excel]` (xuất đúng danh sách theo cấp Khoa / Ngành / Lớp đang chọn, dùng chuẩn `TASK-07` font `Times New Roman`, ẩn bộ lọc rỗng theo `BUG-13`).
    - **Bảng danh sách Tân sinh viên**: Giữ nguyên `CommonTable` (sort cột, resize cột, phân trang, thao tác Xem / Sửa / Xóa).

## 2. Giải pháp xử lý
- **Không thay đổi CSDL và Backend** (dữ liệu trúng tuyển, Khoa, Ngành, Lớp sinh hoạt đã đầy đủ sẵn trong `QuanLyThiSinh`).
- **Các file cần cập nhật**:
  1. [AppUIState.h](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/AppUIState.h):
     - Bổ sung trạng thái lọc cây phân cấp cho màn hình Tân sinh viên:
       - `std::string filterTanSVLop = "ALL";`
       - `char searchTanSVTree[64] = "";`
       - `int lastTanSVNam = -1;` (tự động reset `filterTanSVLop = "ALL"` khi người dùng đổi năm tuyển sinh ở `AdmissionHeader` để tránh giữ mã lớp của khóa cũ).
  2. [TanSinhVienView.cpp](file:///d:/HOCTAP/pbl2/pbl2_MySQL/frontend/components/views/xettuyen/TanSinhVienView.cpp):
     - Xây dựng cấu trúc gom nhóm dữ liệu hiển thị (view-model cục bộ trong file): `KhoaNode` → `NganhNode` → `LopNode` từ danh sách thí sinh trúng tuyển của năm đang lọc (`namLoc`), sắp xếp gọn gàng theo thứ tự Khoa / Ngành / Mã lớp.
     - Chia vùng nội dung thành 2 `ImGui::BeginChild` đặt cạnh nhau (`SameLine`):
       - **Left Pane (`TanSV_TreePane`, width ~290–310px, có viền nhẹ và cuộn dọc)**: Ô lọc nhanh `searchTanSVTree`, mục chọn gốc `Tat ca Tan sinh vien`, và cây `ImGui::TreeNodeEx` 3 tầng (Khoa → Ngành → Lớp SH) có highlight mục đang chọn và hiển thị badge sĩ số.
       - **Right Pane (`TanSV_DetailPane`, chiếm phần chiều rộng còn lại)**:
         - Dòng 1: **Breadcrumb** tương tác (`Khoa 2026 > Khoa ... > Nganh ... > Lop ...`) + **Mini Stats Strip** (`Si so`, `Diem TB`, `Cao nhat`, `Nam/Nu`).
         - Dòng 2: **Toolbar** (`searchTanSV` + `RenderCommonActionToolbar` với `[+ Them moi]` và `[Xuat Excel]`).
         - Dòng 3: **Bảng `TblTanSinhVienDUT_v2`** + **Thanh phân trang `RenderCommonPaginationBar`**.
     - Cập nhật logic lọc & xuất Excel theo đúng 3 cấp (`filterTanSVKhoa`, `filterTanSVNganh`, `filterTanSVLop`) + `searchTanSV`:
       - Tự động gắn tên file xuất Excel phù hợp (vd kèm mã lớp nếu đang chọn 1 lớp cụ thể).
       - Chỉ đẩy các dòng bộ lọc thực sự đang dùng vào `filterLines` (Khoa, Ngành, Lớp sinh hoạt, Từ khóa).

## 3. Hướng kiểm thử
1. **Duyệt cây từ ngoài vào trong**:
   - Mở màn hình `Tân sinh viên & Lớp SH`: mặc định chọn `Tất cả Tân sinh viên`, cây bên trái hiển thị đầy đủ các Khoa → Ngành → Lớp SH kèm sĩ số chính xác.
   - Click vào một **Khoa** → bảng bên phải chỉ hiện sinh viên thuộc Khoa đó, Breadcrumb & Mini Stats cập nhật đúng, phân trang tự quay về trang 1.
   - Click vào một **Ngành** → bảng chỉ hiện sinh viên thuộc Ngành đó.
   - Click vào một **Lớp sinh hoạt** (vd `26T-N1`) → bảng chỉ hiện sinh viên lớp `26T-N1`, Mini Stats hiện đúng Sĩ số, Điểm TB, Cao nhất, Nam/Nữ của lớp.
2. **Tìm kiếm kép & Breadcrumb**:
   - Gõ từ khóa vào ô tìm trên cây bên trái (vd `KHDL` hoặc `CNTT`) → cây tự lọc hiện các nhánh khớp.
   - Click vào cấp cha trên thanh Breadcrumb (vd bấm `Khoa CNTT` khi đang ở lớp `26T-N1`) → quay lùi ngay về cấp Khoa đó.
   - Gõ tên/MSSV vào ô tìm kiếm bên phải → lọc chính xác trong phạm vi node đang chọn.
3. **Xuất Excel theo ngữ cảnh**:
   - Chọn riêng 1 lớp (vd `26TCLC-KHDL1`) rồi bấm `[Xuat Excel]` → file Excel mở ra chỉ chứa đúng danh sách lớp đó, tiêu đề & dòng thông tin bộ lọc hiển thị đúng Khoa / Ngành / Lớp, font `Times New Roman`.
   - Chọn `Tất cả Tân sinh viên` rồi bấm `[Xuat Excel]` → xuất toàn khóa, không hiển thị thừa dòng bộ lọc Khoa/Ngành/Lớp.
4. **Đổi năm tuyển sinh (Khóa cũ Read-only)**:
   - Đang chọn lớp `26T-N1` ở năm 2026, đổi sang năm 2025 → tự động reset bộ lọc lớp, cây cập nhật lại theo khóa 2025, ẩn nút `[+ Them moi]`, Sửa, Xóa; vẫn xem chi tiết và xuất Excel bình thường.
5. **Biên dịch**: `build.bat --build-only` thành công không lỗi.
