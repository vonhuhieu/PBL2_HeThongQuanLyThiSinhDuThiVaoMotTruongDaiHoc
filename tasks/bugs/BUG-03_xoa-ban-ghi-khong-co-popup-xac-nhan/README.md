# BUG-03: Thao tác xóa bản ghi ở các bảng danh mục & xét tuyển không có popup xác nhận
> **Trạng thái**: 🟢 DONE
> **Ngày tạo**: 27/11/2026 | **Ngày hoàn tất**: 27/11/2026
> **Liên quan**: Toàn bộ nút Xóa (`RenderCommonActionCell`) trong `pbl2_MySQL/src/AppGUI.cpp`.

## 1. Mô tả yêu cầu
- **Hiện trạng**: Chỉ màn *Quản lý hồ sơ thí sinh* có popup xác nhận xóa. Toàn bộ 7 màn hình còn lại (*Điểm chuẩn & Chỉ tiêu*, *Tân sinh viên & Lớp SH*, *Khoa đào tạo*, *Danh mục ngành*, *Chỉ tiêu tuyển sinh*, *Tỉnh/Thành phố*, *Giới tính*) khi bấm icon thùng rác đỏ đều xóa thẳng ngay lập tức, rất nguy hiểm nếu bấm nhầm.
- **Kết quả mong đợi**: Bấm nút xóa ở **mọi bảng** đều phải bật popup xác nhận (hiển thị rõ tên/mã đối tượng sắp xóa và 2 nút `[ XAC NHAN XOA ]` / `[ Huy Bo ]`). Chỉ khi người dùng xác nhận mới thực thi lệnh xóa.

## 2. Giải pháp xử lý
- **Tệp sửa**: `pbl2_MySQL/src/AppGUI.cpp`.
- **Thiết kế — Common Confirm Delete Modal dùng chung**:
  1. Định nghĩa `enum DeleteTargetType { DEL_NONE, DEL_KHOA, DEL_NGANH, DEL_NTK, DEL_TINHTHANH, DEL_GIOITINH, DEL_THISINH }` và state:
     - `bool showConfirmDeleteModal`
     - `DeleteTargetType deleteTargetType`
     - `string deleteTargetKey1`, `int deleteTargetNam`
     - `string deleteTargetTitle`, `string deleteTargetDesc`
  2. Khi bấm icon Xóa ở bất kỳ màn hình nào (trong 7 màn dùng chung): gán thông tin vào state trên và mở `showConfirmDeleteModal = true` (không gọi `ql.xoa...()` trực tiếp nữa). *(Riêng màn Quản lý hồ sơ thí sinh đã có `showDeleteModal` chi tiết sẵn nên giữ nguyên hoặc đồng bộ giao diện.)*
  3. Render 1 modal `"Xac Nhan Xoa Du Lieu"` tập trung ở khu vực Modals cuối `AppGUI::run`:
     - Hiện cảnh báo màu đỏ + thông tin đối tượng sắp xóa.
     - Bấm `[ XAC NHAN XOA ]` → switch theo `deleteTargetType` gọi đúng hàm xóa của `QuanLyThiSinh`, hiện toast thành công hoặc thông báo lỗi ràng buộc khóa ngoại nếu không xóa được.
     - Bấm `[ Huy Bo ]` → đóng popup, không làm thay đổi dữ liệu.

## 3. Hướng kiểm thử
| # | Kịch bản | Kết quả mong đợi |
| :-- | :-- | :-- |
| 1 | Bấm nút Xóa trên 1 dòng ở từng màn (Khoa, Ngành, Chỉ tiêu, Điểm chuẩn, Tân SV, Tỉnh/TP, Giới tính) | Đều bật popup xác nhận hiển thị đúng mã & tên đối tượng |
| 2 | Bấm `[ Huy Bo ]` | Popup đóng, bản ghi vẫn còn nguyên |
| 3 | Bấm `[ XAC NHAN XOA ]` với bản ghi hợp lệ | Bản ghi bị xóa khỏi bảng & MySQL, hiện toast thành công |
| 4 | Bấm `[ XAC NHAN XOA ]` với bản ghi đang bị ràng buộc (VD Khoa đang có Ngành) | Không xóa, hiện toast báo lỗi ràng buộc rõ ràng |

**Kết quả thực tế**: _(chưa triển khai)_
