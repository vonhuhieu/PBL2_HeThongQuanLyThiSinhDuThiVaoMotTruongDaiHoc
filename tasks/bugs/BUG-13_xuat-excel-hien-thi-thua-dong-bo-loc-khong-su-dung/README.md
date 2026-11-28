# BUG-13: Xuất Excel hiển thị thừa các dòng thông tin bộ lọc không được sử dụng
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 28/11/2026 | **Ngày hoàn tất**: 28/11/2026
> **Liên quan**: `backend/service/BaoCaoService.cpp` (`xuatBaoCaoExcel`).

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  - Khi xuất báo cáo Excel từ màn hình *Quản lý hồ sơ thí sinh*, phần tiêu đề luôn in cứng đủ 6 dòng bộ lọc kể cả những bộ lọc người dùng không dùng hoặc không áp dụng (VD: `Khoa dao tao: (Khong ap dung)`, `Nganh trung tuyen: (Khong ap dung)`, `Lop sinh hoat: (Khong ap dung)`, `Tu khoa tim kiem: (Tat ca)`), khiến phần đầu trang Excel dài và rối mắt.
- **Kết quả mong đợi**:
  - Chỉ hiển thị những dòng bộ lọc **thực sự đang được người dùng sử dụng**; bộ lọc nào để mặc định (`Tat ca` / rỗng / không áp dụng) thì **ẩn hoàn toàn dòng đó**.
  - Luôn giữ lại 2 dòng thông tin tổng quan bắt buộc: `Ngay xuat bao cao` và `Tong so ho so phu hop`.

## 2. Giải pháp xử lý
- Cập nhật `BaoCaoService::xuatBaoCaoExcel(...)` trong `backend/service/BaoCaoService.cpp`:
  - `Nam tuyen sinh`: chỉ in khi `params.filterNam > 0`.
  - `Ket qua xet tuyen`: chỉ in khi `params.filterStatus == 1` (`Trung tuyen`) hoặc `params.filterStatus == 2` (`Khong dat`).
  - `Khoa dao tao`: chỉ in khi `params.filterStatus != 2` và `!params.filterKhoa.empty()` (hoặc `!tenKhoaFilter.empty()`).
  - `Nganh trung tuyen`: chỉ in khi `params.filterStatus != 2` và `!params.filterNganh.empty()` (hoặc `!tenNganhFilter.empty()`).
  - `Lop sinh hoat`: chỉ in khi `params.filterStatus != 2` và `!params.filterLop.empty()`.
  - `Tu khoa tim kiem`: chỉ in khi `!Utils::trim(params.keyword).empty()`.
  - Luôn in `Ngay xuat bao cao` và `Tong so ho so phu hop`.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Lọc `Nam = 2026`, `Ket qua = Khong dat` rồi bấm `[ Xuat Excel ]` | Header Excel chỉ hiện 2 dòng lọc (`Nam tuyen sinh: 2026 (Khoa K26)` và `Ket qua xet tuyen: Khong dat`) + Ngày xuất + Tổng số hồ sơ; **không hiện** Khoa/Ngành/Lớp/Từ khóa |
| 2 | Lọc thêm `Khoa`, `Nganh`, `Tu khoa` (với `Ket qua = Trung tuyen`) rồi xuất Excel | Chỉ hiện đúng các dòng bộ lọc đã chọn |
| 3 | Bỏ toàn bộ bộ lọc (`Nam = Tat ca`, `Ket qua = Tat ca`, không từ khóa) rồi xuất Excel | Header Excel gọn sạch chỉ có Tiêu đề + Ngày xuất + Tổng số hồ sơ |

**Kết quả thực tế**: Đã cập nhật `BaoCaoService::xuatBaoCaoExcel(...)` chỉ in các dòng bộ lọc thực sự được áp dụng; bỏ qua hoàn toàn các dòng `(Tat ca)` / `(Khong ap dung)`. Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**. Chờ đệ tử kiểm thử.
