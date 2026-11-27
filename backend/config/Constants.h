#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

namespace AdmissionConst {
    // 1. Quy định điểm thi và ngưỡng xét tuyển
    const double DIEM_LIET          = 1.00;     // Môn thi <= 1.00 là điểm liệt
    const double DIEM_SAN_MAC_DINH  = 15.00;    // Điểm sàn tối thiểu nhận hồ sơ
    const double DIEM_CHUAN_MAC_DINH= 22.00;    // Điểm chuẩn chung khởi tạo mặc định
    const double DIEM_TOI_DA_MON    = 10.00;    // Điểm tối đa mỗi môn thi
    const double DIEM_TOI_THIEU_MON = 0.00;     // Điểm tối thiểu mỗi môn thi
    const int    SO_MON_THI         = 3;        // Tổ hợp 3 môn thi A00 (Toán - Lý - Hóa)
    const int    TUOI_TOI_THIEU     = 18;       // Tuổi tối thiểu của thí sinh dự thi đại học

    // 2. Kết quả xét tuyển & Trạng thái nguyện vọng
    const std::string KET_QUA_TRUNG_TUYEN = "TRUNG TUYEN";
    const std::string KET_QUA_KHONG_DAT   = "Khong dat";
    const std::string KET_QUA_DIEM_LIET   = "Diem liet";
    const std::string KET_QUA_DANG_XET    = "Dang xet tuyen";
    const std::string KET_QUA_KHONG_DAT_SAN = "Khong dat diem san";
    
    const std::string TT_NV_TRUNG_TUYEN   = "TRUNG TUYEN";
    const std::string TT_NV_KHONG_TRUNG   = "KHONG TRUNG TUYEN";
    const std::string TT_NV_DANG_XET      = "DANG XET";

    // 3. Phân khúc thang điểm phổ điểm (5 mức chuẩn)
    const double MOC_XUAT_SAC   = 27.00;
    const double MOC_GIOI       = 24.00;
    const double MOC_KHA        = 21.00;
    const double MOC_TRUNG_BINH = 15.00;

    const std::string TEN_MUC_XUAT_SAC   = "Muc diem Rat Cao (Xuat sac)";
    const std::string TEN_MUC_GIOI       = "Muc diem Cao (Gioi)";
    const std::string TEN_MUC_KHA        = "Muc diem Kha";
    const std::string TEN_MUC_TRUNG_BINH = "Muc diem Trung binh";
    const std::string TEN_MUC_THAP       = "Muc diem Thap";

    // 4. Quy chuẩn tuyển sinh & Lớp sinh hoạt Bách Khoa Đà Nẵng (DUT)
    const int         NAM_TUYEN_SINH_MAC_DINH = 2026;       // Khóa tuyển sinh mặc định (K26)
    const int         SI_SO_LOP_CHUAN         = 30;         // Sĩ số chuẩn của 1 lớp sinh hoạt DUT
    const int         MAX_NGUYEN_VONG         = 3;          // Tối đa 3 nguyện vọng
    const std::string MA_TRUONG_DUT           = "DDK";       // Mã trường ĐH Bách khoa - ĐH Đà Nẵng
    const std::string TEN_TRUONG_MAC_DINH     = "TRUONG DAI HOC BACH KHOA - DAI HOC DA NANG";

    // 5. Mã danh mục hệ thống (Mnemonic Natural Keys)
    const std::string GT_NAM            = "NAM";  // Nam
    const std::string GT_NU             = "NU";   // Nữ
    const std::string GT_KHAC           = "KHAC"; // Khác
    const std::string MA_TINH_MAC_DINH  = "48";   // TP. Đà Nẵng

    // 6. Cấu hình phân trang (Pagination Server-side / Client-side)
    const int PAGE_SIZE_DEFAULT         = 10;                     // Mặc định 10 bản ghi mỗi trang
    const int PAGE_SIZE_OPTIONS[4]      = { 10, 25, 50, 100 };    // Các mức lựa chọn số bản ghi
    const int SO_LUONG_PAGE_SIZE_OPTIONS = 4;
}

namespace SidebarUI {
    const float WIDTH_EXPANDED        = 240.0f;
    const float WIDTH_COLLAPSED       = 56.0f;
    const float HEADER_HEIGHT         = 72.0f;
    const float ITEM_HEIGHT           = 34.0f;
    const float BADGE_SIZE            = 26.0f;
    const float ACCENT_BAR_WIDTH      = 3.5f;
    const float PAGINATION_RESERVE_H  = 46.0f;
    const float MIN_TABLE_HEIGHT      = 160.0f;

    // Bảng màu Sidebar đồng bộ với giao diện hệ thống DUT
    const float BG_R        = 0.08f, BG_G        = 0.11f, BG_B        = 0.16f, BG_A        = 1.00f;
    const float GROUP_R     = 1.00f, GROUP_G     = 0.85f, GROUP_B     = 0.35f, GROUP_A     = 1.00f;
    const float TEXT_R      = 0.78f, TEXT_G      = 0.82f, TEXT_B      = 0.88f, TEXT_A      = 1.00f;
    const float HOVER_R     = 0.16f, HOVER_G     = 0.22f, HOVER_B     = 0.32f, HOVER_A     = 1.00f;
    const float ACTIVE_BG_R = 0.20f, ACTIVE_BG_G = 0.40f, ACTIVE_BG_B = 0.70f, ACTIVE_BG_A = 1.00f;
    const float ACCENT_R    = 0.35f, ACCENT_G    = 0.75f, ACCENT_B    = 1.00f, ACCENT_A    = 1.00f;
    const float BADGE_BG_R  = 0.14f, BADGE_BG_G  = 0.21f, BADGE_BG_B  = 0.32f, BADGE_BG_A  = 1.00f;
}

#endif // CONSTANTS_H
