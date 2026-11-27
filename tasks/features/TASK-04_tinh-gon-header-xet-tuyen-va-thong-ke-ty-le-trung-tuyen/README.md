# TASK-04: Tinh gọn Header Xét tuyển & Thay Phổ điểm bằng Thống kê Tỷ lệ Trúng tuyển / Trượt
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Nhóm màn hình *Xét tuyển & Thống kê* (`AdmissionHeader.cpp`, `ThuKhoaPhoDiemView.cpp`, `SidebarComponent.cpp`, `XetTuyenService.h/.cpp`).

## 1. Mô tả yêu cầu
- **Hiện trạng**:
  1. Trên 3 màn hình thuộc nhóm *Xét tuyển & Thống kê* (*Điểm chuẩn & Chỉ tiêu*, *Tân sinh viên & Lớp SH*, *Thủ khoa & Phổ điểm*), thanh điều khiển chung (`AdmissionHeader.cpp`) đang có nút `[ Xuat DS Trung Tuyen DUT ]` bị dư thừa (do bên dưới đã có nút `[ Xuat Excel ]` chuẩn của bảng dùng chung).
  2. Ở màn hình *Thủ khoa & Phổ điểm* (`ThuKhoaPhoDiemView.cpp`), khung bên phải đang hiển thị biểu đồ *Phân tích phổ điểm 5 mức* vốn ít ý nghĩa trực tiếp đối với công tác quản lý xét tuyển vào trường.
- **Mục tiêu**:
  1. Gỡ bỏ nút `[ Xuat DS Trung Tuyen DUT ]` dư thừa khỏi `AdmissionHeader.cpp`.
  2. Thay thế khung bên phải của màn hình Thủ khoa từ *Phổ điểm* thành **Thống kê Tỷ lệ Trúng tuyển & Tỷ lệ Trượt** (theo khóa tuyển sinh hiện hành):
     - Hiển thị rõ 2 chỉ số chính (ProgressBar + số lượng + `%`):
       - **Trúng tuyển** (màu xanh lá) + phân rã chi tiết theo **NV1 / NV2 / NV3**.
       - **Không trúng tuyển (Trượt)** (màu đỏ) + phân rã chi tiết nguyên nhân: **Điểm liệt** (theo ngưỡng động), **Dưới điểm sàn**, và **Không đủ điểm chuẩn / Hết chỉ tiêu**.
     - Đổi nhãn menu trên Sidebar từ `"Thu khoa & Pho diem"` → `"Thu khoa & Thong ke"` (gọn gàng, đúng nghĩa).
  3. Toàn bộ logic đếm/thống kê đặt đúng tại `backend/service/XetTuyenService` (tuân thủ Thin Controller – Fat Service).

## 2. Giải pháp xử lý
1. **Backend (`XetTuyenService` + `QuanLyThiSinh`)**:
   - Thêm struct `ThongKeTrungTuyen` (hoặc hàm `tinhThongKeTrungTuyen(int namTuyenSinh, ...)` trong `XetTuyenService.h/.cpp`) trả về:
     - `tongThiSinh`, `soTrungTuyen`, `soTruot`
     - `trungNV1`, `trungNV2`, `trungNV3`
     - `truotDiemLiet`, `truotDiemSan`, `truotDiemChuan`
   - Ủy quyền 1 dòng qua `QuanLyThiSinh` (Thin Controller).
2. **Frontend**:
   - `frontend/components/views/xettuyen/AdmissionHeader.cpp`: Xóa bỏ nút `[ Xuat DS Trung Tuyen DUT ]`, chỉ giữ lại tiêu đề khóa và nút `[ >> CHAY XET TUYEN & CHOT DIEM CHUAN DUT << ]`.
   - `frontend/components/views/xettuyen/ThuKhoaPhoDiemView.cpp`: Thay toàn bộ cột 2 từ *Phổ điểm 5 mức* sang bảng **THỐNG KÊ TỶ LỆ TRÚNG TUYỂN / TRƯỢT (KHÓA YYYY)** với 2 thanh tiến độ chính (Trúng tuyển / Trượt) và các thanh phân rã chi tiết (NV1/NV2/NV3 và nguyên nhân trượt).
   - `frontend/components/dungchung/SidebarComponent.cpp`: Đổi nhãn mục `PAGE_THUKHOA_PHODIEM` thành `"Thu khoa & Thong ke"`.
3. Biên dịch `build.bat --build-only` đảm bảo 0 lỗi.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Kiểm tra cả 3 màn hình nhóm *Xét tuyển & Thống kê* | Không còn nút `[ Xuat DS Trung Tuyen DUT ]` ở góc phải trên cùng |
| 2 | Vào màn hình *Thủ khoa & Thống kê* | Cột trái hiện bảng Thủ khoa; cột phải hiện **Tỷ lệ Trúng tuyển / Tỷ lệ Trượt** kèm phân rã NV1/NV2/NV3 và nguyên nhân trượt (Điểm liệt, Dưới sàn, Không đạt điểm chuẩn) |
| 3 | Đổi ngưỡng điểm liệt hoặc chỉ tiêu rồi bấm *Chạy Xét Tuyển* | Số liệu & phần trăm Trúng tuyển / Trượt cập nhật tức thì chính xác (`trungTuyen + truot == tongThiSinh`) |

**Kết quả thực tế**:
- Đã gỡ nút `[ Xuat DS Trung Tuyen DUT ]` dư thừa trong `AdmissionHeader.cpp`.
- Đã bổ sung `ThongKeTrungTuyen` và `XetTuyenService::tinhThongKeTrungTuyen(int)` (ủy quyền 1 dòng qua `QuanLyThiSinh`).
- Đã thay khung Phổ điểm trong `ThuKhoaPhoDiemView.cpp` bằng biểu đồ **Thống kê Tỷ lệ Trúng tuyển / Trượt** (kèm phân rã NV1/NV2/NV3 và nguyên nhân trượt: Điểm liệt, Dưới điểm sàn, Không đủ điểm chuẩn) và đổi nhãn sidebar thành `"Thu khoa & Thong ke"`.
- Biên dịch `build.bat --build-only`: **Pass (exit code 0, 0 lỗi)**. Chờ đệ tử kiểm thử.
