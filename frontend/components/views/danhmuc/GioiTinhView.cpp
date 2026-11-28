#include "frontend/components/views/danhmuc/GioiTinhView.h"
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

void RenderGioiTinhView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& searchGioiTinh = st.searchGioiTinh; auto& pagGioiTinh = st.pagGioiTinh;
    auto& addGioiTinhMa = st.addGioiTinhMa; auto& addGioiTinhTen = st.addGioiTinhTen; auto& addGioiTinhDesc = st.addGioiTinhDesc;
    auto& addGioiTinhError = st.addGioiTinhError; auto& showAddGioiTinhModal = st.showAddGioiTinhModal;
    auto& editGioiTinhMa = st.editGioiTinhMa; auto& editGioiTinhTen = st.editGioiTinhTen; auto& editGioiTinhDesc = st.editGioiTinhDesc;
    auto& editGioiTinhError = st.editGioiTinhError; auto& showEditGioiTinhModal = st.showEditGioiTinhModal;
    auto& viewGioiTinhData = st.viewGioiTinhData; auto& showViewGioiTinhModal = st.showViewGioiTinhModal;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

                        ImGui::Spacing();

                        // 1. TOP TOOLBAR (LEFT: QUICK SEARCH | RIGHT: ACTION TOOLBAR)
                        ImGui::SetNextItemWidth(320);
                        ImGui::InputTextWithHint("##searchGioiTinh", "Tim theo Ma, Ten gioi tinh...", searchGioiTinh, sizeof(searchGioiTinh));

                        ImGui::SameLine();
                        bool addGT = false, expGT = false, impGT = false;
                        ActionToolbarConfig cfgGT;
                        RenderCommonActionToolbar("gioitinh", cfgGT, addGT, expGT, impGT);
                        if (addGT) {
                            addGioiTinhMa[0] = '\0';
                            addGioiTinhTen[0] = '\0';
                            addGioiTinhDesc[0] = '\0';
                            addGioiTinhError = "";
                            showAddGioiTinhModal = true;
                        }
                        if (expGT) {
                            Vector<string> hd; hd.push_back("STT"); hd.push_back("Ma Gioi Tinh (PK)"); hd.push_back("Ten Hien Thi"); hd.push_back("Mo Ta Chi Tiet");
                            Vector<int> wd; wd.push_back(50); wd.push_back(120); wd.push_back(160); wd.push_back(280);
                            Vector<Vector<string>> rows;
                            string kwExp = Utils::toLower(Utils::trim(searchGioiTinh));
                            int sttExp = 0;
                            for (size_t i = 0; i < ql.getDanhSachGioiTinh().size(); ++i) {
                                const GioiTinh& gt = ql.getDanhSachGioiTinh()[i];
                                if (!kwExp.empty() &&
                                    Utils::toLower(gt.maGioiTinh).find(kwExp) == string::npos &&
                                    Utils::toLower(gt.tenGioiTinh).find(kwExp) == string::npos &&
                                    Utils::toLower(gt.moTa).find(kwExp) == string::npos) continue;
                                sttExp++;
                                Vector<string> r;
                                r.push_back(to_string(sttExp));
                                r.push_back(gt.maGioiTinh);
                                r.push_back(gt.tenGioiTinh);
                                r.push_back(gt.moTa);
                                rows.push_back(r);
                            }
                            Vector<string> filterLines;
                            if (!Utils::trim(searchGioiTinh).empty()) filterLines.push_back("Tu khoa tim kiem: " + Utils::trim(searchGioiTinh));
                            string outPath = "data/BaoCao_DanhMuc_GioiTinh.xls";
                            bool okExp = ql.xuatBangDuLieuExcel(outPath, "DANH MUC GIOI TINH HE THONG", hd, wd, rows, filterLines, "gioi tinh");
                            showToast = true;
                            if (okExp) {
                                toastMsg = "Da xuat Excel: " + outPath;
                                OpenFileInDefaultApp(outPath);
                            } else {
                                toastMsg = "Loi: Khong the xuat bao cao Excel ra " + outPath;
                            }
                        }
                        if (impGT) {
                            bool ok = ql.khoiTaoDuLieuMauMySQL();
                            pagGioiTinh.resetToFirstPage();
                            showToast = true;
                            toastMsg = ok ? "Da import & dong bo danh muc Gioi tinh thanh cong!"
                                          : "Loi: Khong the dong bo danh muc Gioi tinh (kiem tra MySQL)!";
                        }

                        ImGui::Spacing();

                        // 2. FILTERING & PAGINATION SLICING
                        Vector<GioiTinh> filteredGT;
                        string sGT = Utils::toLower(Utils::trim(searchGioiTinh));
                        for (size_t i = 0; i < ql.getDanhSachGioiTinh().size(); ++i) {
                            const GioiTinh& gt = ql.getDanhSachGioiTinh()[i];
                            if (sGT.empty() ||
                                Utils::toLower(gt.maGioiTinh).find(sGT) != string::npos ||
                                Utils::toLower(gt.tenGioiTinh).find(sGT) != string::npos ||
                                Utils::toLower(gt.moTa).find(sGT) != string::npos) {
                                filteredGT.push_back(gt);
                            }
                        }
                        pagGioiTinh.updateTotal((int)filteredGT.size());

                        // 3. TABLE (BUG-01 Sort + BUG-02 Resize)
                        if (ImGui::BeginTable("TblManageGioiTinh_v2", 5, GetCommonTableFlags(), ImVec2(0, CalcAvailHeight()))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 40);
                            ImGui::TableSetupColumn("Ma (PK)", ImGuiTableColumnFlags_WidthFixed, 110);
                            ImGui::TableSetupColumn("Ten Hien Thi", ImGuiTableColumnFlags_WidthFixed, 180);
                            ImGui::TableSetupColumn("Mo Ta Chi Tiet", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 102);
                            RenderSortableTableHeadersRow(5, pagGioiTinh);
                            if (pagGioiTinh.sortCol >= 1 && pagGioiTinh.sortCol <= 3 && filteredGT.size() > 1) {
                                for (size_t a = 0; a + 1 < filteredGT.size(); ++a) {
                                    for (size_t b = a + 1; b < filteredGT.size(); ++b) {
                                        string va, vb;
                                        switch (pagGioiTinh.sortCol) {
                                            case 1: va = Utils::toLower(filteredGT[a].maGioiTinh); vb = Utils::toLower(filteredGT[b].maGioiTinh); break;
                                            case 2: va = Utils::toLower(filteredGT[a].tenGioiTinh); vb = Utils::toLower(filteredGT[b].tenGioiTinh); break;
                                            default: va = Utils::toLower(filteredGT[a].moTa); vb = Utils::toLower(filteredGT[b].moTa); break;
                                        }
                                        bool swapIt = pagGioiTinh.sortAsc ? (va > vb) : (va < vb);
                                        if (swapIt) { GioiTinh tmp = filteredGT[a]; filteredGT[a] = filteredGT[b]; filteredGT[b] = tmp; }
                                    }
                                }
                            }

                            if (filteredGT.empty()) {
                                RenderCommonEmptyRow(5, "Khong tim thay gioi tinh nao!");
                            } else {
                                int offset = pagGioiTinh.getOffset();
                                int pSize = pagGioiTinh.getPageSize();
                                int endIdx = (offset + pSize < (int)filteredGT.size()) ? (offset + pSize) : (int)filteredGT.size();

                                for (int i = offset; i < endIdx; ++i) {
                                    const GioiTinh& gt = filteredGT[i];
                                    ImGui::TableNextRow();

                                    ImGui::TableSetColumnIndex(0);
                                    char rId[32]; sprintf(rId, "##row_gtr_%d", i); RenderRowHover(rId);
                                    AlignAndRenderCenter(to_string(i + 1));

                                    ImGui::TableSetColumnIndex(1);
                                    AlignAndRenderCenter(gt.maGioiTinh, ImVec4(1.0f, 0.85f, 0.3f, 1.0f));

                                    ImGui::TableSetColumnIndex(2);
                                    AlignAndRenderCenter(gt.tenGioiTinh, ImVec4(0.4f, 0.8f, 1.0f, 1.0f));

                                    ImGui::TableSetColumnIndex(3);
                                    AlignAndRenderTextLeft(gt.moTa);

                                    ImGui::TableSetColumnIndex(4);
                                    bool vClk = false, eClk = false, dClk = false;
                                    RenderCommonActionCell(gt.maGioiTinh, vClk, eClk, dClk, true, true, true, "Xem chi tiet gioi tinh", "Sua thong tin gioi tinh", "Xoa gioi tinh");
                                    if (vClk) {
                                        viewGioiTinhData = gt;
                                        showViewGioiTinhModal = true;
                                    }
                                    if (eClk) {
                                        strcpy(editGioiTinhMa, gt.maGioiTinh.c_str());
                                        strcpy(editGioiTinhTen, gt.tenGioiTinh.c_str());
                                        strcpy(editGioiTinhDesc, gt.moTa.c_str());
                                        editGioiTinhError = "";
                                        showEditGioiTinhModal = true;
                                    }
                                    if (dClk) {
                                        st.requestDelete(DEL_GIOITINH, gt.maGioiTinh, "Gioi tinh [" + gt.maGioiTinh + "]", gt.tenGioiTinh);
                                    }
                                }
                            }
                            ImGui::EndTable();
                        }

                        // 4. BOTTOM PAGINATION BAR
                        RenderCommonPaginationBar("pagGioiTinh", pagGioiTinh);
}
