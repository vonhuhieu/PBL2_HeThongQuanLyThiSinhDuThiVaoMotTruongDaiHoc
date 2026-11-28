# TASK-07: Chuẩn hóa & dùng chung hàm xuất Excel cho toàn bộ các màn hình (theo chuẩn Hồ sơ thí sinh)
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: `BaoCaoService.h/.cpp`, `QuanLyThiSinh.h/.cpp`, `DiemChuanView.cpp`, `TanSinhVienView.cpp`, `KhoaView.cpp`, `DanhMucNganhView.cpp`, `TinhThanhView.cpp`, `GioiTinhView.cpp`; tiếp nối [BUG-13](../../bugs/BUG-13_xuat-excel-hien-thi-thua-dong-bo-loc-khong-su-dung/README.md).

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  1. Chỉ màn hình *Quản lý hồ sơ thí sinh* (`xuatBaoCaoExcel`) có giao diện Excel chuẩn (Calibri, xanh navy `#1F4E79`, mỗi bộ lọc 1 hàng riêng và chỉ hiện bộ lọc đang dùng, tách riêng 2 hàng `Ngay xuat bao cao` và `Tong so ho so phu hop`, tự mở file sau khi xuất).
  2. 6 màn hình còn lại (`DiemChuanView`, `TanSinhVienView`, `KhoaView`, `DanhMucNganhView`, `TinhThanhView`, `GioiTinhView`) gọi `xuatBangDuLieuExcel` đang bị 3 lỗi:
     - Chưa hiển thị thông tin các bộ lọc người dùng đang áp dụng (Khoa, Từ khóa, Năm...).
     - Gộp chung `Ngay xuat` và `Tong so` trên cùng 1 hàng (`Ngay xuat: ... | Tong so: ...`) và dùng style cũ (`Segoe UI`, xanh lá `#0B4F35`) lệch chuẩn.
     - 4 màn hình danh mục (`KhoaView`, `DanhMucNganhView`, `TinhThanhView`, `GioiTinhView`) khi xuất Excel còn chưa lọc dữ liệu theo bộ lọc/từ khóa đang nhập trên màn hình.
- **Mục tiêu**:
  1. Dùng chung **1 chuẩn template & style Excel duy nhất** (lấy UI xuất Excel của *Hồ sơ thí sinh* làm chuẩn) cho toàn bộ 7 màn hình.
  2. Hỗ trợ truyền danh sách `filterLines` (chỉ in các bộ lọc thực sự đang áp dụng), tách riêng 2 dòng `Ngay xuat bao cao` và `Tong so ... phu hop`.
  3. Toàn bộ 6 màn hình đều lọc đúng dữ liệu theo bộ lọc đang active trên UI, truyền đủ `filterLines`, và tự mở file Excel ngay sau khi xuất.

## 2. Giải pháp xử lý
1. **`backend/service/BaoCaoService.h/.cpp`**:
   - Tách hàm helper dùng chung `writeExcelWorkbookHeader(...)` áp dụng chuẩn style `Calibri` + `#1F4E79` + header trường + tiêu đề báo cáo + danh sách `filterLines` (mỗi bộ lọc 1 dòng căn giữa) + 1 dòng riêng `Ngay xuat bao cao` + 1 dòng riêng in đậm `Tong so ... phu hop`.
   - Nâng cấp `xuatBangDuLieuExcel(...)` hỗ trợ thêm `const Vector<string>& filterLines = Vector<string>()` và `const string& unitLabel = "ban ghi"` (tái sử dụng `writeExcelWorkbookHeader`, đồng thời tái sử dụng cùng helper cho `xuatBaoCaoExcel` để 100% thống nhất).
2. **`backend/controller/QuanLyThiSinh.h/.cpp`** (Thin Controller):
   - Cập nhật wrapper `xuatBangDuLieuExcel(...)` chuyển tiếp `filterLines` và `unitLabel` sang `BaoCaoService`.
3. **6 màn hình Frontend**:
   - `DiemChuanView.cpp`: truyền `filterLines` (`Nam tuyen sinh`, `Khoa dao tao`, `Tu khoa tim kiem` — chỉ thêm khi thực sự đang lọc), `unitLabel = "nganh"`, mở file sau khi xuất.
   - `TanSinhVienView.cpp`: truyền `filterLines` (`Nam tuyen sinh`, `Khoa dao tao`, `Tu khoa tim kiem`), `unitLabel = "tan sinh vien"`, mở file sau khi xuất.
   - `KhoaView.cpp`: xuất đúng `filteredKhoa`, truyền `Tu khoa tim kiem` nếu có, `unitLabel = "khoa"`, mở file sau khi xuất.
   - `DanhMucNganhView.cpp`: xuất đúng `filteredNganh`, truyền `Khoa truc thuoc` & `Tu khoa tim kiem` nếu có, `unitLabel = "nganh"`, mở file sau khi xuất.
   - `TinhThanhView.cpp`: xuất đúng `filteredTT`, truyền `Tu khoa tim kiem` nếu có, `unitLabel = "tinh/thanh pho"`, mở file sau khi xuất.
   - `GioiTinhView.cpp`: xuất đúng `filteredGT`, truyền `Tu khoa tim kiem` nếu có, `unitLabel = "gioi tinh"`, mở file sau khi xuất.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Vào *Điểm chuẩn & Chỉ tiêu*, lọc Khoa `CKHI` + từ khóa `o to` rồi bấm `[ Xuat Excel ]` | File Excel tự mở; giao diện giống hệt Hồ sơ thí sinh (Calibri, xanh navy `#1F4E79`); hiện đúng 3 dòng lọc (`Nam tuyen sinh: 2026 (Khoa K26)`, `Khoa dao tao: Khoa Co khi`, `Tu khoa tim kiem: o to`); `Ngay xuat bao cao` và `Tong so nganh phu hop: 1 nganh` nằm tách thành **2 hàng riêng** |
| 2 | Vào *Tân sinh viên*, *Danh mục ngành*, *Khoa*, *Tỉnh/TP*, *Giới tính*, thử lọc/tìm kiếm rồi xuất Excel | Dữ liệu xuất ra khớp đúng bộ lọc đang chọn, chỉ hiện dòng bộ lọc đang dùng, đồng nhất 100% UI |
| 3 | Xuất Excel khi không nhập từ khóa / để `Tat ca` | Ẩn sạch các dòng bộ lọc không sử dụng, chỉ hiện Tiêu đề + Ngày xuất + Tổng số bản ghi |

**Kết quả thực tế**:
- Đã tách 2 helper dùng chung `writeExcelCommonStyles` (font **Times New Roman**, xanh navy `#1F4E79`) và `writeExcelReportHeader` trong `BaoCaoService.cpp` để **toàn bộ 7 màn hình** dùng chung 100% một chuẩn giao diện Excel (mỗi bộ lọc đang dùng 1 hàng riêng, tách riêng 2 hàng `Ngay xuat bao cao` và `Tong so ... phu hop`).
- Đã nâng cấp `xuatBangDuLieuExcel(...)` nhận `filterLines` + `unitLabel` (ủy quyền qua `QuanLyThiSinh`) và thêm `OpenFileInDefaultApp(...)` trong `CommonTable.h/.cpp`.
- Đã cập nhật toàn bộ 6 màn hình (`DiemChuanView`, `TanSinhVienView`, `KhoaView`, `DanhMucNganhView`, `TinhThanhView`, `GioiTinhView`) lọc đúng dữ liệu theo bộ lọc đang active, truyền đủ `filterLines`, và tự mở file Excel ngay sau khi xuất.
- Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**. Chờ đệ tử kiểm thử.
