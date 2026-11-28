#include "frontend/components/views/danhmuc/DanhMucNganhView.h"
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

void RenderDanhMucNganhView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& filterNganhKhoa = st.filterNganhKhoa; auto& searchNganh = st.searchNganh; auto& pagNganh = st.pagNganh;
    auto& addNganhMa = st.addNganhMa; auto& addNganhTen = st.addNganhTen; auto& addNganhKhoa = st.addNganhKhoa;
    auto& addNganhTienTo = st.addNganhTienTo; auto& addNganhError = st.addNganhError; auto& showAddNganhModal = st.showAddNganhModal;
    auto& editNganhMa = st.editNganhMa; auto& editNganhTen = st.editNganhTen; auto& editNganhKhoa = st.editNganhKhoa;
    auto& editNganhTienTo = st.editNganhTienTo; auto& editNganhError = st.editNganhError; auto& showEditNganhModal = st.showEditNganhModal;
    auto& viewNganhData = st.viewNganhData; auto& showViewNganhModal = st.showViewNganhModal;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

                        ImGui::Spacing();

                        // 1. TOP TOOLBAR (LEFT: FILTER KHOA + QUICK SEARCH | RIGHT: ACTION TOOLBAR)
                        ImGui::SetNextItemWidth(160);
                        if (ImGui::BeginCombo("##filterNganhKhoa", (filterNganhKhoa == "ALL" ? "[ Tat ca Khoa ]" : filterNganhKhoa.c_str()))) {
                            if (ImGui::Selectable("[ Tat ca Khoa ]", filterNganhKhoa == "ALL")) { filterNganhKhoa = "ALL"; pagNganh.currentPage = 1; }
                            for (size_t k = 0; k < ql.getDanhSachKhoa().size(); ++k) {
                                const Khoa& kh = ql.getDanhSachKhoa()[k];
                                bool isSel = (filterNganhKhoa == kh.maKhoa);
                                string label = kh.maKhoa + " - " + kh.tenKhoa;
                                if (ImGui::Selectable(label.c_str(), isSel)) {
                                    filterNganhKhoa = kh.maKhoa;
                                    pagNganh.currentPage = 1;
                                }
                            }
                            ImGui::EndCombo();
                        }

                        ImGui::SameLine();
                        ImGui::SetNextItemWidth(260);
                        ImGui::InputTextWithHint("##searchNganh", "Tim theo Ma nganh, Ten nganh...", searchNganh, sizeof(searchNganh));

                        ImGui::SameLine();
                        bool addNganh = false, expNganh = false, impNganh = false;
                        ActionToolbarConfig cfgNganh;
                        RenderCommonActionToolbar("nganh", cfgNganh, addNganh, expNganh, impNganh);
                        if (addNganh) {
                            addNganhMa[0] = '\0';
                            addNganhTen[0] = '\0';
                            addNganhKhoa = "CNTT";
                            addNganhTienTo[0] = '\0';
                            addNganhError = "";
                            showAddNganhModal = true;
                        }
                        if (expNganh) {
                            string k2 = to_string(ql.getNamTuyenSinhHienHanh() % 100);
                            Vector<string> hd; hd.push_back("STT"); hd.push_back("Ma Nganh (PK)"); hd.push_back("Ten Nganh Dao Tao DUT"); hd.push_back("Khoa Truc Thuoc"); hd.push_back("Tien To Lop DUT"); hd.push_back("Mau Lop K" + k2);
                            Vector<int> wd; wd.push_back(50); wd.push_back(110); wd.push_back(300); wd.push_back(120); wd.push_back(120); wd.push_back(150);
                            Vector<Vector<string>> rows;
                            string kwExp = Utils::toLower(Utils::trim(searchNganh));
                            int sttExp = 0;
                            for (size_t i = 0; i < ql.getDanhSachDanhMucNganh().size(); ++i) {
                                const DanhMucNganh& dmn = ql.getDanhSachDanhMucNganh()[i];
                                if (filterNganhKhoa != "ALL" && dmn.maKhoa != filterNganhKhoa) continue;
                                if (!kwExp.empty() &&
                                    Utils::toLower(dmn.maNganh).find(kwExp) == string::npos &&
                                    Utils::toLower(dmn.tenNganh).find(kwExp) == string::npos &&
                                    Utils::toLower(dmn.tienToLop).find(kwExp) == string::npos) continue;
                                sttExp++;
                                Vector<string> r;
                                r.push_back(to_string(sttExp));
                                r.push_back(dmn.maNganh);
                                r.push_back(dmn.tenNganh);
                                r.push_back(dmn.maKhoa);
                                r.push_back(dmn.tienToLop);
                                r.push_back(k2 + dmn.tienToLop + "1, " + k2 + dmn.tienToLop + "2");
                                rows.push_back(r);
                            }
                            Vector<string> filterLines;
                            if (filterNganhKhoa != "ALL") filterLines.push_back("Khoa truc thuoc: " + ql.layTenKhoa(filterNganhKhoa));
                            if (!Utils::trim(searchNganh).empty()) filterLines.push_back("Tu khoa tim kiem: " + Utils::trim(searchNganh));
                            string outPath = "data/BaoCao_DanhMuc_Nganh_DUT.xls";
                            bool okExp = ql.xuatBangDuLieuExcel(outPath, "DANH MUC NGANH TUYEN SINH CHUAN BO GD&DT", hd, wd, rows, filterLines, "nganh");
                            showToast = true;
                            if (okExp) {
                                toastMsg = "Da xuat Excel: " + outPath;
                                OpenFileInDefaultApp(outPath);
                            } else {
                                toastMsg = "Loi: Khong the xuat bao cao Excel ra " + outPath;
                            }
                        }
                        if (impNganh) {
                            bool ok = ql.khoiTaoDuLieuMauMySQL();
                            pagNganh.resetToFirstPage();
                            showToast = true;
                            toastMsg = ok ? "Da import & dong bo danh muc Nganh DUT thanh cong!"
                                          : "Loi: Khong the dong bo danh muc Nganh (kiem tra MySQL)!";
                        }

                        ImGui::Spacing();

                        // 2. FILTERING & PAGINATION SLICING
                        Vector<DanhMucNganh> filteredNganh;
                        string sN = Utils::toLower(Utils::trim(searchNganh));
                        for (size_t i = 0; i < ql.getDanhSachDanhMucNganh().size(); ++i) {
                            const DanhMucNganh& dmn = ql.getDanhSachDanhMucNganh()[i];
                            if (filterNganhKhoa != "ALL" && dmn.maKhoa != filterNganhKhoa) continue;
                            if (sN.empty() ||
                                Utils::toLower(dmn.maNganh).find(sN) != string::npos ||
                                Utils::toLower(dmn.tenNganh).find(sN) != string::npos ||
                                Utils::toLower(dmn.tienToLop).find(sN) != string::npos) {
                                filteredNganh.push_back(dmn);
                            }
                        }
                        pagNganh.updateTotal((int)filteredNganh.size());

                        // 3. TABLE (BUG-01 Sort + BUG-02 Resize)
                        if (ImGui::BeginTable("TblManageDanhMucNganh_v2", 7, GetCommonTableFlags(), ImVec2(0, CalcAvailHeight()))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 40);
                            ImGui::TableSetupColumn("Ma Nganh (PK)", ImGuiTableColumnFlags_WidthFixed, 130);
                            ImGui::TableSetupColumn("Ten Nganh Dao Tao DUT", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Khoa Truc Thuoc", ImGuiTableColumnFlags_WidthFixed, 120);
                            ImGui::TableSetupColumn("Tien To Lop DUT", ImGuiTableColumnFlags_WidthFixed, 120);
                            ImGui::TableSetupColumn("Mau Lop K26", ImGuiTableColumnFlags_WidthFixed, 150);
                            ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 102);
                            RenderSortableTableHeadersRow(7, pagNganh);
                            if (pagNganh.sortCol >= 1 && pagNganh.sortCol <= 5 && filteredNganh.size() > 1) {
                                for (size_t a = 0; a + 1 < filteredNganh.size(); ++a) {
                                    for (size_t b = a + 1; b < filteredNganh.size(); ++b) {
                                        string va, vb;
                                        switch (pagNganh.sortCol) {
                                            case 1: va = Utils::toLower(filteredNganh[a].maNganh); vb = Utils::toLower(filteredNganh[b].maNganh); break;
                                            case 2: va = Utils::toLower(filteredNganh[a].tenNganh); vb = Utils::toLower(filteredNganh[b].tenNganh); break;
                                            case 3: va = Utils::toLower(filteredNganh[a].maKhoa); vb = Utils::toLower(filteredNganh[b].maKhoa); break;
                                            default: va = Utils::toLower(filteredNganh[a].tienToLop); vb = Utils::toLower(filteredNganh[b].tienToLop); break;
                                        }
                                        bool swapIt = pagNganh.sortAsc ? (va > vb) : (va < vb);
                                        if (swapIt) { DanhMucNganh tmp = filteredNganh[a]; filteredNganh[a] = filteredNganh[b]; filteredNganh[b] = tmp; }
                                    }
                                }
                            }

                            if (filteredNganh.empty()) {
                                RenderCommonEmptyRow(7, "Khong tim thay nganh nao phu hop!");
                            } else {
                                int offset = pagNganh.getOffset();
                                int pSize = pagNganh.getPageSize();
                                int endIdx = (offset + pSize < (int)filteredNganh.size()) ? (offset + pSize) : (int)filteredNganh.size();

                                for (int i = offset; i < endIdx; ++i) {
                                    const DanhMucNganh& dmn = filteredNganh[i];
                                    ImGui::TableNextRow();

                                    ImGui::TableSetColumnIndex(0);
                                    char rId[32]; sprintf(rId, "##row_dmnr_%d", i); RenderRowHover(rId);
                                    AlignAndRenderCenter(to_string(i + 1));

                                    ImGui::TableSetColumnIndex(1);
                                    AlignAndRenderCenter(dmn.maNganh, ImVec4(0.4f, 0.8f, 1.0f, 1.0f));

                                    ImGui::TableSetColumnIndex(2);
                                    AlignAndRenderTextLeft(dmn.tenNganh);

                                    ImGui::TableSetColumnIndex(3);
                                    AlignAndRenderCenter(dmn.maKhoa, ImVec4(0.85f, 0.85f, 0.85f, 1.0f));

                                    ImGui::TableSetColumnIndex(4);
                                    AlignAndRenderCenter(dmn.tienToLop, ImVec4(1.0f, 0.85f, 0.3f, 1.0f));

                                    ImGui::TableSetColumnIndex(5);
                                    string k2Row = to_string(ql.getNamTuyenSinhHienHanh() % 100);
                                    AlignAndRenderCenter(k2Row + dmn.tienToLop + "1, " + k2Row + dmn.tienToLop + "2", ImVec4(0.2f, 0.95f, 0.4f, 1.0f));

                                    ImGui::TableSetColumnIndex(6);
                                    bool vClk = false, eClk = false, dClk = false;
                                    RenderCommonActionCell(dmn.maNganh, vClk, eClk, dClk, true, true, true, "Xem chi tiet nganh", "Sua thong tin nganh", "Xoa nganh dao tao");
                                    if (vClk) {
                                        viewNganhData = dmn;
                                        showViewNganhModal = true;
                                    }
                                    if (eClk) {
                                        strcpy(editNganhMa, dmn.maNganh.c_str());
                                        strcpy(editNganhTen, dmn.tenNganh.c_str());
                                        editNganhKhoa = dmn.maKhoa;
                                        strcpy(editNganhTienTo, dmn.tienToLop.c_str());
                                        editNganhError = "";
                                        showEditNganhModal = true;
                                    }
                                    if (dClk) {
                                        st.requestDelete(DEL_NGANH, dmn.maNganh, "Nganh dao tao [" + dmn.maNganh + "]", dmn.tenNganh + " (se xoa kem chi tieu lien quan)");
                                    }
                                }
                            }
                            ImGui::EndTable();
                        }

                        // 4. BOTTOM PAGINATION BAR
                        RenderCommonPaginationBar("pagNganh", pagNganh);
}
