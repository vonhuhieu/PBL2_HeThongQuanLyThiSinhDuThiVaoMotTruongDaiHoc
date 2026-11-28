#include "frontend/components/views/xettuyen/TanSinhVienView.h"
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

void RenderTanSinhVienView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& filterTanSVKhoa = st.filterTanSVKhoa; auto& searchTanSV = st.searchTanSV;
    auto& pagTanSV = st.pagTanSV; auto& selectedSBD = st.selectedSBD;
    auto& showDetailModal = st.showDetailModal; auto& showAddModal = st.showAddModal;
    auto& showDeleteModal = st.showDeleteModal; auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

                        ImGui::Spacing();

                        // 1. TOP TOOLBAR (LEFT: QUICK SEARCH & FILTERS | RIGHT: ACTION TOOLBAR)
                        ImGui::SetNextItemWidth(160);
                        if (ImGui::BeginCombo("##filterTanSVKhoa", filterTanSVKhoa == "ALL" ? "Tat ca Khoa" : filterTanSVKhoa.c_str())) {
                            if (ImGui::Selectable("Tat ca Khoa", filterTanSVKhoa == "ALL")) filterTanSVKhoa = "ALL";
                            for (size_t k = 0; k < ql.getDanhSachKhoa().size(); ++k) {
                                const Khoa& kh = ql.getDanhSachKhoa()[k];
                                bool isSel = (filterTanSVKhoa == kh.maKhoa);
                                if (ImGui::Selectable(kh.maKhoa.c_str(), isSel)) filterTanSVKhoa = kh.maKhoa;
                            }
                            ImGui::EndCombo();
                        }
                        ImGui::SameLine();
                        ImGui::SetNextItemWidth(260);
                        ImGui::InputTextWithHint("##searchTanSV", "Tim theo Ho ten, SBD, Ma SV, Lop...", searchTanSV, sizeof(searchTanSV));

                        int namLoc = st.filterXetTuyenNam;
                        bool isCurrentYear = (namLoc == ql.getNamTuyenSinhHienHanh());

                        ImGui::SameLine();
                        bool addTSV = false, expTSV = false, impTSV = false;
                        ActionToolbarConfig cfgTSV;
                        cfgTSV.showAdd = isCurrentYear;
                        cfgTSV.showImport = false;
                        RenderCommonActionToolbar("tansv", cfgTSV, addTSV, expTSV, impTSV);
                        if (addTSV) {
                            st.prepareAddThiSinh(ql);
                        }
                        if (expTSV) {
                            int namExp = (namLoc > 0) ? namLoc : ql.getNamTuyenSinhHienHanh();
                            string namSuffix = (namLoc > 0) ? ("K" + to_string(namLoc % 100)) : "TatCaKhoa";
                            string namTitle  = (namLoc > 0) ? ("KHOA " + to_string(namLoc)) : "TAT CA CAC KHOA";
                            ql.xuatBaoCaoTrungTuyenDUT("data/BaoCao_TanSinhVien_DUT_" + namSuffix + ".txt", namExp);
                            Vector<string> hd;
                            hd.push_back("STT"); hd.push_back("Ma Sinh Vien DUT"); hd.push_back("Ho va Ten");
                            hd.push_back("Lop Sinh Hoat"); hd.push_back("Nganh Trung Tuyen"); hd.push_back("Khoa");
                            hd.push_back("NV"); hd.push_back("Tong Diem");
                            Vector<int> wd;
                            wd.push_back(40); wd.push_back(120); wd.push_back(200);
                            wd.push_back(130); wd.push_back(240); wd.push_back(75);
                            wd.push_back(50); wd.push_back(80);
                            Vector<Vector<string>> rows;
                            int sttExp = 0;
                            for (size_t i = 0; i < ql.getDanhSach().size(); ++i) {
                                const ThiSinh& ts = ql.getDanhSach()[i];
                                if ((namLoc > 0 && ts.getNamTuyenSinh() != namLoc) || !ts.daTrungTuyen()) continue;
                                string maK = ql.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());
                                if (filterTanSVKhoa != "ALL" && maK != filterTanSVKhoa) continue;
                                if (searchTanSV[0] != '\0') {
                                    string kw = Utils::toLower(searchTanSV);
                                    if (Utils::toLower(ts.getHoTen()).find(kw) == string::npos &&
                                        Utils::toLower(ts.getSoBaoDanh()).find(kw) == string::npos &&
                                        Utils::toLower(ts.getMaSinhVien()).find(kw) == string::npos &&
                                        Utils::toLower(ts.getLopSinhHoat()).find(kw) == string::npos) continue;
                                }
                                sttExp++;
                                Vector<string> r;
                                r.push_back(to_string(sttExp));
                                r.push_back(ts.getMaSinhVien());
                                r.push_back(ts.getHoTen());
                                r.push_back(ts.getLopSinhHoat());
                                r.push_back(ql.layTenNganh(ts.getNganhTrungTuyen()));
                                r.push_back(maK);
                                r.push_back("NV" + to_string(ts.getNguyenVongTrungTuyen()));
                                char bDiem[32]; sprintf(bDiem, "%.2f", ts.tinhTongDiem());
                                r.push_back(bDiem);
                                rows.push_back(r);
                            }
                            Vector<string> filterLines;
                            if (namLoc > 0) filterLines.push_back("Nam tuyen sinh: " + to_string(namLoc) + " (Khoa K" + to_string(namLoc % 100) + ")");
                            if (filterTanSVKhoa != "ALL") filterLines.push_back("Khoa dao tao: " + ql.layTenKhoa(filterTanSVKhoa));
                            if (!Utils::trim(searchTanSV).empty()) filterLines.push_back("Tu khoa tim kiem: " + Utils::trim(searchTanSV));
                            string outPath = "data/BaoCao_TanSinhVien_DUT_" + namSuffix + ".xls";
                            bool okExp = ql.xuatBangDuLieuExcel(outPath, "DANH SACH TAN SINH VIEN DUT " + namTitle, hd, wd, rows, filterLines, "tan sinh vien");
                            showToast = true;
                            if (okExp) {
                                toastMsg = "Da xuat Excel: " + outPath;
                                OpenFileInDefaultApp(outPath);
                            } else {
                                toastMsg = "Loi: Khong the xuat bao cao Excel ra " + outPath;
                            }
                        }
                        if (impTSV) {
                            ql.taiTatCaDuLieuTuDatabase();
                            showToast = true;
                            toastMsg = "Dong bo du lieu Tan sinh vien tu MySQL thanh cong!";
                        }

                        ImGui::Spacing();

                        // 2. DATA FILTERING & SERVER-SIDE PAGINATION
                        Vector<size_t> filteredTSV;
                        for (size_t i = 0; i < ql.getDanhSach().size(); ++i) {
                            const ThiSinh& ts = ql.getDanhSach()[i];
                            if ((namLoc > 0 && ts.getNamTuyenSinh() != namLoc) || !ts.daTrungTuyen()) continue;
                            string maK = ql.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());
                            if (filterTanSVKhoa != "ALL" && maK != filterTanSVKhoa) continue;
                            if (searchTanSV[0] != '\0') {
                                string kw = Utils::toLower(searchTanSV);
                                if (Utils::toLower(ts.getHoTen()).find(kw) == string::npos &&
                                    Utils::toLower(ts.getSoBaoDanh()).find(kw) == string::npos &&
                                    Utils::toLower(ts.getMaSinhVien()).find(kw) == string::npos &&
                                    Utils::toLower(ts.getLopSinhHoat()).find(kw) == string::npos) continue;
                            }
                            filteredTSV.push_back(i);
                        }
                        pagTanSV.update((int)filteredTSV.size());
                        int offsetTSV = pagTanSV.getOffset();
                        int endTSV = (offsetTSV + pagTanSV.getPageSize() < (int)filteredTSV.size()) ? 
                                     (offsetTSV + pagTanSV.getPageSize()) : (int)filteredTSV.size();

                        // 3. TABLE (BUG-01 Sort + BUG-02 Resize)
                        if (ImGui::BeginTable("TblTanSinhVienDUT_v2", 9, GetCommonTableFlags(), ImVec2(0, CalcAvailHeight()))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 35);
                            ImGui::TableSetupColumn("Ma Sinh Vien DUT", ImGuiTableColumnFlags_WidthFixed, 130);
                            ImGui::TableSetupColumn("Ho va Ten", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Lop Sinh Hoat", ImGuiTableColumnFlags_WidthFixed, 140);
                            ImGui::TableSetupColumn("Nganh Trung Tuyen", ImGuiTableColumnFlags_WidthFixed, 220);
                            ImGui::TableSetupColumn("Khoa", ImGuiTableColumnFlags_WidthFixed, 75);
                            ImGui::TableSetupColumn("NV", ImGuiTableColumnFlags_WidthFixed, 50);
                            ImGui::TableSetupColumn("Tong Diem", ImGuiTableColumnFlags_WidthFixed, 80);
                            ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 102);
                            RenderSortableTableHeadersRow(9, pagTanSV);
                            if (pagTanSV.sortCol >= 1 && pagTanSV.sortCol <= 7 && filteredTSV.size() > 1) {
                                const auto& dsTS = ql.getDanhSach();
                                for (size_t a = 0; a + 1 < filteredTSV.size(); ++a) {
                                    for (size_t b = a + 1; b < filteredTSV.size(); ++b) {
                                        const ThiSinh& ta = dsTS[filteredTSV[a]];
                                        const ThiSinh& tb = dsTS[filteredTSV[b]];
                                        bool swapIt = false;
                                        switch (pagTanSV.sortCol) {
                                            case 1: swapIt = pagTanSV.sortAsc ? (ta.getMaSinhVien() > tb.getMaSinhVien()) : (ta.getMaSinhVien() < tb.getMaSinhVien()); break;
                                            case 2: swapIt = pagTanSV.sortAsc ? (Utils::toLower(ta.getHoTen()) > Utils::toLower(tb.getHoTen())) : (Utils::toLower(ta.getHoTen()) < Utils::toLower(tb.getHoTen())); break;
                                            case 3: swapIt = pagTanSV.sortAsc ? (ta.getLopSinhHoat() > tb.getLopSinhHoat()) : (ta.getLopSinhHoat() < tb.getLopSinhHoat()); break;
                                            case 4: swapIt = pagTanSV.sortAsc ? (Utils::toLower(ql.layTenNganh(ta.getNganhTrungTuyen())) > Utils::toLower(ql.layTenNganh(tb.getNganhTrungTuyen()))) : (Utils::toLower(ql.layTenNganh(ta.getNganhTrungTuyen())) < Utils::toLower(ql.layTenNganh(tb.getNganhTrungTuyen()))); break;
                                            case 5: swapIt = pagTanSV.sortAsc ? (ql.layMaKhoaCuaNganh(ta.getNganhTrungTuyen()) > ql.layMaKhoaCuaNganh(tb.getNganhTrungTuyen())) : (ql.layMaKhoaCuaNganh(ta.getNganhTrungTuyen()) < ql.layMaKhoaCuaNganh(tb.getNganhTrungTuyen())); break;
                                            case 6: swapIt = pagTanSV.sortAsc ? (ta.getNguyenVongTrungTuyen() > tb.getNguyenVongTrungTuyen()) : (ta.getNguyenVongTrungTuyen() < tb.getNguyenVongTrungTuyen()); break;
                                            case 7: swapIt = pagTanSV.sortAsc ? (ta.tinhTongDiem() > tb.tinhTongDiem()) : (ta.tinhTongDiem() < tb.tinhTongDiem()); break;
                                        }
                                        if (swapIt) { size_t tmp = filteredTSV[a]; filteredTSV[a] = filteredTSV[b]; filteredTSV[b] = tmp; }
                                    }
                                }
                            }

                            if (filteredTSV.empty()) {
                                RenderCommonEmptyRow(9);
                            } else {
                                for (int idx = offsetTSV; idx < endTSV; ++idx) {
                                    size_t realIdx = filteredTSV[idx];
                                    const ThiSinh& ts = ql.getDanhSach()[realIdx];
                                    string tenNganh = ql.layTenNganh(ts.getNganhTrungTuyen());
                                    string maKhoa = ql.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());

                                    ImGui::TableNextRow();
                                    char rId[32]; sprintf(rId, "##row_tsv_%d", idx + 1); RenderRowHover(rId);

                                    // Col 0: STT (center)
                                    AlignAndRenderCenter(0, to_string(idx + 1));
                                    // Col 1: Ma Sinh Vien (center)
                                    AlignAndRenderCenter(1, ts.getMaSinhVien(), ImVec4(1.0f, 0.85f, 0.2f, 1.0f));
                                    // Col 2: Ho va Ten (LEFT ALIGN)
                                    AlignAndRenderTextLeft(2, ts.getHoTen());
                                    // Col 3: Lop Sinh Hoat (center)
                                    AlignAndRenderCenter(3, ts.getLopSinhHoat(), ImVec4(0.35f, 0.85f, 1.0f, 1.0f));
                                    // Col 4: Nganh Trung Tuyen (LEFT ALIGN)
                                    AlignAndRenderTextLeft(4, tenNganh);
                                    // Col 5: Khoa (center)
                                    AlignAndRenderCenter(5, maKhoa);
                                    // Col 6: NV (center)
                                    AlignAndRenderCenter(6, "NV" + to_string(ts.getNguyenVongTrungTuyen()), ImVec4(0.2f, 0.95f, 0.4f, 1.0f));
                                    // Col 7: Tong Diem (center)
                                    char bDiem[32]; sprintf(bDiem, "%.2f", ts.tinhTongDiem());
                                    AlignAndRenderCenter(7, bDiem, ImVec4(1.0f, 0.9f, 0.3f, 1.0f));

                                    // Col 8: Thao Tac (102px fixed, center)
                                    ImGui::TableSetColumnIndex(8);
                                    bool onView = false, onEdit = false, onDelete = false;
                                    RenderCommonActionCell(rId, onView, onEdit, onDelete, true, isCurrentYear, isCurrentYear);
                                    if (onView) {
                                        selectedSBD = ts.getSoBaoDanh();
                                        showDetailModal = true;
                                    }
                                    if (onEdit) {
                                        st.populateEditThiSinh(ts);
                                    }
                                    if (onDelete) {
                                        selectedSBD = ts.getSoBaoDanh();
                                        showDeleteModal = true;
                                    }
                                }
                            }
                            ImGui::EndTable();
                        }

                        // 4. BOTTOM DUAL-WING PAGINATION BAR
                        RenderCommonPaginationBar("pagTanSV", pagTanSV);
}
