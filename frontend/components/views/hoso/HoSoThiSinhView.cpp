#include "frontend/components/views/hoso/HoSoThiSinhView.h"
#include "frontend/components/dungchung/CommonTable.h"
#include "frontend/components/dungchung/FormControls.h"
#include "backend/common/Utils.h"
#include "backend/config/Constants.h"
#include "imgui.h"
#include <cstdio>
#include <cstring>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;

void RenderHoSoThiSinhView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& filterBuf = st.filterBuf; auto& filterStatus = st.filterStatus; auto& filterNam = st.filterNam;
    auto& filterKhoa = st.filterKhoa; auto& filterNganh = st.filterNganh; auto& filterLop = st.filterLop;
    auto& selectedRow = st.selectedRow; auto& selectedSBD = st.selectedSBD;
    auto& currentPage = st.currentPage; auto& pageSizeIndex = st.pageSizeIndex;
    auto& sortCol = st.sortCol; auto& sortAsc = st.sortAsc; auto& targetJumpPage = st.targetJumpPage;
    auto& lastFilterBuf = st.lastFilterBuf; auto& lastFilterStatus = st.lastFilterStatus; auto& lastFilterNam = st.lastFilterNam;
    auto& lastFilterKhoa = st.lastFilterKhoa; auto& lastFilterNganh = st.lastFilterNganh; auto& lastFilterLop = st.lastFilterLop;
    auto& showDetailModal = st.showDetailModal; auto& showAddModal = st.showAddModal;
    auto& showEditModal = st.showEditModal; auto& showDeleteModal = st.showDeleteModal;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;
    auto& bufSBD = st.bufSBD; auto& bufCCCD = st.bufCCCD; auto& bufHoTen = st.bufHoTen;
    auto& formNgay = st.formNgay; auto& formThang = st.formThang; auto& formNam = st.formNam;
    auto& formQueQuanMa = st.formQueQuanMa; auto& formGioiTinhMa = st.formGioiTinhMa;
    auto& formToan = st.formToan; auto& formLy = st.formLy; auto& formHoa = st.formHoa;
    auto& formErrorMsg = st.formErrorMsg; auto& formNV1 = st.formNV1; auto& formNV2 = st.formNV2; auto& formNV3 = st.formNV3;

                ImGui::Spacing();

                // HÀNG BỘ LỌC 1: Tìm kiếm từ khóa, Kết quả, Năm tuyển sinh, Khoa đào tạo & Nút chức năng
                ImGui::Text("Tim kiem:");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(210);
                ImGui::InputTextWithHint("##filter", "SBD, CCCD, Ho ten, Que...", filterBuf, IM_ARRAYSIZE(filterBuf));

                // Năm tuyển sinh (được đưa lên trước Kết quả theo chuẩn phân cấp)
                ImGui::SameLine();
                ImGui::Text("Nam:");
                ImGui::SameLine();
                char currentNamLabel[32];
                if (filterNam == 0) strcpy(currentNamLabel, "Tat ca nam");
                else sprintf(currentNamLabel, "%d", filterNam);

                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.15f, 0.20f, 0.28f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.32f, 0.45f, 1.0f));
                if (ImGui::Button(currentNamLabel, ImVec2(95, 26))) {
                    ImGui::OpenPopup("PopupYearPicker");
                }
                ImGui::PopStyleColor(2);
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("Click de mo hop thoai chon nam tuyen sinh");
                }

                if (ImGui::BeginPopup("PopupYearPicker")) {
                    static int yearBase = 2024;
                    ImGui::TextColored(ImVec4(0.4f, 0.85f, 1.0f, 1.0f), "CHON NAM TUYEN SINH");
                    ImGui::Separator();
                    ImGui::Spacing();

                    if (ImGui::ArrowButton("##yPrev", ImGuiDir_Left)) {
                        yearBase -= 6;
                    }
                    ImGui::SameLine();
                    ImGui::TextColored(ImVec4(1.0f, 0.9f, 0.4f, 1.0f), "  %d - %d  ", yearBase, yearBase + 5);
                    ImGui::SameLine();
                    if (ImGui::ArrowButton("##yNext", ImGuiDir_Right)) {
                        yearBase += 6;
                    }

                    ImGui::Spacing();
                    bool isAllYears = (filterNam == 0);
                    if (isAllYears) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.55f, 0.35f, 1.0f));
                    if (ImGui::Button("Tat Ca Cac Nam", ImVec2(170, 26))) {
                        filterNam = 0;
                        currentPage = 1;
                        ImGui::CloseCurrentPopup();
                    }
                    if (isAllYears) ImGui::PopStyleColor();

                    ImGui::Spacing();

                    for (int y = yearBase; y < yearBase + 6; ++y) {
                        if ((y - yearBase) % 2 != 0) ImGui::SameLine();

                        bool isSelected = (filterNam == y);
                        bool isCurrentSystemYear = (y == ql.getNamTuyenSinhHienHanh());

                        if (isSelected) {
                            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.50f, 0.80f, 1.0f));
                        } else if (isCurrentSystemYear) {
                            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.36f, 0.48f, 1.0f));
                        }

                        char yBtnId[32];
                        sprintf(yBtnId, "%d##yp_%d", y, y);
                        if (ImGui::Button(yBtnId, ImVec2(80, 28))) {
                            filterNam = y;
                            currentPage = 1;
                            ImGui::CloseCurrentPopup();
                        }

                        if (isSelected || isCurrentSystemYear) {
                            ImGui::PopStyleColor();
                        }
                    }

                    ImGui::Spacing();
                    ImGui::Separator();
                    if (ImGui::Button("Dong", ImVec2(170, 24))) {
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::EndPopup();
                }

                // Kết quả tuyển sinh (0: Tất cả, 1: Trúng tuyển, 2: Không đạt)
                ImGui::SameLine();
                ImGui::Text("Ket qua:");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(120);
                const char* statusNames[] = { "Tat ca", "Trung tuyen", "Khong dat" };
                if (ImGui::Combo("##filterStatus", &filterStatus, statusNames, 3)) {
                    if (filterStatus == 2) {
                        filterKhoa = "";
                        filterNganh = "";
                        filterLop = "";
                    }
                    currentPage = 1;
                }

                ImGui::SameLine();
                ImGui::Text("Khoa:");
                ImGui::SameLine();

                bool disableKhoa = (filterStatus == 2);
                if (disableKhoa) {
                    filterKhoa = "";
                    ImGui::BeginDisabled();
                }

                string currentKhoaLabel = disableKhoa ? "(Khong ap dung)" : "Tat ca khoa";
                if (!disableKhoa) {
                    for (size_t k = 0; k < ql.getDanhSachKhoa().size(); ++k) {
                        if (ql.getDanhSachKhoa()[k].maKhoa == filterKhoa) {
                            currentKhoaLabel = ql.getDanhSachKhoa()[k].tenKhoa;
                            break;
                        }
                    }
                }
                ImGui::SetNextItemWidth(140);
                if (ImGui::BeginCombo("##filterKhoa", currentKhoaLabel.c_str())) {
                    if (ImGui::Selectable("Tat ca khoa", filterKhoa.empty())) {
                        filterKhoa = "";
                        filterNganh = "";
                        filterLop = "";
                        currentPage = 1;
                    }
                    for (size_t k = 0; k < ql.getDanhSachKhoa().size(); ++k) {
                        const Khoa& kh = ql.getDanhSachKhoa()[k];
                        string label = kh.maKhoa + " - " + kh.tenKhoa;
                        if (ImGui::Selectable(label.c_str(), filterKhoa == kh.maKhoa)) {
                            filterKhoa = kh.maKhoa;
                            filterNganh = "";
                            filterLop = "";
                            currentPage = 1;
                        }
                    }
                    ImGui::EndCombo();
                }

                if (disableKhoa) {
                    ImGui::EndDisabled();
                }

                bool isCurrentYearHS = (filterNam == ql.getNamTuyenSinhHienHanh());
                float rightBtnWidth = isCurrentYearHS ? 465.0f : 155.0f;
                if (ImGui::GetWindowWidth() > 950.0f) {
                    ImGui::SameLine(ImGui::GetWindowWidth() - rightBtnWidth);
                } else {
                    ImGui::SameLine();
                }
                if (isCurrentYearHS) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.55f, 0.34f, 1.0f));
                    if (ImGui::Button("[+] Them moi##ts", ImVec2(125, 28))) {
                        showAddModal = true;
                        string autoSBD = ql.sinhSoBaoDanhMoi();
                        strcpy(bufSBD, autoSBD.c_str());
                        strcpy(bufCCCD, "");
                        strcpy(bufHoTen, "");
                        getCurrentSystemDate(formNgay, formThang, formNam);
                        formNam -= AdmissionConst::TUOI_TOI_THIEU;
                        formQueQuanMa = "48";
                        formGioiTinhMa = AdmissionConst::GT_NAM;
                        formToan = 8.0f;
                        formLy = 8.0f;
                        formHoa = 8.0f;
                        formNV1 = "7480201B";
                        formNV2 = "7480201";
                        formNV3 = "7520216";
                        formErrorMsg = "";
                    }
                    ImGui::PopStyleColor();
                    if (ImGui::IsItemHovered()) {
                        ImGui::SetTooltip("Them moi ho so thi sinh vao he thong");
                    }
                    ImGui::SameLine();
                }
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.45f, 0.70f, 1.0f));
                if (ImGui::Button("[ Xuat Excel ]##ts", ImVec2(135, 28))) {
                    // 1. Tạo timestamp thời gian thực YYYYMMDD_HHMMSS
                    time_t now = time(nullptr);
                    tm* ltm = localtime(&now);
                    char tsBuf[32];
                    strftime(tsBuf, sizeof(tsBuf), "%Y%m%d_%H%M%S", ltm);
                    string ts = tsBuf;

                    // 2. Sinh tên file Excel động theo Phương án 1 (ngữ cảnh bộ lọc)
                    string fileName;
                    if (!filterLop.empty()) {
                        fileName = "BaoCao_ThiSinh_DUT_" + filterLop + "_" + ts + ".xls";
                    } else if (!filterNganh.empty()) {
                        fileName = "BaoCao_ThiSinh_DUT_" + filterNganh + "_" + ts + ".xls";
                    } else if (!filterKhoa.empty()) {
                        fileName = "BaoCao_ThiSinh_DUT_Khoa" + filterKhoa + "_" + ts + ".xls";
                    } else {
                        int namKhoa = (filterNam > 0) ? (filterNam % 100) : (ql.getNamTuyenSinhHienHanh() % 100);
                        fileName = "BaoCao_DanhSach_ThiSinh_DUT_K" + to_string(namKhoa) + "_" + ts + ".xls";
                    }
                    string fullPath = "data/" + fileName;

                    // 3. Chuẩn bị tên Khoa và Ngành đầy đủ
                    string tenKhoaFilter = "";
                    if (!filterKhoa.empty()) tenKhoaFilter = ql.layTenKhoa(filterKhoa);

                    string tenNganhFilter = "";
                    if (!filterNganh.empty()) tenNganhFilter = ql.layTenNganh(filterNganh);

                    // 4. Lấy đầy đủ tham số bộ lọc hiện hành
                    FilterThiSinhParams curFilterParams;
                    curFilterParams.keyword = filterBuf;
                    curFilterParams.filterStatus = filterStatus;
                    curFilterParams.filterNam = filterNam;
                    curFilterParams.filterKhoa = filterKhoa;
                    curFilterParams.filterNganh = filterNganh;
                    curFilterParams.filterLop = filterLop;
                    curFilterParams.sortCol = sortCol;
                    curFilterParams.sortAsc = sortAsc;

                    // 5. Xuất báo cáo Excel
                    bool ok = ql.xuatBaoCaoExcel(fullPath, curFilterParams, tenKhoaFilter, tenNganhFilter);
                    showToast = true;
                    if (ok) {
                        toastMsg = "Da xuat Excel: " + fileName;
                        // Mở file bằng Excel hoặc phần mềm mặc định của Windows
                        ShellExecuteA(NULL, "open", fullPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
                    } else {
                        toastMsg = "Loi: Khong the xuat bao cao Excel ra " + fullPath;
                    }
                }
                ImGui::PopStyleColor();
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("Xuat toan bo danh sach thoa bo loc hien tai ra file Excel (.xls) voi day du tieu de, thong tin loc va thead");
                }

                // NÚT IMPORT DỮ LIỆU MẪU (100 THÍ SINH - chỉ hiện ở năm tuyển sinh hiện hành)
                if (isCurrentYearHS) {
                    ImGui::SameLine();
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.35f, 0.15f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.60f, 0.45f, 0.18f, 1.0f));
                    if (ImGui::Button("[+] Import du lieu mau##ts", ImVec2(185, 28))) {
                        bool ok = ql.importDuLieuMau100("sql/05_seed_sample_data.sql");
                        showToast = true;
                        if (ok) {
                            currentPage = 1;
                            selectedRow = -1;
                            selectedSBD = "";
                            toastMsg = "Da import thanh cong 100 thi sinh mau xet tuyen CNTT Nhat (K26)!";
                        } else {
                            toastMsg = "Loi: Khong the import du lieu mau tu file sql/05_seed_sample_data.sql!";
                        }
                    }
                    ImGui::PopStyleColor(2);
                    if (ImGui::IsItemHovered()) {
                        ImGui::SetTooltip("Nap 100 ho so thi sinh mau chuan xet tuyen Nganh 7480201A (CNTT - Ngoai ngu Nhat) vao he thong");
                    }
                }

                // HÀNG BỘ LỌC 2: Ngành trúng tuyển, Lớp sinh hoạt, Nút xóa lọc & Thông tin kết quả
                ImGui::Spacing();
                ImGui::Text("Nganh:");
                ImGui::SameLine();

                bool disableNganh = (filterStatus == 2) || filterKhoa.empty();
                if (disableNganh) {
                    filterNganh = "";
                    ImGui::BeginDisabled();
                }

                // Tự động kiểm tra tính hợp lệ của filterNganh khi filterKhoa thay đổi
                if (!filterKhoa.empty() && !filterNganh.empty()) {
                    string mk = ql.layMaKhoaCuaNganh(filterNganh);
                    if (mk != filterKhoa) {
                        filterNganh = "";
                        filterLop = "";
                    }
                }

                string currentNganhLabel;
                if (filterStatus == 2) {
                    currentNganhLabel = "(Khong ap dung)";
                } else if (filterKhoa.empty()) {
                    currentNganhLabel = "(Chon khoa truoc)";
                } else if (filterNganh.empty()) {
                    currentNganhLabel = "Tat ca nganh";
                } else {
                    currentNganhLabel = "";
                    for (size_t n = 0; n < ql.getDanhSachDanhMucNganh().size(); ++n) {
                        if (ql.getDanhSachDanhMucNganh()[n].maNganh == filterNganh) {
                            currentNganhLabel = ql.getDanhSachDanhMucNganh()[n].tenNganh;
                            break;
                        }
                    }
                }
                ImGui::SetNextItemWidth(250);
                if (ImGui::BeginCombo("##filterNganh", currentNganhLabel.c_str())) {
                    if (ImGui::Selectable("Tat ca nganh", filterNganh.empty())) {
                        filterNganh = "";
                        filterLop = "";
                        currentPage = 1;
                    }
                    for (size_t n = 0; n < ql.getDanhSachDanhMucNganh().size(); ++n) {
                        const DanhMucNganh& dmn = ql.getDanhSachDanhMucNganh()[n];
                        if (!filterKhoa.empty() && dmn.maKhoa != filterKhoa) continue;
                        string label = dmn.tenNganh + "##" + dmn.maNganh;
                        if (ImGui::Selectable(label.c_str(), filterNganh == dmn.maNganh)) {
                            filterNganh = dmn.maNganh;
                            filterKhoa = dmn.maKhoa; // Đồng bộ khoa trực thuộc
                            filterLop = "";          // Reset lớp để nạp danh sách lớp của ngành mới
                            currentPage = 1;
                        }
                    }
                    ImGui::EndCombo();
                }

                if (disableNganh) {
                    ImGui::EndDisabled();
                }

                ImGui::SameLine();
                ImGui::Text("Lop:");
                ImGui::SameLine();

                bool disableLop = (filterStatus == 2) || filterKhoa.empty() || filterNganh.empty();
                if (disableLop) {
                    filterLop = "";
                    ImGui::BeginDisabled();
                }

                // Tải danh sách lớp sinh hoạt phân cấp theo Khoa và Ngành
                Vector<string> dsLop;
                if (!disableLop) {
                    dsLop = ql.layDanhSachLopSinhHoat(filterKhoa, filterNganh);
                    // Nếu lớp đang chọn không còn nằm trong dsLop của ngành/khoa mới thì tự động reset
                    if (!filterLop.empty()) {
                        bool lopHopLe = false;
                        for (size_t l = 0; l < dsLop.size(); ++l) {
                            if (dsLop[l] == filterLop) { lopHopLe = true; break; }
                        }
                        if (!lopHopLe) filterLop = "";
                    }
                }

                string currentLopLabel;
                if (filterStatus == 2) {
                    currentLopLabel = "(Khong ap dung)";
                } else if (filterKhoa.empty() || filterNganh.empty()) {
                    currentLopLabel = "(Chon nganh truoc)";
                } else if (filterLop.empty()) {
                    currentLopLabel = "Tat ca lop";
                } else {
                    currentLopLabel = filterLop;
                }
                ImGui::SetNextItemWidth(140);
                if (ImGui::BeginCombo("##filterLop", currentLopLabel.c_str())) {
                    if (ImGui::Selectable("Tat ca lop", filterLop.empty())) {
                        filterLop = "";
                        currentPage = 1;
                    }
                    for (size_t l = 0; l < dsLop.size(); ++l) {
                        if (ImGui::Selectable(dsLop[l].c_str(), filterLop == dsLop[l])) {
                            filterLop = dsLop[l];
                            currentPage = 1;
                        }
                    }
                    ImGui::EndCombo();
                }

                if (disableLop) {
                    ImGui::EndDisabled();
                }

                ImGui::SameLine();
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.35f, 0.38f, 0.44f, 0.85f));
                if (ImGui::Button("Xoa Bo Loc", ImVec2(90, 24))) {
                    filterBuf[0] = '\0';
                    filterStatus = 0;
                    filterNam = ql.getNamTuyenSinhHienHanh();
                    filterKhoa = "";
                    filterNganh = "";
                    filterLop = "";
                    currentPage = 1;
                    selectedRow = -1;
                }
                ImGui::PopStyleColor();

                // Kiểm tra thay đổi bất kỳ bộ lọc nào để tự động reset về trang 1
                if (filterStatus == 2) {
                    filterKhoa = "";
                    filterNganh = "";
                    filterLop = "";
                }
                if (strcmp(filterBuf, lastFilterBuf) != 0 || filterStatus != lastFilterStatus ||
                    filterNam != lastFilterNam || filterKhoa != lastFilterKhoa ||
                    filterNganh != lastFilterNganh || filterLop != lastFilterLop) {
                    strcpy(lastFilterBuf, filterBuf);
                    lastFilterStatus = filterStatus;
                    lastFilterNam = filterNam;
                    lastFilterKhoa = filterKhoa;
                    lastFilterNganh = filterNganh;
                    lastFilterLop = filterLop;
                    currentPage = 1;
                }

                int pageSize = AdmissionConst::PAGE_SIZE_OPTIONS[pageSizeIndex];
                int totalRecords = 0;

                FilterThiSinhParams filterParams;
                filterParams.pageIndex = currentPage;
                filterParams.pageSize = pageSize;
                filterParams.keyword = filterBuf;
                filterParams.filterStatus = filterStatus;
                filterParams.filterNam = filterNam;
                filterParams.filterKhoa = filterKhoa;
                filterParams.filterNganh = filterNganh;
                filterParams.filterLop = filterLop;
                filterParams.sortCol = sortCol;
                filterParams.sortAsc = sortAsc;

                Vector<ThiSinh> pageData = ql.layDanhSachThiSinhPhanTrang(filterParams, totalRecords);

                int totalPages = (totalRecords + pageSize - 1) / pageSize;
                if (totalPages < 1) totalPages = 1;
                if (currentPage > totalPages) currentPage = totalPages;

                ImGui::SameLine(ImGui::GetWindowWidth() - 410);
                ImGui::TextColored(ImVec4(0.7f, 0.9f, 0.7f, 1.0f), "Ket qua loc: %d / %d thi sinh | Diem san: %.2f", 
                    totalRecords, (int)ql.getDanhSach().size(), ql.getDiemSan());

                ImGui::Separator();

                float maxTableHeight = CalcAvailHeight(SidebarUI::PAGINATION_RESERVE_H);

                // Tự động tính toán và đo lường chiều cao bảng để ôm sát số lượng dòng thực tế
                // Tránh tình trạng thanh phân trang bị đẩy dính tịt xuống đáy tạo khoảng trống mênh mông
                float estimatedHeight = 27.0f + (float)(pageData.empty() ? 1 : pageData.size()) * 27.0f;
                if (ImGui::GetContentRegionAvail().x < 1550.0f) {
                    estimatedHeight += ImGui::GetStyle().ScrollbarSize;
                }

                static float measuredTableHeight = 0.0f;
                static int lastPageDataCount = -1;
                static int lastCurrentPage = -1;
                static int lastPageSize = -1;

                if (lastPageDataCount != (int)pageData.size() || lastCurrentPage != currentPage || lastPageSize != pageSize) {
                    measuredTableHeight = estimatedHeight;
                    lastPageDataCount = (int)pageData.size();
                    lastCurrentPage = currentPage;
                    lastPageSize = pageSize;
                }

                bool needScrollY = (measuredTableHeight >= maxTableHeight);
                float appliedTableHeight = needScrollY ? maxTableHeight : measuredTableHeight;

                ImGuiTableFlags tableFlags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | 
                                             ImGuiTableFlags_Resizable | 
                                             ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings;
                if (needScrollY) tableFlags |= ImGuiTableFlags_ScrollY;

                if (ImGui::BeginTable("CandidatesTable_v3", 17, tableFlags, ImVec2(0, appliedTableHeight))) {
                    ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort, 34.0f);
                    ImGui::TableSetupColumn("SBD (PK)", ImGuiTableColumnFlags_WidthFixed, 75.0f);
                    ImGui::TableSetupColumn("So CCCD (FK)", ImGuiTableColumnFlags_WidthFixed, 108.0f);
                    ImGui::TableSetupColumn("Ho va Ten", ImGuiTableColumnFlags_WidthStretch, 1.4f);
                    ImGui::TableSetupColumn("Ngay Sinh", ImGuiTableColumnFlags_WidthFixed, 86.0f);
                    ImGui::TableSetupColumn("Que Quan", ImGuiTableColumnFlags_WidthStretch, 1.0f);
                    ImGui::TableSetupColumn("Gioi Tinh", ImGuiTableColumnFlags_WidthFixed, 55.0f);
                    ImGui::TableSetupColumn("Toan", ImGuiTableColumnFlags_WidthFixed, 42.0f);
                    ImGui::TableSetupColumn("Ly", ImGuiTableColumnFlags_WidthFixed, 42.0f);
                    ImGui::TableSetupColumn("Hoa", ImGuiTableColumnFlags_WidthFixed, 42.0f);
                    ImGui::TableSetupColumn("Tong Diem", ImGuiTableColumnFlags_WidthFixed, 58.0f);
                    ImGui::TableSetupColumn("Ket Qua", ImGuiTableColumnFlags_WidthStretch, 1.1f);
                    ImGui::TableSetupColumn("Khoa", ImGuiTableColumnFlags_WidthStretch, 0.9f);
                    ImGui::TableSetupColumn("Nganh Trung Tuyen", ImGuiTableColumnFlags_WidthStretch, 1.3f);
                    ImGui::TableSetupColumn("Lop Sinh Hoat", ImGuiTableColumnFlags_WidthFixed, 92.0f);
                    ImGui::TableSetupColumn("Ma SV DUT", ImGuiTableColumnFlags_WidthFixed, 88.0f);
                    ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort, 102.0f);

                    // Render Thead dùng chung (1 mũi tên vàng khi active, 2 mũi tên mờ mặc định, không trùng mũi tên trắng của ImGui)
                    if (RenderSortableTableHeadersRow(17, sortCol, sortAsc)) {
                        currentPage = 1;
                    }

                    float rowMinH = 42.0f;

                    for (size_t i = 0; i < pageData.size(); ++i) {
                        const ThiSinh& ts = pageData[i];
                        string tenQue = ql.layTenTinhThanh(ts.getQueQuan());
                        string tenGT  = ql.layTenGioiTinh(ts.getGioiTinh());

                        // Thiết lập chiều cao tối thiểu cho từng hàng để căn giữa dọc chuẩn mực
                        ImGui::TableNextRow(ImGuiTableRowFlags_None, rowMinH);

                        int stt = (currentPage - 1) * pageSize + (int)i + 1;

                        // CỘT 0: STT (CĂN GIỮA)
                        AlignAndRenderCenter(0, to_string(stt), ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        // CỘT 1: SBD (PK) (CĂN GIỮA)
                        AlignAndRenderCenter(1, ts.getSoBaoDanh(), ImVec4(0.4f, 0.8f, 1.0f, 1.0f), rowMinH);

                        // CỘT 2: SỐ CCCD (FK) (CĂN GIỮA)
                        AlignAndRenderCenter(2, ts.getSoCCCD(), ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        // CỘT 3: HỌ VÀ TÊN (TEXT => CANH TRÁI)
                        AlignAndRenderTextLeft(3, ts.getHoTen(), ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        // CỘT 4: NGÀY SINH (CĂN GIỮA)
                        AlignAndRenderCenter(4, ts.getNgaySinh(), ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        // CỘT 5: QUÊ QUÁN (TEXT => CANH TRÁI)
                        AlignAndRenderTextLeft(5, tenQue, ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        // CỘT 6: GIỚI TÍNH (CĂN GIỮA)
                        AlignAndRenderCenter(6, tenGT, ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        // CỘT 7-10: ĐIỂM SỐ (CĂN GIỮA)
                        char bufScore[16];
                        sprintf(bufScore, "%.2f", ts.getDiemToan());
                        AlignAndRenderCenter(7, bufScore, ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        sprintf(bufScore, "%.2f", ts.getDiemLy());
                        AlignAndRenderCenter(8, bufScore, ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        sprintf(bufScore, "%.2f", ts.getDiemHoa());
                        AlignAndRenderCenter(9, bufScore, ImVec4(0.92f, 0.94f, 0.96f, 1.0f), rowMinH);

                        sprintf(bufScore, "%.2f", ts.tinhTongDiem());
                        AlignAndRenderCenter(10, bufScore, ImVec4(1.0f, 0.9f, 0.3f, 1.0f), rowMinH);

                        // CỘT 11: KẾT QUẢ XÉT TUYỂN (TEXT => CANH TRÁI)
                        string ketQuaStr;
                        ImVec4 ketQuaColor;
                        if (ts.daTrungTuyen()) {
                            ketQuaStr = "TRUNG TUYEN (NV" + to_string(ts.getNguyenVongTrungTuyen()) + ")";
                            ketQuaColor = ImVec4(0.2f, 0.95f, 0.4f, 1.0f);
                        } else if (ts.kiemTraDiemLiet(ql.getDiemLiet())) {
                            ketQuaStr = AdmissionConst::KET_QUA_DIEM_LIET;
                            ketQuaColor = ImVec4(0.95f, 0.35f, 0.35f, 1.0f);
                        } else if (ts.tinhTongDiem() < ql.getDiemSan()) {
                            ketQuaStr = AdmissionConst::KET_QUA_KHONG_DAT_SAN;
                            ketQuaColor = ImVec4(1.0f, 0.65f, 0.25f, 1.0f);
                        } else {
                            bool coNVDangXet = false;
                            const Vector<NguyenVong>& nvList = ts.getDsNguyenVong();
                            for (size_t k = 0; k < nvList.size(); ++k) {
                                if (nvList[k].trangThai == AdmissionConst::TT_NV_DANG_XET) {
                                    coNVDangXet = true;
                                    break;
                                }
                            }
                            if (coNVDangXet || nvList.empty()) {
                                ketQuaStr = AdmissionConst::KET_QUA_DANG_XET;
                                ketQuaColor = ImVec4(1.0f, 0.85f, 0.3f, 1.0f);
                            } else {
                                ketQuaStr = AdmissionConst::KET_QUA_KHONG_DAT;
                                ketQuaColor = ImVec4(0.6f, 0.6f, 0.6f, 1.0f);
                            }
                        }
                        AlignAndRenderTextLeft(11, ketQuaStr, ketQuaColor, rowMinH);

                        // CỘT 12: KHOA (TEXT => CANH TRÁI)
                        string khoaStr = "-";
                        ImVec4 khoaColor = ImVec4(0.5f, 0.5f, 0.5f, 1.0f);
                        if (ts.daTrungTuyen() && !ts.getNganhTrungTuyen().empty()) {
                            string mk = ql.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());
                            khoaStr = ql.layTenKhoa(mk);
                            khoaColor = ImVec4(0.9f, 0.85f, 0.4f, 1.0f);
                        }
                        AlignAndRenderTextLeft(12, khoaStr, khoaColor, rowMinH);

                        // CỘT 13: NGÀNH TRÚNG TUYỂN (TEXT => CANH TRÁI)
                        string nganhStr = "-";
                        ImVec4 nganhColor = ImVec4(0.5f, 0.5f, 0.5f, 1.0f);
                        if (!ts.getNganhTrungTuyen().empty()) {
                            nganhStr = ql.layTenNganh(ts.getNganhTrungTuyen());
                            nganhColor = ImVec4(0.4f, 0.85f, 1.0f, 1.0f);
                        }
                        AlignAndRenderTextLeft(13, nganhStr, nganhColor, rowMinH);

                        // CỘT 14: LỚP SINH HOẠT (CĂN GIỮA)
                        string lopStr = ts.getLopSinhHoat().empty() ? "-" : ts.getLopSinhHoat();
                        ImVec4 lopColor = ts.getLopSinhHoat().empty() ? ImVec4(0.5f, 0.5f, 0.5f, 1.0f) : ImVec4(1.0f, 0.85f, 0.3f, 1.0f);
                        AlignAndRenderCenter(14, lopStr, lopColor, rowMinH);

                        // CỘT 15: MÃ SINH VIÊN DUT (CĂN GIỮA)
                        string msvStr = ts.getMaSinhVien().empty() ? "-" : ts.getMaSinhVien();
                        ImVec4 msvColor = ts.getMaSinhVien().empty() ? ImVec4(0.5f, 0.5f, 0.5f, 1.0f) : ImVec4(0.35f, 0.95f, 0.75f, 1.0f);
                        AlignAndRenderCenter(15, msvStr, msvColor, rowMinH);

                        // CỘT 16: THAO TÁC (ẩn Sửa & Xóa khi xem khóa khác năm hiện hành)
                        ImGui::TableSetColumnIndex(16);
                        bool canModifyTS = isCurrentYearHS && (ts.getNamTuyenSinh() == ql.getNamTuyenSinhHienHanh());
                        bool vClk = false, eClk = false, dClk = false;
                        RenderCommonActionCell(ts.getSoBaoDanh(), vClk, eClk, dClk, true, canModifyTS, canModifyTS, "Xem chi tiet ho so thi sinh", "Sua thong tin ho so", "Xoa ho so thi sinh", rowMinH);
                        if (vClk) {
                            selectedSBD = ts.getSoBaoDanh();
                            showDetailModal = true;
                        }
                        if (eClk) {
                            selectedRow = (int)i;
                            selectedSBD = ts.getSoBaoDanh();
                            strcpy(bufSBD, ts.getSoBaoDanh().c_str());
                            strcpy(bufCCCD, ts.getSoCCCD().c_str());
                            strcpy(bufHoTen, ts.getHoTen().c_str());

                            string ns = ts.getNgaySinh();
                            if (ns.length() == 10) {
                                try {
                                    formNgay = stoi(ns.substr(0, 2));
                                    formThang = stoi(ns.substr(3, 2));
                                    formNam = stoi(ns.substr(6, 4));
                                } catch (...) {
                                    getCurrentSystemDate(formNgay, formThang, formNam);
                    formNam -= AdmissionConst::TUOI_TOI_THIEU;
                                }
                            } else {
                                getCurrentSystemDate(formNgay, formThang, formNam);
                    formNam -= AdmissionConst::TUOI_TOI_THIEU;
                            }

                            formQueQuanMa = ts.getQueQuan();
                            formGioiTinhMa = ts.getGioiTinh();
                            formToan = (float)ts.getDiemToan();
                            formLy = (float)ts.getDiemLy();
                            formHoa = (float)ts.getDiemHoa();
                            formErrorMsg = "";

                            formNV1 = ""; formNV2 = ""; formNV3 = "";
                            const Vector<NguyenVong>& dsNV = ts.getDsNguyenVong();
                            for (size_t nvIdx = 0; nvIdx < dsNV.size(); ++nvIdx) {
                                if (dsNV[nvIdx].thuTuNV == 1) formNV1 = dsNV[nvIdx].maNganh;
                                else if (dsNV[nvIdx].thuTuNV == 2) formNV2 = dsNV[nvIdx].maNganh;
                                else if (dsNV[nvIdx].thuTuNV == 3) formNV3 = dsNV[nvIdx].maNganh;
                            }

                            showEditModal = true;
                        }
                        if (dClk) {
                            selectedRow = (int)i;
                            selectedSBD = ts.getSoBaoDanh();
                            showDeleteModal = true;
                        }
                    }

                    if (pageData.empty()) {
                        ImGui::TableNextRow();
                        ImGui::TableSetColumnIndex(3);
                        ImGui::TextColored(ImVec4(0.8f, 0.4f, 0.4f, 1.0f), "Khong tim thay thi sinh nao phu hop!");
                    }

                    // Đo lường chính xác chiều cao thực tế của các hàng bên trong bảng
                    float innerY = ImGui::GetCursorPosY();
                    bool hasScrollX = (ImGui::GetScrollMaxX() > 0.0f);
                    float scrollXHeight = hasScrollX ? ImGui::GetStyle().ScrollbarSize : 0.0f;
                    float realTableHeight = innerY + scrollXHeight + 1.0f;

                    if (!needScrollY && realTableHeight > 40.0f) {
                        measuredTableHeight = realTableHeight;
                    }

                    ImGui::EndTable();
                }

                // ==================== THANH ĐIỀU HƯỚNG PHÂN TRANG ====================
                ImGui::Spacing();
                ImGui::Separator();
                ImGui::Spacing();

                // 1. Phân trang - Số bản ghi / trang
                ImGui::Text("So ban ghi / trang:");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(110);
                const char* pageSizeLabels[] = { "10 / trang", "25 / trang", "50 / trang", "100 / trang" };
                int oldPageSizeIdx = pageSizeIndex;
                if (ImGui::Combo("##comboPageSize", &pageSizeIndex, pageSizeLabels, AdmissionConst::SO_LUONG_PAGE_SIZE_OPTIONS)) {
                    if (pageSizeIndex != oldPageSizeIdx) {
                        currentPage = 1;
                    }
                }

                ImGui::SameLine();
                int recordStart = (totalRecords == 0) ? 0 : ((currentPage - 1) * pageSize + 1);
                int recordEnd = (currentPage * pageSize < totalRecords) ? (currentPage * pageSize) : totalRecords;
                ImGui::TextColored(ImVec4(0.7f, 0.85f, 1.0f, 1.0f), " | Hien thi tu %d den %d tren tong so %d thi sinh",
                    recordStart, recordEnd, totalRecords);

                // 2. Nút điều hướng phân trang
                ImGui::SameLine(ImGui::GetWindowWidth() - 440);

                bool atFirstPage = (currentPage <= 1);
                if (atFirstPage) ImGui::BeginDisabled();
                if (ImGui::Button(" |<< Dau ")) {
                    currentPage = 1;
                    selectedRow = -1;
                }
                if (atFirstPage) ImGui::EndDisabled();

                ImGui::SameLine();

                if (atFirstPage) ImGui::BeginDisabled();
                if (ImGui::Button(" < Truoc ")) {
                    if (currentPage > 1) currentPage--;
                    selectedRow = -1;
                }
                if (atFirstPage) ImGui::EndDisabled();

                ImGui::SameLine();

                // NÚT TRANG HIỆN TẠI (CLICK VÀO BẬT POPUP CHỌN TRANG ĐẾN)
                char pageLabel[64];
                sprintf(pageLabel, " Trang %d / %d ", currentPage, totalPages);
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.28f, 0.42f, 0.85f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.28f, 0.48f, 0.72f, 1.00f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.90f, 0.35f, 1.0f));
                if (ImGui::Button(pageLabel)) {
                    targetJumpPage = currentPage;
                    ImGui::OpenPopup("PopupChuyenTrang");
                }
                ImGui::PopStyleColor(3);
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("Click de chuyen nhanh den trang bat ky");
                }

                // POPUP NHẬP SỐ TRANG ĐỂ CHUYỂN
                if (ImGui::BeginPopup("PopupChuyenTrang")) {
                    ImGui::TextColored(ImVec4(0.4f, 0.85f, 1.0f, 1.0f), "Chuyen Den Trang");
                    ImGui::Separator();
                    ImGui::Spacing();

                    ImGui::Text("Nhap so trang (1 - %d):", totalPages);
                    ImGui::SetNextItemWidth(130);
                    if (ImGui::InputInt("##jumpPageInput", &targetJumpPage, 1, 5)) {
                        if (targetJumpPage < 1) targetJumpPage = 1;
                        if (targetJumpPage > totalPages) targetJumpPage = totalPages;
                    }

                    ImGui::Spacing();
                    if (ImGui::Button("Chuyen ngay", ImVec2(90, 26)) || ImGui::IsKeyPressed(ImGuiKey_Enter)) {
                        if (targetJumpPage >= 1 && targetJumpPage <= totalPages) {
                            currentPage = targetJumpPage;
                            selectedRow = -1;
                        }
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Dong", ImVec2(60, 26))) {
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::EndPopup();
                }

                ImGui::SameLine();

                bool atLastPage = (currentPage >= totalPages);
                if (atLastPage) ImGui::BeginDisabled();
                if (ImGui::Button(" Sau > ")) {
                    if (currentPage < totalPages) currentPage++;
                    selectedRow = -1;
                }
                if (atLastPage) ImGui::EndDisabled();

                ImGui::SameLine();

                if (atLastPage) ImGui::BeginDisabled();
                if (ImGui::Button(" Cuoi >>| ")) {
                    currentPage = totalPages;
                    selectedRow = -1;
                }
                if (atLastPage) ImGui::EndDisabled();
}
