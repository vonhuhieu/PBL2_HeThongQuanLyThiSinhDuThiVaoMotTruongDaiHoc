#ifndef GUI_APP_UI_STATE_H
#define GUI_APP_UI_STATE_H

#include <string>
#include <cstring>
#include <cstdio>
#include "backend/config/Constants.h"
#include "backend/controller/QuanLyThiSinh.h"
#include "frontend/components/dungchung/TableState.h"
#include "frontend/components/dungchung/SidebarComponent.h"
#include "frontend/components/dungchung/FormControls.h"
#include "frontend/components/dungchung/ConfirmDeleteModal.h"

struct AppUIState {
    // Điều hướng Sidebar
    PageId activePage = PAGE_HOSO_THISINH;
    bool sidebarCollapsed = false;

    // Toast notification
    bool showToast = false;
    std::string toastMsg = "";
    float toastTimer = 0.0f;

    // ==================== MÀN 1: HỒ SƠ THÍ SINH ====================
    char filterBuf[128] = "";
    int filterStatus = 0; // 0: Tat ca, 1: Trung tuyen, 2: Khong dat
    int filterNam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
    std::string filterKhoa = "";
    std::string filterNganh = "";
    std::string filterLop = "";

    int selectedRow = -1;
    std::string selectedSBD = "";

    int currentPage = 1;
    int pageSizeIndex = 0;
    int sortCol = 0;
    bool sortAsc = false;
    int targetJumpPage = 1;

    char lastFilterBuf[128] = "";
    int lastFilterStatus = 0;
    int lastFilterNam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
    std::string lastFilterKhoa = "";
    std::string lastFilterNganh = "";
    std::string lastFilterLop = "";

    bool showDetailModal = false;
    bool showAddModal = false;
    bool showEditModal = false;
    bool showDeleteModal = false;

    char bufSBD[32] = "";
    char bufCCCD[32] = "";
    char bufHoTen[64] = "";
    int  formNgay = 15;
    int  formThang = 5;
    int  formNam = 2005;
    std::string formQueQuanMa = AdmissionConst::MA_TINH_MAC_DINH;
    std::string formGioiTinhMa = AdmissionConst::GT_NAM;
    float formToan = 8.0f;
    float formLy = 8.0f;
    float formHoa = 8.0f;
    std::string formErrorMsg = "";
    std::string formNV1 = "7480201B";
    std::string formNV2 = "7480201";
    std::string formNV3 = "7520216";

    // ==================== NHÓM XÉT TUYỂN ====================
    char searchDiemChuan[64] = "";
    // Filter & Sort state cho nhom Xet tuyen & Thong ke
    int filterXetTuyenNam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
    std::string filterDiemChuanKhoa = "ALL";
    PaginationState pagDiemChuan;

    char searchTanSV[64] = "";
    char searchTanSVTree[64] = "";
    std::string lastSearchTanSVTree = "";
    std::string filterTanSVKhoa = "ALL";
    std::string filterTanSVNganh = "ALL";
    std::string filterTanSVLop = "ALL";
    int tanSVTreeDepth = 0; // 0: Tat ca, 1: Khoa, 2: Nganh, 3: Lop (khoa bo loc tuong ung)
    int lastTanSVNam = -1;
    PaginationState pagTanSV;
    PaginationState pagThuKhoa;
    PaginationState pagThongKeKhoa;

    // ==================== NHÓM DANH MỤC ====================
    // Khoa
    char searchKhoa[64] = "";
    PaginationState pagKhoa;
    bool showAddKhoaModal = false;
    char addKhoaMa[16] = "";
    char addKhoaTen[128] = "";
    char addKhoaMaDUT[16] = "";
    std::string addKhoaError = "";
    bool showEditKhoaModal = false;
    char editKhoaMa[16] = "";
    char editKhoaTen[128] = "";
    char editKhoaMaDUT[16] = "";
    std::string editKhoaError = "";
    bool showViewKhoaModal = false;
    Khoa viewKhoaData;

    // Danh mục ngành
    char searchNganh[64] = "";
    std::string filterNganhKhoa = "ALL";
    PaginationState pagNganh;
    bool showAddNganhModal = false;
    char addNganhMa[32] = "";
    char addNganhTen[150] = "";
    std::string addNganhKhoa = "CNTT";
    char addNganhTienTo[32] = "";
    std::string addNganhError = "";
    bool showEditNganhModal = false;
    char editNganhMa[32] = "";
    char editNganhTen[150] = "";
    std::string editNganhKhoa = "CNTT";
    char editNganhTienTo[32] = "";
    std::string editNganhError = "";
    bool showViewNganhModal = false;
    DanhMucNganh viewNganhData;

    // Chỉ tiêu tuyển sinh (Ngành theo khóa học)
    bool showAddNTKModal = false;
    int addNTKNam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
    std::string addNTKMa = "7480201B";
    int addNTKChiTieu = 50;
    int addNTKSoLop = 2;
    float addNTKDiemSan = 15.0f;
    std::string addNTKError = "";
    bool showEditNTKModal = false;
    int editNTKNam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
    std::string editNTKMa = "";
    int editNTKChiTieu = 50;
    int editNTKSoLop = 2;
    float editNTKDiemSan = 15.0f;
    std::string editNTKError = "";
    bool showViewNTKModal = false;
    NganhTheoKhoaHoc viewNTKData;

    // Tỉnh / Thành phố
    char searchTinhThanh[64] = "";
    PaginationState pagTinhThanh;
    bool showAddTinhThanhModal = false;
    char addTinhThanhMa[16] = "";
    char addTinhThanhTen[128] = "";
    char addTinhThanhLoai[64] = "Tinh";
    std::string addTinhThanhError = "";
    bool showEditTinhThanhModal = false;
    char editTinhThanhMa[16] = "";
    char editTinhThanhTen[128] = "";
    char editTinhThanhLoai[64] = "";
    std::string editTinhThanhError = "";
    bool showViewTinhThanhModal = false;
    TinhThanh viewTinhThanhData;

    // Giới tính
    char searchGioiTinh[64] = "";
    PaginationState pagGioiTinh;
    bool showAddGioiTinhModal = false;
    char addGioiTinhMa[16] = "";
    char addGioiTinhTen[64] = "";
    char addGioiTinhDesc[128] = "";
    std::string addGioiTinhError = "";
    bool showEditGioiTinhModal = false;
    char editGioiTinhMa[16] = "";
    char editGioiTinhTen[64] = "";
    char editGioiTinhDesc[128] = "";
    std::string editGioiTinhError = "";
    bool showViewGioiTinhModal = false;
    GioiTinh viewGioiTinhData;

    // Tham số hệ thống
    char bufTenTruong[128] = "";
    char bufNamTuyenSinh[32] = "";
    float formDiemLiet = (float)AdmissionConst::DIEM_LIET;

    // ==================== COMMON CONFIRM DELETE MODAL (BUG-03) ====================
    bool showConfirmDeleteModal = false;
    DeleteTargetType deleteTargetType = DEL_NONE;
    std::string deleteTargetKey = "";
    int deleteTargetNam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
    std::string deleteTargetTitle = "";
    std::string deleteTargetDesc = "";

    void initFromBackend(const QuanLyThiSinh& ql) {
        formDiemLiet = (float)ql.getDiemLiet();
        std::strncpy(bufTenTruong, ql.getTenTruong().c_str(), sizeof(bufTenTruong) - 1);
        bufTenTruong[sizeof(bufTenTruong) - 1] = '\0';
        int sysD = 1, sysM = 1, sysY = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
        getCurrentSystemDate(sysD, sysM, sysY);
        std::sprintf(bufNamTuyenSinh, "%d", sysY);
    }

    void notify(const std::string& msg) {
        showToast = true;
        toastMsg = msg;
        toastTimer = 0.0f;
    }

    void requestDelete(DeleteTargetType type, const std::string& key, const std::string& title,
                       const std::string& desc, int nam = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH) {
        deleteTargetType = type;
        deleteTargetKey = key;
        deleteTargetNam = nam;
        deleteTargetTitle = title;
        deleteTargetDesc = desc;
        showConfirmDeleteModal = true;
    }

    void prepareAddThiSinh(const QuanLyThiSinh& ql) {
        std::string autoSBD = ql.sinhSoBaoDanhMoi();
        std::strncpy(bufSBD, autoSBD.c_str(), sizeof(bufSBD) - 1);
        bufSBD[sizeof(bufSBD) - 1] = '\0';
        bufCCCD[0] = '\0';
        bufHoTen[0] = '\0';
        int curD = 1, curM = 1, curY = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
        getCurrentSystemDate(curD, curM, curY);
        formNgay = curD;
        formThang = curM;
        formNam = curY - AdmissionConst::TUOI_TOI_THIEU;
        formQueQuanMa = AdmissionConst::MA_TINH_MAC_DINH;
        formGioiTinhMa = AdmissionConst::GT_NAM;
        formToan = 8.0f;
        formLy = 8.0f;
        formHoa = 8.0f;
        formNV1 = "7480201B";
        formNV2 = "7480201";
        formNV3 = "7520216";
        formErrorMsg = "";
        showAddModal = true;
    }

    void populateEditThiSinh(const ThiSinh& ts) {
        selectedSBD = ts.getSoBaoDanh();
        std::strncpy(bufSBD, ts.getSoBaoDanh().c_str(), sizeof(bufSBD) - 1);
        bufSBD[sizeof(bufSBD) - 1] = '\0';
        std::strncpy(bufCCCD, ts.getSoCCCD().c_str(), sizeof(bufCCCD) - 1);
        bufCCCD[sizeof(bufCCCD) - 1] = '\0';
        std::strncpy(bufHoTen, ts.getHoTen().c_str(), sizeof(bufHoTen) - 1);
        bufHoTen[sizeof(bufHoTen) - 1] = '\0';
        std::string ns = ts.getNgaySinh();
        if (ns.length() == 10 && ns[2] == '/' && ns[5] == '/') {
            try {
                formNgay = std::stoi(ns.substr(0, 2));
                formThang = std::stoi(ns.substr(3, 2));
                formNam = std::stoi(ns.substr(6, 4));
            } catch (...) {
                getCurrentSystemDate(formNgay, formThang, formNam);
            }
        } else {
            getCurrentSystemDate(formNgay, formThang, formNam);
        }
        formQueQuanMa = ts.getQueQuan();
        formGioiTinhMa = ts.getGioiTinh();
        formToan = (float)ts.getDiemToan();
        formLy = (float)ts.getDiemLy();
        formHoa = (float)ts.getDiemHoa();
        formErrorMsg = "";
        formNV1 = ""; formNV2 = ""; formNV3 = "";
        for (size_t nvIdx = 0; nvIdx < ts.getDsNguyenVong().size(); ++nvIdx) {
            if (ts.getDsNguyenVong()[nvIdx].thuTuNV == 1) formNV1 = ts.getDsNguyenVong()[nvIdx].maNganh;
            else if (ts.getDsNguyenVong()[nvIdx].thuTuNV == 2) formNV2 = ts.getDsNguyenVong()[nvIdx].maNganh;
            else if (ts.getDsNguyenVong()[nvIdx].thuTuNV == 3) formNV3 = ts.getDsNguyenVong()[nvIdx].maNganh;
        }
        showEditModal = true;
    }
};

#endif // GUI_APP_UI_STATE_H
