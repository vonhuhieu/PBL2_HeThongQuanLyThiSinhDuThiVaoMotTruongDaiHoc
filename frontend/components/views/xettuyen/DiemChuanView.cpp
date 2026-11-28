#include "frontend/components/views/xettuyen/DiemChuanView.h"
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

void RenderDiemChuanView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& filterDiemChuanKhoa = st.filterDiemChuanKhoa; auto& searchDiemChuan = st.searchDiemChuan;
    auto& pagDiemChuan = st.pagDiemChuan;
    auto& addNTKNam = st.addNTKNam; auto& addNTKMa = st.addNTKMa; auto& addNTKChiTieu = st.addNTKChiTieu;
    auto& addNTKSoLop = st.addNTKSoLop; auto& addNTKDiemSan = st.addNTKDiemSan; auto& addNTKError = st.addNTKError;
    auto& showAddNTKModal = st.showAddNTKModal; auto& viewNTKData = st.viewNTKData; auto& showViewNTKModal = st.showViewNTKModal;
    auto& editNTKNam = st.editNTKNam; auto& editNTKMa = st.editNTKMa; auto& editNTKChiTieu = st.editNTKChiTieu;
    auto& editNTKSoLop = st.editNTKSoLop; auto& editNTKDiemSan = st.editNTKDiemSan; auto& editNTKError = st.editNTKError;
    auto& showEditNTKModal = st.showEditNTKModal; auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

                        ImGui::Spacing();

                        // 1. TOP TOOLBAR (LEFT: QUICK SEARCH & FILTER KHOA | RIGHT: ACTION TOOLBAR)
                        ImGui::SetNextItemWidth(180);
                        if (ImGui::BeginCombo("##filterDCNKhoa", filterDiemChuanKhoa == "ALL" ? "Tat ca Khoa" : filterDiemChuanKhoa.c_str())) {
                            if (ImGui::Selectable("Tat ca Khoa", filterDiemChuanKhoa == "ALL")) filterDiemChuanKhoa = "ALL";
                            for (size_t k = 0; k < ql.getDanhSachKhoa().size(); ++k) {
                                const Khoa& kh = ql.getDanhSachKhoa()[k];
                                bool isSel = (filterDiemChuanKhoa == kh.maKhoa);
                                if (ImGui::Selectable(kh.maKhoa.c_str(), isSel)) filterDiemChuanKhoa = kh.maKhoa;
                            }
                            ImGui::EndCombo();
                        }
                        ImGui::SameLine();
                        ImGui::SetNextItemWidth(260);
                        ImGui::InputTextWithHint("##searchDiemChuan", "Tim theo Ma nganh, Ten nganh...", searchDiemChuan, sizeof(searchDiemChuan));

                        int namLoc = st.filterXetTuyenNam;
                        bool isCurrentYear = (namLoc == ql.getNamTuyenSinhHienHanh());

                        ImGui::SameLine();
                        bool addDCN = false, expDCN = false, impDCN = false;
                        ActionToolbarConfig cfgDCN;
                        cfgDCN.showAdd = isCurrentYear;
                        cfgDCN.showImport = false;
                        RenderCommonActionToolbar("dcn", cfgDCN, addDCN, expDCN, impDCN);
                        if (addDCN) {
                            addNTKNam = ql.getNamTuyenSinhHienHanh();
                            addNTKMa = ql.getDanhSachDanhMucNganh().empty() ? "" : ql.getDanhSachDanhMucNganh()[0].maNganh;
                            addNTKChiTieu = 50;
                            addNTKSoLop = 2;
                            addNTKDiemSan = (float)ql.getDiemSanMacDinh();
                            addNTKError = "";
                            showAddNTKModal = true;
                        }
                        if (expDCN) {
                            Vector<string> hd;
                            hd.push_back("STT"); hd.push_back("Ma Nganh"); hd.push_back("Ten Nganh Dao Tao DUT");
                            hd.push_back("Khoa"); hd.push_back("Tien To Lop"); hd.push_back("Chi Tieu");
                            hd.push_back("Diem San"); hd.push_back("Diem Chuan Chot"); hd.push_back("Da Trung"); hd.push_back("So Lop (SH)");
                            Vector<int> wd;
                            wd.push_back(40); wd.push_back(95); wd.push_back(240);
                            wd.push_back(75); wd.push_back(100); wd.push_back(75);
                            wd.push_back(75); wd.push_back(115); wd.push_back(80); wd.push_back(95);
                            Vector<Vector<string>> rows;
                            int sttExp = 0;
                            for (size_t i = 0; i < ql.getDanhSachNganhTheoKhoaHoc().size(); ++i) {
                                const NganhTheoKhoaHoc& ntk = ql.getDanhSachNganhTheoKhoaHoc()[i];
                                if (namLoc > 0 && ntk.namTuyenSinh != namLoc) continue;
                                string maK = ql.layMaKhoaCuaNganh(ntk.maNganh);
                                if (filterDiemChuanKhoa != "ALL" && maK != filterDiemChuanKhoa) continue;
                                string tenN = ql.layTenNganh(ntk.maNganh);
                                if (searchDiemChuan[0] != '\0') {
                                    string kw = Utils::toLower(searchDiemChuan);
                                    if (Utils::toLower(ntk.maNganh).find(kw) == string::npos &&
                                        Utils::toLower(tenN).find(kw) == string::npos) continue;
                                }
                                sttExp++;
                                int countAdmitted = 0;
                                for (size_t k = 0; k < ql.getDanhSach().size(); ++k) {
                                    if (ql.getDanhSach()[k].getNamTuyenSinh() == ntk.namTuyenSinh &&
                                        ql.getDanhSach()[k].getNganhTrungTuyen() == ntk.maNganh &&
                                        ql.getDanhSach()[k].daTrungTuyen()) {
                                        countAdmitted++;
                                    }
                                }
                                int KExp = ntk.soLop > 0 ? ntk.soLop : 1;
                                string strLopExp = to_string(KExp) + " lop";
                                if (countAdmitted > 0 && countAdmitted < KExp) strLopExp = "1 lop (co lai)";
                                Vector<string> r;
                                r.push_back(to_string(sttExp));
                                r.push_back(ntk.maNganh);
                                r.push_back(tenN);
                                r.push_back(maK);
                                r.push_back(ql.layTienToLop(ntk.maNganh));
                                r.push_back(to_string(ntk.chiTieu));
                                char b1[32], b2[32];
                                sprintf(b1, "%.2f", ntk.diemSanToiThieu); r.push_back(b1);
                                if (ntk.diemChuanChot > 0.0) { sprintf(b2, "%.2f", ntk.diemChuanChot); r.push_back(b2); }
                                else r.push_back("Chua chot");
                                r.push_back(to_string(countAdmitted) + "/" + to_string(ntk.chiTieu));
                                r.push_back(strLopExp);
                                rows.push_back(r);
                            }
                            string namSuffix = (namLoc > 0) ? ("K" + to_string(namLoc % 100)) : "TatCaKhoa";
                            string namTitle  = (namLoc > 0) ? ("KHOA " + to_string(namLoc)) : "TAT CA CAC KHOA";
                            Vector<string> filterLines;
                            if (namLoc > 0) filterLines.push_back("Nam tuyen sinh: " + to_string(namLoc) + " (Khoa K" + to_string(namLoc % 100) + ")");
                            if (filterDiemChuanKhoa != "ALL") filterLines.push_back("Khoa dao tao: " + ql.layTenKhoa(filterDiemChuanKhoa));
                            if (!Utils::trim(searchDiemChuan).empty()) filterLines.push_back("Tu khoa tim kiem: " + Utils::trim(searchDiemChuan));
                            string outPath = "data/BaoCao_DiemChuan_ChiTieu_" + namSuffix + ".xls";
                            bool okExp = ql.xuatBangDuLieuExcel(outPath, "BANG CHI TIEU VA DIEM CHUAN CHOT " + namTitle, hd, wd, rows, filterLines, "nganh");
                            showToast = true;
                            if (okExp) {
                                toastMsg = "Da xuat Excel: " + outPath;
                                OpenFileInDefaultApp(outPath);
                            } else {
                                toastMsg = "Loi: Khong the xuat bao cao Excel ra " + outPath;
                            }
                        }
                        if (impDCN) {
                            ql.taiTatCaDuLieuTuDatabase();
                            showToast = true;
                            toastMsg = "Dong bo du lieu Chi tieu & Diem chuan tu MySQL thanh cong!";
                        }

                        ImGui::Spacing();

                        // 2. DATA FILTERING & SERVER-SIDE PAGINATION
                        Vector<size_t> filteredIndices;
                        for (size_t i = 0; i < ql.getDanhSachNganhTheoKhoaHoc().size(); ++i) {
                            const NganhTheoKhoaHoc& ntk = ql.getDanhSachNganhTheoKhoaHoc()[i];
                            if (namLoc > 0 && ntk.namTuyenSinh != namLoc) continue;
                            string maK = ql.layMaKhoaCuaNganh(ntk.maNganh);
                            if (filterDiemChuanKhoa != "ALL" && maK != filterDiemChuanKhoa) continue;
                            string tenN = ql.layTenNganh(ntk.maNganh);
                            if (searchDiemChuan[0] != '\0') {
                                string kw = Utils::toLower(searchDiemChuan);
                                if (Utils::toLower(ntk.maNganh).find(kw) == string::npos &&
                                    Utils::toLower(tenN).find(kw) == string::npos) continue;
                            }
                            filteredIndices.push_back(i);
                        }
                        pagDiemChuan.update((int)filteredIndices.size());
                        int offsetDCN = pagDiemChuan.getOffset();
                        int endDCN = (offsetDCN + pagDiemChuan.getPageSize() < (int)filteredIndices.size()) ? 
                                     (offsetDCN + pagDiemChuan.getPageSize()) : (int)filteredIndices.size();

                        // 3. TABLE (BUG-01 Sort + BUG-02 Resize)
                        if (ImGui::BeginTable("TblDiemChuanNganh_v2", 11, GetCommonTableFlags(), ImVec2(0, CalcAvailHeight()))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 35);
                            ImGui::TableSetupColumn("Ma Nganh", ImGuiTableColumnFlags_WidthFixed, 125);
                            ImGui::TableSetupColumn("Ten Nganh Dao Tao DUT", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Khoa", ImGuiTableColumnFlags_WidthFixed, 75);
                            ImGui::TableSetupColumn("Tien To Lop", ImGuiTableColumnFlags_WidthFixed, 100);
                            ImGui::TableSetupColumn("Chi Tieu", ImGuiTableColumnFlags_WidthFixed, 75);
                            ImGui::TableSetupColumn("Diem San", ImGuiTableColumnFlags_WidthFixed, 75);
                            ImGui::TableSetupColumn("Diem Chuan Chot", ImGuiTableColumnFlags_WidthFixed, 115);
                            ImGui::TableSetupColumn("Da Trung", ImGuiTableColumnFlags_WidthFixed, 80);
                            ImGui::TableSetupColumn("So Lop (SH)", ImGuiTableColumnFlags_WidthFixed, 95);
                            ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 102);
                            RenderSortableTableHeadersRow(11, pagDiemChuan);
                            if (pagDiemChuan.sortCol >= 1 && pagDiemChuan.sortCol <= 9 && filteredIndices.size() > 1) {
                                const auto& dsNTK = ql.getDanhSachNganhTheoKhoaHoc();
                                for (size_t a = 0; a + 1 < filteredIndices.size(); ++a) {
                                    for (size_t b = a + 1; b < filteredIndices.size(); ++b) {
                                        const NganhTheoKhoaHoc& na = dsNTK[filteredIndices[a]];
                                        const NganhTheoKhoaHoc& nb = dsNTK[filteredIndices[b]];
                                        bool swapIt = false;
                                        switch (pagDiemChuan.sortCol) {
                                            case 1: swapIt = pagDiemChuan.sortAsc ? (Utils::toLower(na.maNganh) > Utils::toLower(nb.maNganh)) : (Utils::toLower(na.maNganh) < Utils::toLower(nb.maNganh)); break;
                                            case 2: swapIt = pagDiemChuan.sortAsc ? (Utils::toLower(ql.layTenNganh(na.maNganh)) > Utils::toLower(ql.layTenNganh(nb.maNganh))) : (Utils::toLower(ql.layTenNganh(na.maNganh)) < Utils::toLower(ql.layTenNganh(nb.maNganh))); break;
                                            case 3: swapIt = pagDiemChuan.sortAsc ? (Utils::toLower(ql.layMaKhoaCuaNganh(na.maNganh)) > Utils::toLower(ql.layMaKhoaCuaNganh(nb.maNganh))) : (Utils::toLower(ql.layMaKhoaCuaNganh(na.maNganh)) < Utils::toLower(ql.layMaKhoaCuaNganh(nb.maNganh))); break;
                                            case 4: swapIt = pagDiemChuan.sortAsc ? (Utils::toLower(ql.layTienToLop(na.maNganh)) > Utils::toLower(ql.layTienToLop(nb.maNganh))) : (Utils::toLower(ql.layTienToLop(na.maNganh)) < Utils::toLower(ql.layTienToLop(nb.maNganh))); break;
                                            case 5: swapIt = pagDiemChuan.sortAsc ? (na.chiTieu > nb.chiTieu) : (na.chiTieu < nb.chiTieu); break;
                                            case 6: swapIt = pagDiemChuan.sortAsc ? (na.diemSanToiThieu > nb.diemSanToiThieu) : (na.diemSanToiThieu < nb.diemSanToiThieu); break;
                                            case 7: swapIt = pagDiemChuan.sortAsc ? (na.diemChuanChot > nb.diemChuanChot) : (na.diemChuanChot < nb.diemChuanChot); break;
                                            case 8: {
                                                int ca = 0, cb = 0;
                                                for (size_t k = 0; k < ql.getDanhSach().size(); ++k) {
                                                    const ThiSinh& ts = ql.getDanhSach()[k];
                                                    if (!ts.daTrungTuyen()) continue;
                                                    if (ts.getNamTuyenSinh() == na.namTuyenSinh && ts.getNganhTrungTuyen() == na.maNganh) ca++;
                                                    if (ts.getNamTuyenSinh() == nb.namTuyenSinh && ts.getNganhTrungTuyen() == nb.maNganh) cb++;
                                                }
                                                swapIt = pagDiemChuan.sortAsc ? (ca > cb) : (ca < cb);
                                                break;
                                            }
                                            case 9: swapIt = pagDiemChuan.sortAsc ? (na.soLop > nb.soLop) : (na.soLop < nb.soLop); break;
                                            default: swapIt = pagDiemChuan.sortAsc ? (na.chiTieu > nb.chiTieu) : (na.chiTieu < nb.chiTieu); break;
                                        }
                                        if (swapIt) { size_t tmp = filteredIndices[a]; filteredIndices[a] = filteredIndices[b]; filteredIndices[b] = tmp; }
                                    }
                                }
                            }

                            if (filteredIndices.empty()) {
                                RenderCommonEmptyRow(11);
                            } else {
                                for (int idx = offsetDCN; idx < endDCN; ++idx) {
                                    size_t realIdx = filteredIndices[idx];
                                    const NganhTheoKhoaHoc& ntk = ql.getDanhSachNganhTheoKhoaHoc()[realIdx];
                                    string tenNganh = ql.layTenNganh(ntk.maNganh);
                                    string maKhoa = ql.layMaKhoaCuaNganh(ntk.maNganh);
                                    string tienTo = ql.layTienToLop(ntk.maNganh);

                                    int countAdmitted = 0;
                                    for (size_t k = 0; k < ql.getDanhSach().size(); ++k) {
                                        if (ql.getDanhSach()[k].getNamTuyenSinh() == ntk.namTuyenSinh &&
                                            ql.getDanhSach()[k].getNganhTrungTuyen() == ntk.maNganh &&
                                            ql.getDanhSach()[k].daTrungTuyen()) {
                                            countAdmitted++;
                                        }
                                    }

                                    ImGui::TableNextRow();
                                    char rId[32]; sprintf(rId, "##row_dcn_%d", idx + 1); RenderRowHover(rId);

                                    // Col 0: STT (center)
                                    AlignAndRenderCenter(0, to_string(idx + 1));
                                    // Col 1: Ma Nganh (center)
                                    AlignAndRenderCenter(1, ntk.maNganh, ImVec4(0.4f, 0.8f, 1.0f, 1.0f));
                                    // Col 2: Ten Nganh (LEFT ALIGN)
                                    AlignAndRenderTextLeft(2, tenNganh);
                                    // Col 3: Khoa (center)
                                    AlignAndRenderCenter(3, maKhoa, ImVec4(0.85f, 0.85f, 0.85f, 1.0f));
                                    // Col 4: Tien To Lop (center)
                                    AlignAndRenderCenter(4, tienTo, ImVec4(1.0f, 0.85f, 0.3f, 1.0f));
                                    // Col 5: Chi Tieu (center)
                                    AlignAndRenderCenter(5, to_string(ntk.chiTieu));
                                    // Col 6: Diem San (center)
                                    char bufSan[32]; sprintf(bufSan, "%.2f", ntk.diemSanToiThieu);
                                    AlignAndRenderCenter(6, bufSan);
                                    // Col 7: Diem Chuan Chot (center)
                                    if (ntk.diemChuanChot > 0.0) {
                                        char bufDiem[32]; sprintf(bufDiem, "%.2f diem", ntk.diemChuanChot);
                                        AlignAndRenderCenter(7, bufDiem, ImVec4(0.2f, 0.95f, 0.4f, 1.0f));
                                    } else {
                                        AlignAndRenderCenter(7, "Chua chot", ImVec4(0.6f, 0.6f, 0.6f, 1.0f));
                                    }
                                    // Col 8: Da Trung (center)
                                    string strAdmit = to_string(countAdmitted) + " / " + to_string(ntk.chiTieu);
                                    AlignAndRenderCenter(8, strAdmit, countAdmitted > 0 ? ImVec4(0.2f, 0.95f, 0.4f, 1.0f) : ImVec4(0.7f, 0.7f, 0.7f, 1.0f));
                                    // Col 9: So Lop / Lop SH (center)
                                    int K = ntk.soLop > 0 ? ntk.soLop : 1;
                                    string lopDisplay = to_string(K) + " lop";
                                    ImVec4 lopColor = ImVec4(0.88f, 0.90f, 0.94f, 1.0f);
                                    if (countAdmitted > 0) {
                                        if (countAdmitted < K) {
                                            lopDisplay = "1 lop (!)";
                                            lopColor = ImVec4(1.0f, 0.65f, 0.25f, 1.0f);
                                        } else {
                                            lopColor = ImVec4(0.2f, 0.95f, 0.4f, 1.0f);
                                        }
                                    }
                                    AlignAndRenderCenter(9, lopDisplay, lopColor);
                                    if (ImGui::IsItemHovered()) {
                                        if (countAdmitted == 0) {
                                            ImGui::SetTooltip("Quy hoach: %d lop (~%d sv/lop).\nChua chay xet tuyen hoac chua co sinh vien.", K, ntk.chiTieu / K);
                                        } else if (countAdmitted < K) {
                                            ImGui::SetTooltip("[!] Canh bao: So trung tuyen (%d sv) < So lop quy hoach (%d lop).\nHe thong da tu dong co ve 1 lop duy nhat!\nCan bo co the bam nut [Sua] de cap nhat chinh thuc so lop.", countAdmitted, K);
                                        } else {
                                            int baseSize = countAdmitted / K;
                                            int rem = countAdmitted % K;
                                            string detail = "Phan bo " + to_string(countAdmitted) + " sinh vien vao " + to_string(K) + " lop sinh hoat:\n";
                                            for (int l = 1; l <= K; ++l) {
                                                int sz = (l <= rem) ? (baseSize + 1) : baseSize;
                                                detail += " - Lop " + to_string(l) + " (" + to_string(ql.getNamTuyenSinhHienHanh() % 100) + tienTo + to_string(l) + "): " + to_string(sz) + " sinh vien\n";
                                            }
                                            ImGui::SetTooltip("%s", detail.c_str());
                                        }
                                    }

                                    // Col 10: Thao Tac (102px fixed, center)
                                    ImGui::TableSetColumnIndex(10);
                                    bool onView = false, onEdit = false, onDelete = false;
                                    RenderCommonActionCell(rId, onView, onEdit, onDelete, true, isCurrentYear, isCurrentYear);
                                    if (onView) {
                                        viewNTKData = ntk;
                                        showViewNTKModal = true;
                                    }
                                    if (onEdit) {
                                        editNTKNam = ntk.namTuyenSinh;
                                        editNTKMa = ntk.maNganh;
                                        editNTKChiTieu = ntk.chiTieu;
                                        editNTKSoLop = ntk.soLop;
                                        editNTKDiemSan = (float)ntk.diemSanToiThieu;
                                        editNTKError = "";
                                        showEditNTKModal = true;
                                    }
                                    if (onDelete) {
                                        st.requestDelete(DEL_NTK, ntk.maNganh, "Chi tieu nganh [" + ntk.maNganh + "]", tenNganh + " - Khoa " + to_string(ntk.namTuyenSinh), ntk.namTuyenSinh);
                                    }
                                }
                            }
                            ImGui::EndTable();
                        }

                        // 4. BOTTOM DUAL-WING PAGINATION BAR
                        RenderCommonPaginationBar("pagDCN", pagDiemChuan);
}
