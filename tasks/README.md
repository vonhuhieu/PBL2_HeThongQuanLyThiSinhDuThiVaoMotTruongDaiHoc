# TRACK LOG TOÀN DỰ ÁN PBL2 (ĐỀ TÀI 24)

> Quy trình: xem quy tắc "QUY TRÌNH QUẢN LÝ TASK & TRACK LOGS" trong rules toàn cục (`~/.gemini/config/AGENTS.md`).
> Trạng thái: 🟡 IN_PROGRESS | 🟢 DONE

## Task chức năng (`features/`)

| Mã | Tên task | Trạng thái | Ngày tạo | Sub-task | Bug con |
| :-- | :-- | :-- | :-- | :-- | :-- |
| [TASK-01](features/TASK-01_phan-lop-dong-theo-nganh/README.md) | Phân lớp sinh hoạt động theo từng ngành | 🟢 DONE | 24/11/2026 | 0 | 0 |
| [TASK-02](features/TASK-02_chuyen-giao-dien-tab-sang-sidebar/README.md) | Chuyển giao diện từ Tab sang Sidebar (kèm gỡ nhóm CSDL 3NF) | 🟢 DONE | 27/11/2026 | 1 ([SUB-01](features/TASK-02_chuyen-giao-dien-tab-sang-sidebar/subtasks/SUB-01_don-dep-man-hinh-thua/README.md) 🟢) | 0 |
| [TASK-03](features/TASK-03_tai-cau-truc-kien-truc-phan-tang/README.md) | Tái cấu trúc kiến trúc phân tầng Backend & tách màn hình Frontend | 🟢 DONE | 27/11/2026 | 2 ([SUB-01](features/TASK-03_tai-cau-truc-kien-truc-phan-tang/subtasks/SUB-01_tach-frontend-backend-va-chuan-hoa-include/README.md) 🟢, [SUB-02](features/TASK-03_tai-cau-truc-kien-truc-phan-tang/subtasks/SUB-02_chuyen-logic-sang-service-va-don-file-thua/README.md) 🟢) | 0 |
| [TASK-04](features/TASK-04_tinh-gon-header-xet-tuyen-va-thong-ke-ty-le-trung-tuyen/README.md) | Tinh gọn Header Xét tuyển & Thay Phổ điểm bằng Tỷ lệ Trúng tuyển / Trượt | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [TASK-05](features/TASK-05_go-bo-man-hinh-trung-lap-chi-tieu-tuyen-sinh/README.md) | Gỡ bỏ màn hình trùng lặp "Chỉ tiêu tuyển sinh" (gộp vào "Điểm chuẩn & Chỉ tiêu") | 🟢 DONE | 28/11/2026 | 0 | 0 |
| [TASK-06](features/TASK-06_bo-loc-nam-xet-tuyen-readonly-va-an-import-mau/README.md) | Bộ lọc Năm tuyển sinh (Read-only cho khóa cũ) & Ẩn nút Import mẫu trên nhóm Xét tuyển | 🟢 DONE | 28/11/2026 | 0 | 0 |
| [TASK-07](features/TASK-07_chuan-hoa-va-dung-chung-xuat-excel-toan-he-thong/README.md) | Chuẩn hóa & dùng chung hàm xuất Excel cho toàn bộ các màn hình (theo chuẩn Hồ sơ thí sinh) | 🟢 DONE | 28/11/2026 | 0 | 0 |
| [TASK-08](features/TASK-08_thiet-ke-lai-man-hinh-tan-sinh-vien-master-detail/README.md) | Thiết kế lại màn hình Tân sinh viên & Lớp sinh hoạt theo bố cục Master–Detail (Cây phân cấp) | 🟢 DONE | 28/11/2026 | 1 ([SUB-01](features/TASK-08_thiet-ke-lai-man-hinh-tan-sinh-vien-master-detail/subtasks/SUB-01_tu-dong-mo-cay-khi-tim-va-bo-loc-khoa-nganh-lop-theo-cap/README.md) 🟢) | 1 ([BUG-01](features/TASK-08_thiet-ke-lai-man-hinh-tan-sinh-vien-master-detail/bugs/BUG-01_loi-bien-dich-getMaGioiTinh-trong-TanSinhVienView/README.md) 🟢) |
| [TASK-09](features/TASK-09_bo-sung-thong-ke-va-thu-khoa-theo-khoa/README.md) | Bổ sung Thống kê & Thủ khoa theo từng Khoa tại màn hình Thủ khoa & Thống kê | 🟢 DONE | 28/11/2026 | 1 ([SUB-01](features/TASK-09_bo-sung-thong-ke-va-thu-khoa-theo-khoa/subtasks/SUB-01_chuan-hoa-2-bang-thu-khoa-theo-CommonTable/README.md) 🟢) | 0 |

## Bug độc lập (`bugs/`)

| Mã | Tên bug | Trạng thái | Ngày tạo | Sub-task | Bug con |
| :-- | :-- | :-- | :-- | :-- | :-- |
| [BUG-01](bugs/BUG-01_thieu-sap-xep-cot-cac-bang-dung-chung/README.md) | Thiếu sắp xếp theo cột trên các bảng dùng chung | 🟢 DONE | 27/11/2026 | 1 ([SUB-01](bugs/BUG-01_thieu-sap-xep-cot-cac-bang-dung-chung/subtasks/SUB-01_hien-thi-mac-dinh-icon-sort-tren-thead/README.md) 🟢) | 0 |
| [BUG-02](bugs/BUG-02_khong-keo-tha-thay-doi-do-rong-cot-bang/README.md) | Không kéo thả thay đổi độ rộng cột trên các bảng | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [BUG-03](bugs/BUG-03_xoa-ban-ghi-khong-co-popup-xac-nhan/README.md) | Thao tác xóa bản ghi không có popup xác nhận | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [BUG-04](bugs/BUG-04_them-moi-khong-quay-ve-trang-1/README.md) | Thêm mới bản ghi khi ở trang 2+ không tự quay về trang 1 | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [BUG-05](bugs/BUG-05_thieu-ngayTao-ngaySua-va-loi-xoa-lien-ket-nganh/README.md) | Thiếu `ngayTao`/`ngaySua` ở các bảng MySQL & lỗi xóa không đồng bộ ngành ↔ chỉ tiêu | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [BUG-06](bugs/BUG-06_thieu-validate-tuoi-toi-thieu-18/README.md) | Thiếu kiểm tra ràng buộc tuổi tối thiểu 18 tuổi cho thí sinh | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [BUG-07](bugs/BUG-07_dropdown-nganh-hien-thi-thua-ma-nganh/README.md) | Dropdown chọn ngành hiển thị thừa mã ngành bên cạnh tên ngành | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [BUG-08](bugs/BUG-08_khong-dong-bo-diem-liet-dong-khi-xet-tuyen/README.md) | Ngưỡng điểm liệt cấu hình động không được áp dụng khi chạy xét tuyển | 🟢 DONE | 27/11/2026 | 0 | 0 |
| [BUG-09](bugs/BUG-09_hotfix-migration-schema-repository-mapper-va-dong-bo/README.md) | Hotfix Auto-Migration Schema MySQL, tách sạch SQL về Repository, sửa `ThiSinhMapper` & đồng bộ UI/tài liệu | 🟢 DONE | 28/11/2026 | 0 | 0 |
| [BUG-10](bugs/BUG-10_loi-thu-tu-vong-lap-xet-tuyen-uu-tien-nv-thay-vi-diem/README.md) | Lỗi thuật toán xét tuyển ưu tiên thứ tự NV (NV1) thay vì điểm số | 🟢 DONE | 28/11/2026 | 0 | 0 |
| [BUG-11](bugs/BUG-11_trung-ma-sinh-vien-giua-cac-nganh-cung-khoa/README.md) | Trùng Mã Sinh Viên DUT (`maSinhVien`) giữa các ngành cùng trực thuộc một Khoa | 🟢 DONE | 28/11/2026 | 0 | 0 |
| [BUG-12](bugs/BUG-12_sai-trang-thai-khong-dat-diem-san-theo-tung-nganh/README.md) | Sai trạng thái "Không đạt điểm sàn" do so sánh sàn chung mặc định thay vì sàn riêng theo từng ngành | 🟢 DONE | 28/11/2026 | 0 | 0 |
| [BUG-13](bugs/BUG-13_xuat-excel-hien-thi-thua-dong-bo-loc-khong-su-dung/README.md) | Xuất Excel hiển thị thừa các dòng bộ lọc không được sử dụng | 🟢 DONE | 28/11/2026 | 0 | 0 |
