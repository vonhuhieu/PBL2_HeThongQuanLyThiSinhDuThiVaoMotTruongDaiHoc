#include "frontend/components/views/danhmuc/KhoaView.h"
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

void RenderKhoaView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& searchKhoa = st.searchKhoa; auto& pagKhoa = st.pagKhoa;
    auto& addKhoaMa = st.addKhoaMa; auto& addKhoaTen = st.addKhoaTen; auto& addKhoaMaDUT = st.addKhoaMaDUT;
    auto& addKhoaError = st.addKhoaError; auto& showAddKhoaModal = st.showAddKhoaModal;
    auto& editKhoaMa = st.editKhoaMa; auto& editKhoaTen = st.editKhoaTen; auto& editKhoaMaDUT = st.editKhoaMaDUT;
    auto& editKhoaError = st.editKhoaError; auto& showEditKhoaModal = st.showEditKhoaModal;
    auto& viewKhoaData = st.viewKhoaData; auto& showViewKhoaModal = st.showViewKhoaModal;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

                        ImGui::Spacing();

                        // 1. TOP TOOLBAR (LEFT: QUICK SEARCH | RIGHT: ACTION TOOLBAR)
                        ImGui::SetNextItemWidth(320);
                        ImGui::InputTextWithHint("##searchKhoa", "Tim theo Ma khoa, Ten khoa...", searchKhoa, sizeof(searchKhoa));

                        ImGui::SameLine();
                        bool addKhoa = false, expKhoa = false, impKhoa = false;
                        ActionToolbarConfig cfgKhoa;
                        RenderCommonActionToolbar("khoa", cfgKhoa, addKhoa, expKhoa, impKhoa);
                        if (addKhoa) {
                            addKhoaMa[0] = '\0';
                            addKhoaTen[0] = '\0';
                            addKhoaMaDUT[0] = '\0';
                            addKhoaError = "";
                            showAddKhoaModal = true;
                        }
                        if (expKhoa) {
                            string k2 = to_string(ql.getNamTuyenSinhHienHanh() % 100);
                            Vector<string> hd; hd.push_back("STT"); hd.push_back("Ma Khoa (PK)"); hd.push_back("Ten Khoa Dao Tao DUT"); hd.push_back("Ma Dinh Danh DUT"); hd.push_back("Quy Uoc Ma SV");
                            Vector<int> wd; wd.push_back(50); wd.push_back(120); wd.push_back(280); wd.push_back(140); wd.push_back(180);
                            Vector<Vector<string>> rows;
                            string kwExp = Utils::toLower(Utils::trim(searchKhoa));
                            int sttExp = 0;
                            for (size_t i = 0; i < ql.getDanhSachKhoa().size(); ++i) {
                                const Khoa& k = ql.getDanhSachKhoa()[i];
                                if (!kwExp.empty() &&
                                    Utils::toLower(k.maKhoa).find(kwExp) == string::npos &&
                                    Utils::toLower(k.tenKhoa).find(kwExp) == string::npos &&
                                    Utils::toLower(k.maKhoaTheoChuanDUT).find(kwExp) == string::npos) continue;
                                sttExp++;
                                Vector<string> r;
                                r.push_back(to_string(sttExp));
                                r.push_back(k.maKhoa);
                                r.push_back(k.tenKhoa);
                                r.push_back(k.maKhoaTheoChuanDUT);
                                r.push_back(k.maKhoaTheoChuanDUT + k2 + "xxxx");
                                rows.push_back(r);
                            }
                            Vector<string> filterLines;
                            if (!Utils::trim(searchKhoa).empty()) filterLines.push_back("Tu khoa tim kiem: " + Utils::trim(searchKhoa));
                            string outPath = "data/BaoCao_DanhMuc_Khoa_DUT.xls";
                            bool okExp = ql.xuatBangDuLieuExcel(outPath, "DANH MUC KHOA DAO TAO DAI HOC BACH KHOA", hd, wd, rows, filterLines, "khoa");
                            showToast = true;
                            if (okExp) {
                                toastMsg = "Da xuat Excel: " + outPath;
                                OpenFileInDefaultApp(outPath);
                            } else {
                                toastMsg = "Loi: Khong the xuat bao cao Excel ra " + outPath;
                            }
                        }
                        if (impKhoa) {
                            bool ok = ql.khoiTaoDuLieuMauMySQL();
                            pagKhoa.resetToFirstPage();
                            showToast = true;
                            toastMsg = ok ? "Da import & dong bo danh muc Khoa DUT thanh cong!"
                                          : "Loi: Khong the dong bo danh muc Khoa (kiem tra MySQL)!";
                        }

                        ImGui::Spacing();

                        // 2. FILTERING & PAGINATION SLICING
                        Vector<Khoa> filteredKhoa;
                        string sK = Utils::toLower(Utils::trim(searchKhoa));
                        for (size_t i = 0; i < ql.getDanhSachKhoa().size(); ++i) {
                            const Khoa& k = ql.getDanhSachKhoa()[i];
                            if (sK.empty() ||
                                Utils::toLower(k.maKhoa).find(sK) != string::npos ||
                                Utils::toLower(k.tenKhoa).find(sK) != string::npos ||
                                Utils::toLower(k.maKhoaTheoChuanDUT).find(sK) != string::npos) {
                                filteredKhoa.push_back(k);
                            }
                        }
                        pagKhoa.updateTotal((int)filteredKhoa.size());

                        // 3. TABLE (BUG-01 Sort + BUG-02 Resize)
                        if (ImGui::BeginTable("TblManageKhoa_v2", 6, GetCommonTableFlags(), ImVec2(0, CalcAvailHeight()))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 40);
                            ImGui::TableSetupColumn("Ma Khoa (PK)", ImGuiTableColumnFlags_WidthFixed, 120);
                            ImGui::TableSetupColumn("Ten Khoa Dao Tao DUT", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Ma Dinh Danh DUT", ImGuiTableColumnFlags_WidthFixed, 140);
                            ImGui::TableSetupColumn("Quy Uoc Ma SV", ImGuiTableColumnFlags_WidthFixed, 180);
                            ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 102);
                            RenderSortableTableHeadersRow(6, pagKhoa);
                            if (pagKhoa.sortCol >= 1 && pagKhoa.sortCol <= 4 && filteredKhoa.size() > 1) {
                                for (size_t a = 0; a + 1 < filteredKhoa.size(); ++a) {
                                    for (size_t b = a + 1; b < filteredKhoa.size(); ++b) {
                                        string va, vb;
                                        switch (pagKhoa.sortCol) {
                                            case 1: va = Utils::toLower(filteredKhoa[a].maKhoa); vb = Utils::toLower(filteredKhoa[b].maKhoa); break;
                                            case 2: va = Utils::toLower(filteredKhoa[a].tenKhoa); vb = Utils::toLower(filteredKhoa[b].tenKhoa); break;
                                            default: va = Utils::toLower(filteredKhoa[a].maKhoaTheoChuanDUT); vb = Utils::toLower(filteredKhoa[b].maKhoaTheoChuanDUT); break;
                                        }
                                        bool swapIt = pagKhoa.sortAsc ? (va > vb) : (va < vb);
                                        if (swapIt) { Khoa tmp = filteredKhoa[a]; filteredKhoa[a] = filteredKhoa[b]; filteredKhoa[b] = tmp; }
                                    }
                                }
                            }

                            if (filteredKhoa.empty()) {
                                RenderCommonEmptyRow(6, "Khong tim thay khoa nao phu hop!");
                            } else {
                                int offset = pagKhoa.getOffset();
                                int pSize = pagKhoa.getPageSize();
                                int endIdx = (offset + pSize < (int)filteredKhoa.size()) ? (offset + pSize) : (int)filteredKhoa.size();

                                for (int i = offset; i < endIdx; ++i) {
                                    const Khoa& k = filteredKhoa[i];
                                    ImGui::TableNextRow();

                                    ImGui::TableSetColumnIndex(0);
                                    char rId[32]; sprintf(rId, "##row_kr_%d", i); RenderRowHover(rId);
                                    AlignAndRenderCenter(to_string(i + 1));

                                    ImGui::TableSetColumnIndex(1);
                                    AlignAndRenderCenter(k.maKhoa, ImVec4(1.0f, 0.85f, 0.3f, 1.0f));

                                    ImGui::TableSetColumnIndex(2);
                                    AlignAndRenderTextLeft(k.tenKhoa);

                                    ImGui::TableSetColumnIndex(3);
                                    AlignAndRenderCenter(k.maKhoaTheoChuanDUT, ImVec4(0.4f, 0.8f, 1.0f, 1.0f));

                                    ImGui::TableSetColumnIndex(4);
                                    AlignAndRenderCenter(k.maKhoaTheoChuanDUT + to_string(ql.getNamTuyenSinhHienHanh() % 100) + "xxxx", ImVec4(0.2f, 0.95f, 0.4f, 1.0f));

                                    ImGui::TableSetColumnIndex(5);
                                    bool vClk = false, eClk = false, dClk = false;
                                    RenderCommonActionCell(k.maKhoa, vClk, eClk, dClk, true, true, true, "Xem chi tiet khoa", "Sua thong tin khoa", "Xoa khoa dao tao");
                                    if (vClk) {
                                        viewKhoaData = k;
                                        showViewKhoaModal = true;
                                    }
                                    if (eClk) {
                                        strcpy(editKhoaMa, k.maKhoa.c_str());
                                        strcpy(editKhoaTen, k.tenKhoa.c_str());
                                        strcpy(editKhoaMaDUT, k.maKhoaTheoChuanDUT.c_str());
                                        editKhoaError = "";
                                        showEditKhoaModal = true;
                                    }
                                    if (dClk) {
                                        st.requestDelete(DEL_KHOA, k.maKhoa, "Khoa dao tao [" + k.maKhoa + "]", k.tenKhoa);
                                    }
                                }
                            }
                            ImGui::EndTable();
                        }

                        // 4. BOTTOM PAGINATION BAR
                        RenderCommonPaginationBar("pagKhoa", pagKhoa);
}
