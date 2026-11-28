#include "frontend/components/views/danhmuc/TinhThanhView.h"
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

void RenderTinhThanhView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& searchTinhThanh = st.searchTinhThanh; auto& pagTinhThanh = st.pagTinhThanh;
    auto& addTinhThanhMa = st.addTinhThanhMa; auto& addTinhThanhTen = st.addTinhThanhTen; auto& addTinhThanhLoai = st.addTinhThanhLoai;
    auto& addTinhThanhError = st.addTinhThanhError; auto& showAddTinhThanhModal = st.showAddTinhThanhModal;
    auto& editTinhThanhMa = st.editTinhThanhMa; auto& editTinhThanhTen = st.editTinhThanhTen; auto& editTinhThanhLoai = st.editTinhThanhLoai;
    auto& editTinhThanhError = st.editTinhThanhError; auto& showEditTinhThanhModal = st.showEditTinhThanhModal;
    auto& viewTinhThanhData = st.viewTinhThanhData; auto& showViewTinhThanhModal = st.showViewTinhThanhModal;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

                        ImGui::Spacing();

                        // 1. TOP TOOLBAR (LEFT: QUICK SEARCH | RIGHT: ACTION TOOLBAR)
                        ImGui::SetNextItemWidth(320);
                        ImGui::InputTextWithHint("##searchTinhThanh", "Tim theo Ma tinh, Ten tinh/thanh pho...", searchTinhThanh, sizeof(searchTinhThanh));

                        ImGui::SameLine();
                        bool addTT = false, expTT = false, impTT = false;
                        ActionToolbarConfig cfgTT;
                        RenderCommonActionToolbar("tinhthanh", cfgTT, addTT, expTT, impTT);
                        if (addTT) {
                            addTinhThanhMa[0] = '\0';
                            addTinhThanhTen[0] = '\0';
                            strcpy(addTinhThanhLoai, "Tinh");
                            addTinhThanhError = "";
                            showAddTinhThanhModal = true;
                        }
                        if (expTT) {
                            Vector<string> hd; hd.push_back("STT"); hd.push_back("Ma Tinh (PK)"); hd.push_back("Ten Don Vi Hanh Chinh"); hd.push_back("Loai Hinh");
                            Vector<int> wd; wd.push_back(50); wd.push_back(110); wd.push_back(260); wd.push_back(200);
                            Vector<Vector<string>> rows;
                            string kwExp = Utils::toLower(Utils::trim(searchTinhThanh));
                            int sttExp = 0;
                            for (size_t i = 0; i < ql.getDanhSachTinhThanh().size(); ++i) {
                                const TinhThanh& tt = ql.getDanhSachTinhThanh()[i];
                                if (!kwExp.empty() &&
                                    Utils::toLower(tt.maTinh).find(kwExp) == string::npos &&
                                    Utils::toLower(tt.tenTinh).find(kwExp) == string::npos &&
                                    Utils::toLower(tt.loai).find(kwExp) == string::npos) continue;
                                sttExp++;
                                Vector<string> r;
                                r.push_back(to_string(sttExp));
                                r.push_back(tt.maTinh);
                                r.push_back(tt.tenTinh);
                                r.push_back(tt.loai);
                                rows.push_back(r);
                            }
                            Vector<string> filterLines;
                            if (!Utils::trim(searchTinhThanh).empty()) filterLines.push_back("Tu khoa tim kiem: " + Utils::trim(searchTinhThanh));
                            string outPath = "data/BaoCao_DanhMuc_TinhThanh.xls";
                            bool okExp = ql.xuatBangDuLieuExcel(outPath, "DANH MUC DON VI HANH CHINH TINH THANH PHO", hd, wd, rows, filterLines, "tinh/thanh pho");
                            showToast = true;
                            if (okExp) {
                                toastMsg = "Da xuat Excel: " + outPath;
                                OpenFileInDefaultApp(outPath);
                            } else {
                                toastMsg = "Loi: Khong the xuat bao cao Excel ra " + outPath;
                            }
                        }
                        if (impTT) {
                            bool ok = ql.khoiTaoDuLieuMauMySQL();
                            pagTinhThanh.resetToFirstPage();
                            showToast = true;
                            toastMsg = ok ? "Da import & dong bo danh muc Tinh / Thanh pho thanh cong!"
                                          : "Loi: Khong the dong bo danh muc Tinh / Thanh pho (kiem tra MySQL)!";
                        }

                        ImGui::Spacing();

                        // 2. FILTERING & PAGINATION SLICING
                        Vector<TinhThanh> filteredTT;
                        string sTT = Utils::toLower(Utils::trim(searchTinhThanh));
                        for (size_t i = 0; i < ql.getDanhSachTinhThanh().size(); ++i) {
                            const TinhThanh& tt = ql.getDanhSachTinhThanh()[i];
                            if (sTT.empty() ||
                                Utils::toLower(tt.maTinh).find(sTT) != string::npos ||
                                Utils::toLower(tt.tenTinh).find(sTT) != string::npos ||
                                Utils::toLower(tt.loai).find(sTT) != string::npos) {
                                filteredTT.push_back(tt);
                            }
                        }
                        pagTinhThanh.updateTotal((int)filteredTT.size());

                        // 3. TABLE (BUG-01 Sort + BUG-02 Resize)
                        if (ImGui::BeginTable("TblManageTinhThanh_v2", 5, GetCommonTableFlags(), ImVec2(0, CalcAvailHeight()))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 40);
                            ImGui::TableSetupColumn("Ma Tinh (PK)", ImGuiTableColumnFlags_WidthFixed, 110);
                            ImGui::TableSetupColumn("Ten Don Vi Hanh Chinh", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Loai Hinh", ImGuiTableColumnFlags_WidthFixed, 220);
                            ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 102);
                            RenderSortableTableHeadersRow(5, pagTinhThanh);
                            if (pagTinhThanh.sortCol >= 1 && pagTinhThanh.sortCol <= 3 && filteredTT.size() > 1) {
                                for (size_t a = 0; a + 1 < filteredTT.size(); ++a) {
                                    for (size_t b = a + 1; b < filteredTT.size(); ++b) {
                                        string va, vb;
                                        switch (pagTinhThanh.sortCol) {
                                            case 1: va = Utils::toLower(filteredTT[a].maTinh); vb = Utils::toLower(filteredTT[b].maTinh); break;
                                            case 2: va = Utils::toLower(filteredTT[a].tenTinh); vb = Utils::toLower(filteredTT[b].tenTinh); break;
                                            default: va = Utils::toLower(filteredTT[a].loai); vb = Utils::toLower(filteredTT[b].loai); break;
                                        }
                                        bool swapIt = pagTinhThanh.sortAsc ? (va > vb) : (va < vb);
                                        if (swapIt) { TinhThanh tmp = filteredTT[a]; filteredTT[a] = filteredTT[b]; filteredTT[b] = tmp; }
                                    }
                                }
                            }

                            if (filteredTT.empty()) {
                                RenderCommonEmptyRow(5, "Khong tim thay tinh thanh nao!");
                            } else {
                                int offset = pagTinhThanh.getOffset();
                                int pSize = pagTinhThanh.getPageSize();
                                int endIdx = (offset + pSize < (int)filteredTT.size()) ? (offset + pSize) : (int)filteredTT.size();

                                for (int i = offset; i < endIdx; ++i) {
                                    const TinhThanh& tt = filteredTT[i];
                                    ImGui::TableNextRow();

                                    ImGui::TableSetColumnIndex(0);
                                    char rId[32]; sprintf(rId, "##row_ttr_%d", i); RenderRowHover(rId);
                                    AlignAndRenderCenter(to_string(i + 1));

                                    ImGui::TableSetColumnIndex(1);
                                    AlignAndRenderCenter(tt.maTinh, ImVec4(1.0f, 0.85f, 0.3f, 1.0f));

                                    ImGui::TableSetColumnIndex(2);
                                    AlignAndRenderTextLeft(tt.tenTinh);

                                    ImGui::TableSetColumnIndex(3);
                                    AlignAndRenderTextLeft(tt.loai);

                                    ImGui::TableSetColumnIndex(4);
                                    bool vClk = false, eClk = false, dClk = false;
                                    RenderCommonActionCell(tt.maTinh, vClk, eClk, dClk, true, true, true, "Xem chi tiet tinh thanh", "Sua thong tin tinh thanh", "Xoa tinh thanh");
                                    if (vClk) {
                                        viewTinhThanhData = tt;
                                        showViewTinhThanhModal = true;
                                    }
                                    if (eClk) {
                                        strcpy(editTinhThanhMa, tt.maTinh.c_str());
                                        strcpy(editTinhThanhTen, tt.tenTinh.c_str());
                                        strcpy(editTinhThanhLoai, tt.loai.c_str());
                                        editTinhThanhError = "";
                                        showEditTinhThanhModal = true;
                                    }
                                    if (dClk) {
                                        st.requestDelete(DEL_TINHTHANH, tt.maTinh, "Tinh / Thanh pho [" + tt.maTinh + "]", tt.tenTinh);
                                    }
                                }
                            }
                            ImGui::EndTable();
                        }

                        // 4. BOTTOM PAGINATION BAR
                        RenderCommonPaginationBar("pagTinhThanh", pagTinhThanh);
}
