#include "frontend/components/views/xettuyen/TanSinhVienView.h"
#include "frontend/components/dungchung/CommonTable.h"
#include "frontend/components/dungchung/FormControls.h"
#include "backend/common/Utils.h"
#include "backend/config/Constants.h"
#include "imgui.h"
#include <cstdio>
#include <cstring>
#include <ctime>
#include <map>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;

namespace {
struct NganhTreeNode {
    string maNganh;
    string tenNganh;
    int count = 0;
    map<string, int> lops;
};

struct KhoaTreeNode {
    string maKhoa;
    string tenKhoa;
    int count = 0;
    int lopCount = 0;
    map<string, NganhTreeNode> nganhs;
};

bool renderBreadcrumbLink(const char* id, const string& label, bool isCurrent) {
    if (isCurrent) {
        ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "%s", label.c_str());
        return false;
    }
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.21f, 0.32f, 0.85f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.38f, 0.62f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.18f, 0.32f, 0.55f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.85f, 0.90f, 0.96f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(7.0f, 2.5f));
    string btnLbl = label + "##" + id;
    bool clicked = ImGui::Button(btnLbl.c_str());
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(4);
    return clicked;
}
} // namespace

void RenderTanSinhVienView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& filterTanSVKhoa  = st.filterTanSVKhoa;
    auto& filterTanSVNganh = st.filterTanSVNganh;
    auto& filterTanSVLop   = st.filterTanSVLop;
    auto& searchTanSV      = st.searchTanSV;
    auto& searchTanSVTree  = st.searchTanSVTree;
    auto& pagTanSV         = st.pagTanSV;
    auto& selectedSBD      = st.selectedSBD;
    auto& showDetailModal  = st.showDetailModal;
    auto& showDeleteModal  = st.showDeleteModal;
    auto& showToast        = st.showToast;
    auto& toastMsg         = st.toastMsg;

    int namLoc = st.filterXetTuyenNam;
    bool isCurrentYear = (namLoc == ql.getNamTuyenSinhHienHanh());

    // Tu dong reset bo loc khi nguoi dung chuyen doi Nam tuyen sinh
    if (st.lastTanSVNam != namLoc) {
        if (st.lastTanSVNam != -1) {
            filterTanSVKhoa = "ALL";
            filterTanSVNganh = "ALL";
            filterTanSVLop = "ALL";
            st.tanSVTreeDepth = 0;
            pagTanSV.resetToFirstPage();
        }
        st.lastTanSVNam = namLoc;
    }

    // =========================================================================
    // 1. GOM NHOM CAY PHAN CAP: KHOA -> NGANH -> LOP SINH HOAT (NAM DANG LOC)
    // =========================================================================
    map<string, KhoaTreeNode> treeData;
    int totalAdmitted = 0;

    const auto& dsTS = ql.getDanhSach();
    for (size_t i = 0; i < dsTS.size(); ++i) {
        const ThiSinh& ts = dsTS[i];
        if ((namLoc > 0 && ts.getNamTuyenSinh() != namLoc) || !ts.daTrungTuyen()) continue;

        totalAdmitted++;
        string maNganh = ts.getNganhTrungTuyen();
        string maKhoa  = ql.layMaKhoaCuaNganh(maNganh);
        if (maKhoa.empty()) maKhoa = "KHAC";
        string lopSH   = ts.getLopSinhHoat();
        if (lopSH.empty()) lopSH = "(Chua phan lop)";

        KhoaTreeNode& kNode = treeData[maKhoa];
        if (kNode.maKhoa.empty()) {
            kNode.maKhoa  = maKhoa;
            kNode.tenKhoa = ql.layTenKhoa(maKhoa);
        }
        kNode.count++;

        NganhTreeNode& nNode = kNode.nganhs[maNganh];
        if (nNode.maNganh.empty()) {
            nNode.maNganh  = maNganh;
            nNode.tenNganh = ql.layTenNganh(maNganh);
        }
        nNode.count++;
        nNode.lops[lopSH]++;
    }

    for (auto itK = treeData.begin(); itK != treeData.end(); ++itK) {
        int sumLop = 0;
        for (auto itN = itK->second.nganhs.begin(); itN != itK->second.nganhs.end(); ++itN) {
            sumLop += (int)itN->second.lops.size();
        }
        itK->second.lopCount = sumLop;
    }

    // Neu node dang chon khong con ton tai trong nam moi -> tu dong lui ve ALL
    if (filterTanSVKhoa != "ALL" && treeData.find(filterTanSVKhoa) == treeData.end()) {
        filterTanSVKhoa = "ALL";
        filterTanSVNganh = "ALL";
        filterTanSVLop = "ALL";
        st.tanSVTreeDepth = 0;
    }
    if (filterTanSVNganh != "ALL") {
        bool foundNganh = false;
        for (auto itK = treeData.begin(); itK != treeData.end(); ++itK) {
            if (filterTanSVKhoa != "ALL" && itK->first != filterTanSVKhoa) continue;
            if (itK->second.nganhs.find(filterTanSVNganh) != itK->second.nganhs.end()) {
                foundNganh = true;
                break;
            }
        }
        if (!foundNganh) {
            filterTanSVNganh = "ALL";
            filterTanSVLop = "ALL";
            if (st.tanSVTreeDepth > 1) st.tanSVTreeDepth = 1;
        }
    }
    if (filterTanSVLop != "ALL") {
        bool foundLop = false;
        for (auto itK = treeData.begin(); itK != treeData.end(); ++itK) {
            if (filterTanSVKhoa != "ALL" && itK->first != filterTanSVKhoa) continue;
            for (auto itN = itK->second.nganhs.begin(); itN != itK->second.nganhs.end(); ++itN) {
                if (filterTanSVNganh != "ALL" && itN->first != filterTanSVNganh) continue;
                if (itN->second.lops.find(filterTanSVLop) != itN->second.lops.end()) {
                    foundLop = true;
                    break;
                }
            }
            if (foundLop) break;
        }
        if (!foundLop) {
            filterTanSVLop = "ALL";
            if (st.tanSVTreeDepth > 2) st.tanSVTreeDepth = 2;
        }
    }

    ImGui::Spacing();

    // =========================================================================
    // 2. BO CUC MASTER-DETAIL 2 COT (TRAI: CAY TO CHUC | PHAI: CHI TIET & BANG)
    // =========================================================================
    float totalW = ImGui::GetContentRegionAvail().x;
    float leftW = totalW * 0.26f;
    if (leftW < 260.0f) leftW = 260.0f;
    if (leftW > 340.0f) leftW = 340.0f;

    // -------------------------------------------------------------------------
    // COT TRAI: CAY TO CHUC (KHOA -> NGANH -> LOP SINH HOAT)
    // -------------------------------------------------------------------------
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.09f, 0.12f, 0.18f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 10.0f));
    if (ImGui::BeginChild("TanSV_TreePane", ImVec2(leftW, 0), true)) {
        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.35f, 1.0f), "CAY TO CHUC LOP SINH HOAT");
        ImGui::Spacing();

        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##searchTanSVTree", "Loc nhanh Khoa, Nganh, Lop...", searchTanSVTree, sizeof(searchTanSVTree));
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        // Muc goc: Tat ca Tan sinh vien
        bool isAllSelected = (st.tanSVTreeDepth == 0);
        char rootLabel[128];
        sprintf(rootLabel, "Tat ca Tan sinh vien (%d SV)##root_all_tsv", totalAdmitted);
        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.20f, 0.40f, 0.70f, 0.85f));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.24f, 0.45f, 0.76f, 0.90f));
        if (ImGui::Selectable(rootLabel, isAllSelected, 0, ImVec2(0, 24.0f))) {
            filterTanSVKhoa = "ALL";
            filterTanSVNganh = "ALL";
            filterTanSVLop = "ALL";
            st.tanSVTreeDepth = 0;
            pagTanSV.resetToFirstPage();
        }
        ImGui::PopStyleColor(2);

        ImGui::Spacing();

        string treeKw = Utils::toLower(Utils::trim(searchTanSVTree));
        bool treeKwChanged = (treeKw != st.lastSearchTanSVTree);
        st.lastSearchTanSVTree = treeKw;

        if (treeData.empty()) {
            ImGui::TextDisabled("Chua co du lieu trung tuyen.");
        } else {
            int visibleKhoaCount = 0;
            for (auto itK = treeData.begin(); itK != treeData.end(); ++itK) {
                const KhoaTreeNode& kNode = itK->second;
                bool khoaSelfMatch = treeKw.empty() ||
                    Utils::toLower(kNode.maKhoa).find(treeKw) != string::npos ||
                    Utils::toLower(kNode.tenKhoa).find(treeKw) != string::npos;

                bool khoaHasVisibleChild = false;
                if (!treeKw.empty()) {
                    for (auto itN = kNode.nganhs.begin(); itN != kNode.nganhs.end(); ++itN) {
                        const NganhTreeNode& nNode = itN->second;
                        if (Utils::toLower(nNode.maNganh).find(treeKw) != string::npos ||
                            Utils::toLower(nNode.tenNganh).find(treeKw) != string::npos) {
                            khoaHasVisibleChild = true;
                            break;
                        }
                        for (auto itL = nNode.lops.begin(); itL != nNode.lops.end(); ++itL) {
                            if (Utils::toLower(itL->first).find(treeKw) != string::npos) {
                                khoaHasVisibleChild = true;
                                break;
                            }
                        }
                        if (khoaHasVisibleChild) break;
                    }
                }
                if (!khoaSelfMatch && !khoaHasVisibleChild) continue;
                visibleKhoaCount++;

                // Level 1: Khoa
                bool isKhoaSel = (st.tanSVTreeDepth == 1 && filterTanSVKhoa == kNode.maKhoa);
                ImGuiTreeNodeFlags khoaFlags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
                if (isKhoaSel) khoaFlags |= ImGuiTreeNodeFlags_Selected;
                if (filterTanSVKhoa == kNode.maKhoa || treeData.size() <= 3) {
                    khoaFlags |= ImGuiTreeNodeFlags_DefaultOpen;
                }
                // Chu dong xo node Khoa khi tu khoa khop cap con (Nganh / Lop)
                if (treeKwChanged && !treeKw.empty() && khoaHasVisibleChild) {
                    ImGui::SetNextItemOpen(true, ImGuiCond_Always);
                }

                char khoaLbl[256];
                sprintf(khoaLbl, "[%s] (%d SV | %d lop)##khoa_%s",
                        kNode.maKhoa.c_str(), kNode.count, kNode.lopCount, kNode.maKhoa.c_str());

                ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.20f, 0.40f, 0.70f, 0.85f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.96f, 0.98f, 1.0f));
                bool khoaOpen = ImGui::TreeNodeEx(khoaLbl, khoaFlags);
                ImGui::PopStyleColor(2);

                if (ImGui::IsItemHovered() && !kNode.tenKhoa.empty()) {
                    ImGui::SetTooltip("Khoa %s (%s)\n%d sinh vien - %d lop sinh hoat",
                                      kNode.tenKhoa.c_str(), kNode.maKhoa.c_str(), kNode.count, kNode.lopCount);
                }
                if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) {
                    filterTanSVKhoa = kNode.maKhoa;
                    filterTanSVNganh = "ALL";
                    filterTanSVLop = "ALL";
                    st.tanSVTreeDepth = 1;
                    pagTanSV.resetToFirstPage();
                }

                if (khoaOpen) {
                    for (auto itN = kNode.nganhs.begin(); itN != kNode.nganhs.end(); ++itN) {
                        const NganhTreeNode& nNode = itN->second;
                        bool nganhSelfMatch = khoaSelfMatch ||
                            Utils::toLower(nNode.maNganh).find(treeKw) != string::npos ||
                            Utils::toLower(nNode.tenNganh).find(treeKw) != string::npos;

                        bool nganhHasVisibleLop = false;
                        if (!treeKw.empty()) {
                            for (auto itL = nNode.lops.begin(); itL != nNode.lops.end(); ++itL) {
                                if (Utils::toLower(itL->first).find(treeKw) != string::npos) {
                                    nganhHasVisibleLop = true;
                                    break;
                                }
                            }
                        }
                        if (!nganhSelfMatch && !nganhHasVisibleLop) continue;

                        // Level 2: Nganh
                        bool isNganhSel = (st.tanSVTreeDepth == 2 &&
                                           filterTanSVKhoa == kNode.maKhoa &&
                                           filterTanSVNganh == nNode.maNganh);
                        ImGuiTreeNodeFlags nganhFlags = ImGuiTreeNodeFlags_OpenOnArrow |
                                                        ImGuiTreeNodeFlags_SpanAvailWidth |
                                                        ImGuiTreeNodeFlags_DefaultOpen;
                        if (isNganhSel) nganhFlags |= ImGuiTreeNodeFlags_Selected;
                        // Chu dong xo node Nganh khi tu khoa khop cap con (Lop)
                        if (treeKwChanged && !treeKw.empty() && nganhHasVisibleLop) {
                            ImGui::SetNextItemOpen(true, ImGuiCond_Always);
                        }

                        string shortTenNganh = nNode.tenNganh;
                        if (shortTenNganh.length() > 26) shortTenNganh = shortTenNganh.substr(0, 24) + "..";

                        char nganhLbl[256];
                        sprintf(nganhLbl, "%s (%d)##ng_%s_%s",
                                shortTenNganh.c_str(), nNode.count, kNode.maKhoa.c_str(), nNode.maNganh.c_str());

                        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.20f, 0.40f, 0.70f, 0.85f));
                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.82f, 0.88f, 0.95f, 1.0f));
                        bool nganhOpen = ImGui::TreeNodeEx(nganhLbl, nganhFlags);
                        ImGui::PopStyleColor(2);

                        if (ImGui::IsItemHovered()) {
                            ImGui::SetTooltip("%s [%s]\n%d sinh vien - %d lop",
                                              nNode.tenNganh.c_str(), nNode.maNganh.c_str(),
                                              nNode.count, (int)nNode.lops.size());
                        }
                        if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) {
                            filterTanSVKhoa = kNode.maKhoa;
                            filterTanSVNganh = nNode.maNganh;
                            filterTanSVLop = "ALL";
                            st.tanSVTreeDepth = 2;
                            pagTanSV.resetToFirstPage();
                        }

                        if (nganhOpen) {
                            for (auto itL = nNode.lops.begin(); itL != nNode.lops.end(); ++itL) {
                                const string& tenLop = itL->first;
                                int lopSV = itL->second;
                                if (!nganhSelfMatch && Utils::toLower(tenLop).find(treeKw) == string::npos) continue;

                                // Level 3: Lop sinh hoat
                                bool isLopSel = (st.tanSVTreeDepth == 3 &&
                                                 filterTanSVKhoa == kNode.maKhoa &&
                                                 filterTanSVNganh == nNode.maNganh &&
                                                 filterTanSVLop == tenLop);
                                ImGuiTreeNodeFlags lopFlags = ImGuiTreeNodeFlags_Leaf |
                                                              ImGuiTreeNodeFlags_NoTreePushOnOpen |
                                                              ImGuiTreeNodeFlags_SpanAvailWidth;
                                if (isLopSel) lopFlags |= ImGuiTreeNodeFlags_Selected;

                                char lopLbl[192];
                                sprintf(lopLbl, "%s  (%d SV)##lop_%s_%s",
                                        tenLop.c_str(), lopSV, nNode.maNganh.c_str(), tenLop.c_str());

                                ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.18f, 0.45f, 0.75f, 0.90f));
                                ImGui::PushStyleColor(ImGuiCol_Text, isLopSel
                                    ? ImVec4(1.0f, 1.0f, 1.0f, 1.0f)
                                    : ImVec4(0.38f, 0.84f, 1.0f, 1.0f));
                                ImGui::TreeNodeEx(lopLbl, lopFlags);
                                ImGui::PopStyleColor(2);

                                if (ImGui::IsItemClicked()) {
                                    filterTanSVKhoa = kNode.maKhoa;
                                    filterTanSVNganh = nNode.maNganh;
                                    filterTanSVLop = tenLop;
                                    st.tanSVTreeDepth = 3;
                                    pagTanSV.resetToFirstPage();
                                }
                            }
                            ImGui::TreePop();
                        }
                    }
                    ImGui::TreePop();
                }
            }
            if (visibleKhoaCount == 0) {
                ImGui::TextDisabled("Khong tim thay Khoa/Nganh/Lop phu hop.");
            }
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor();

    // -------------------------------------------------------------------------
    // COT PHAI: BREADCRUMB + MINI STATS + TOOLBAR + BANG TAN SINH VIEN
    // -------------------------------------------------------------------------
    ImGui::SameLine(0.0f, 10.0f);
    if (ImGui::BeginChild("TanSV_DetailPane", ImVec2(0, 0), false)) {
        // 2.1. Loc danh sach sinh vien theo node dang chon + tu khoa tim kiem
        Vector<size_t> filteredTSV;
        double sumDiem = 0.0;
        double maxDiem = 0.0;
        int cntNam = 0;
        int cntNu  = 0;

        string kwSearch = Utils::toLower(Utils::trim(searchTanSV));
        for (size_t i = 0; i < dsTS.size(); ++i) {
            const ThiSinh& ts = dsTS[i];
            if ((namLoc > 0 && ts.getNamTuyenSinh() != namLoc) || !ts.daTrungTuyen()) continue;

            string maNganh = ts.getNganhTrungTuyen();
            string maK     = ql.layMaKhoaCuaNganh(maNganh);
            string lopSH   = ts.getLopSinhHoat();
            if (lopSH.empty()) lopSH = "(Chua phan lop)";

            if (filterTanSVKhoa != "ALL" && maK != filterTanSVKhoa) continue;
            if (filterTanSVNganh != "ALL" && maNganh != filterTanSVNganh) continue;
            if (filterTanSVLop != "ALL" && lopSH != filterTanSVLop) continue;

            if (!kwSearch.empty()) {
                if (Utils::toLower(ts.getHoTen()).find(kwSearch) == string::npos &&
                    Utils::toLower(ts.getMaSinhVien()).find(kwSearch) == string::npos) {
                    continue;
                }
            }

            filteredTSV.push_back(i);
            double d = ts.tinhTongDiem();
            sumDiem += d;
            if (filteredTSV.size() == 1 || d > maxDiem) maxDiem = d;
            string gtUpper = Utils::toUpper(ts.getGioiTinh());
            if (gtUpper == AdmissionConst::GT_NAM) cntNam++;
            else if (gtUpper == AdmissionConst::GT_NU) cntNu++;
        }

        int cntFiltered = (int)filteredTSV.size();
        double avgDiem = (cntFiltered > 0) ? (sumDiem / cntFiltered) : 0.0;

        // 2.2. HEADER BANNER: BREADCRUMB TUONG TAC + MINI STATS STRIP
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.10f, 0.14f, 0.21f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f, 8.0f));
        if (ImGui::BeginChild("TanSV_HeaderCard", ImVec2(0, 62.0f), true, ImGuiWindowFlags_NoScrollbar)) {
            // Dong 1: Breadcrumb
            string rootCrumb = (namLoc > 0) ? ("Khoa " + to_string(namLoc)) : "Tat ca khoa";
            bool atRoot = (filterTanSVKhoa == "ALL" && filterTanSVNganh == "ALL" && filterTanSVLop == "ALL");
            if (renderBreadcrumbLink("bc_root", rootCrumb, atRoot)) {
                filterTanSVKhoa = "ALL";
                filterTanSVNganh = "ALL";
                filterTanSVLop = "ALL";
                st.tanSVTreeDepth = 0;
                pagTanSV.resetToFirstPage();
            }

            if (filterTanSVKhoa != "ALL") {
                ImGui::SameLine();
                ImGui::TextDisabled(">");
                ImGui::SameLine();
                bool atKhoa = (filterTanSVNganh == "ALL" && filterTanSVLop == "ALL");
                string khoaCrumb = "Khoa " + filterTanSVKhoa;
                if (renderBreadcrumbLink("bc_khoa", khoaCrumb, atKhoa)) {
                    filterTanSVNganh = "ALL";
                    filterTanSVLop = "ALL";
                    if (st.tanSVTreeDepth > 1) st.tanSVTreeDepth = 1;
                    pagTanSV.resetToFirstPage();
                }
            }

            if (filterTanSVNganh != "ALL") {
                ImGui::SameLine();
                ImGui::TextDisabled(">");
                ImGui::SameLine();
                bool atNganh = (filterTanSVLop == "ALL");
                string nganhCrumb = ql.layTenNganh(filterTanSVNganh);
                if (nganhCrumb.length() > 36) nganhCrumb = nganhCrumb.substr(0, 34) + "..";
                if (renderBreadcrumbLink("bc_nganh", nganhCrumb, atNganh)) {
                    filterTanSVLop = "ALL";
                    if (st.tanSVTreeDepth > 2) st.tanSVTreeDepth = 2;
                    pagTanSV.resetToFirstPage();
                }
            }

            if (filterTanSVLop != "ALL") {
                ImGui::SameLine();
                ImGui::TextDisabled(">");
                ImGui::SameLine();
                renderBreadcrumbLink("bc_lop", "Lop " + filterTanSVLop, true);
            }

            // Dong 2: Mini Stats Strip
            ImGui::Spacing();
            ImGui::TextDisabled("Si so:");
            ImGui::SameLine(0, 5);
            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "%d SV", cntFiltered);

            ImGui::SameLine(0, 18);
            ImGui::TextDisabled("|  Diem TB:");
            ImGui::SameLine(0, 5);
            if (cntFiltered > 0) ImGui::TextColored(ImVec4(1.0f, 0.88f, 0.32f, 1.0f), "%.2f", avgDiem);
            else ImGui::TextDisabled("--");

            ImGui::SameLine(0, 18);
            ImGui::TextDisabled("|  Cao nhat:");
            ImGui::SameLine(0, 5);
            if (cntFiltered > 0) ImGui::TextColored(ImVec4(0.25f, 0.92f, 0.45f, 1.0f), "%.2f", maxDiem);
            else ImGui::TextDisabled("--");

            ImGui::SameLine(0, 18);
            ImGui::TextDisabled("|  Nam / Nu:");
            ImGui::SameLine(0, 5);
            ImGui::TextColored(ImVec4(0.82f, 0.88f, 0.96f, 1.0f), "%d / %d", cntNam, cntNu);
        }
        ImGui::EndChild();
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor();

        ImGui::Spacing();

        // 2.3. TOOLBAR (TIM KIEM MA SV / HO TEN + BO LOC KHOA / NGANH / LOP + THEM MOI / XUAT EXCEL)
        ImGui::SetNextItemWidth(210.0f);
        if (ImGui::InputTextWithHint("##searchTanSV", "Tim theo Ma SV, Ho va ten...", searchTanSV, sizeof(searchTanSV))) {
            pagTanSV.resetToFirstPage();
        }

        // Bo loc 1: Khoa (disabled khi cay ben trai da chon tu cap Khoa tro xuong)
        ImGui::SameLine(0.0f, 8.0f);
        ImGui::BeginDisabled(st.tanSVTreeDepth >= 1);
        ImGui::SetNextItemWidth(135.0f);
        string previewKhoa = (filterTanSVKhoa == "ALL") ? "Khoa: Tat ca" : ("Khoa: " + filterTanSVKhoa);
        if (ImGui::BeginCombo("##tsvFilterKhoa", previewKhoa.c_str())) {
            if (ImGui::Selectable("Tat ca Khoa##tsv_k_all", filterTanSVKhoa == "ALL")) {
                filterTanSVKhoa = "ALL";
                filterTanSVNganh = "ALL";
                filterTanSVLop = "ALL";
                pagTanSV.resetToFirstPage();
            }
            for (auto itK = treeData.begin(); itK != treeData.end(); ++itK) {
                string itemLbl = itK->first + " - " + itK->second.tenKhoa + "##tsv_k_" + itK->first;
                if (ImGui::Selectable(itemLbl.c_str(), filterTanSVKhoa == itK->first)) {
                    filterTanSVKhoa = itK->first;
                    filterTanSVNganh = "ALL";
                    filterTanSVLop = "ALL";
                    pagTanSV.resetToFirstPage();
                }
            }
            ImGui::EndCombo();
        }
        ImGui::EndDisabled();

        // Bo loc 2: Nganh (disabled khi cay ben trai da chon tu cap Nganh tro xuong)
        ImGui::SameLine(0.0f, 8.0f);
        ImGui::BeginDisabled(st.tanSVTreeDepth >= 2);
        ImGui::SetNextItemWidth(190.0f);
        string previewNganh = "Nganh: Tat ca";
        if (filterTanSVNganh != "ALL") {
            string tn = ql.layTenNganh(filterTanSVNganh);
            if (tn.length() > 20) tn = tn.substr(0, 18) + "..";
            previewNganh = "Nganh: " + tn;
        }
        if (ImGui::BeginCombo("##tsvFilterNganh", previewNganh.c_str())) {
            if (ImGui::Selectable("Tat ca Nganh##tsv_n_all", filterTanSVNganh == "ALL")) {
                filterTanSVNganh = "ALL";
                filterTanSVLop = "ALL";
                pagTanSV.resetToFirstPage();
            }
            for (auto itK = treeData.begin(); itK != treeData.end(); ++itK) {
                if (filterTanSVKhoa != "ALL" && itK->first != filterTanSVKhoa) continue;
                for (auto itN = itK->second.nganhs.begin(); itN != itK->second.nganhs.end(); ++itN) {
                    string itemLbl = itN->second.tenNganh + " (" + to_string(itN->second.count) + ")##tsv_n_" + itN->first;
                    if (ImGui::Selectable(itemLbl.c_str(), filterTanSVNganh == itN->first)) {
                        filterTanSVNganh = itN->first;
                        filterTanSVLop = "ALL";
                        pagTanSV.resetToFirstPage();
                    }
                }
            }
            ImGui::EndCombo();
        }
        ImGui::EndDisabled();

        // Bo loc 3: Lop sinh hoat (disabled khi cay ben trai da chon cap Lop)
        ImGui::SameLine(0.0f, 8.0f);
        ImGui::BeginDisabled(st.tanSVTreeDepth >= 3);
        ImGui::SetNextItemWidth(150.0f);
        string previewLop = (filterTanSVLop == "ALL") ? "Lop: Tat ca" : ("Lop: " + filterTanSVLop);
        if (ImGui::BeginCombo("##tsvFilterLop", previewLop.c_str())) {
            if (ImGui::Selectable("Tat ca Lop##tsv_l_all", filterTanSVLop == "ALL")) {
                filterTanSVLop = "ALL";
                pagTanSV.resetToFirstPage();
            }
            map<string, int> availLops;
            for (auto itK = treeData.begin(); itK != treeData.end(); ++itK) {
                if (filterTanSVKhoa != "ALL" && itK->first != filterTanSVKhoa) continue;
                for (auto itN = itK->second.nganhs.begin(); itN != itK->second.nganhs.end(); ++itN) {
                    if (filterTanSVNganh != "ALL" && itN->first != filterTanSVNganh) continue;
                    for (auto itL = itN->second.lops.begin(); itL != itN->second.lops.end(); ++itL) {
                        availLops[itL->first] += itL->second;
                    }
                }
            }
            for (auto itL = availLops.begin(); itL != availLops.end(); ++itL) {
                string itemLbl = itL->first + " (" + to_string(itL->second) + " SV)##tsv_l_" + itL->first;
                if (ImGui::Selectable(itemLbl.c_str(), filterTanSVLop == itL->first)) {
                    filterTanSVLop = itL->first;
                    pagTanSV.resetToFirstPage();
                }
            }
            ImGui::EndCombo();
        }
        ImGui::EndDisabled();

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
            for (size_t i = 0; i < filteredTSV.size(); ++i) {
                const ThiSinh& ts = dsTS[filteredTSV[i]];
                Vector<string> r;
                r.push_back(to_string((int)i + 1));
                r.push_back(ts.getMaSinhVien());
                r.push_back(ts.getHoTen());
                r.push_back(ts.getLopSinhHoat());
                r.push_back(ql.layTenNganh(ts.getNganhTrungTuyen()));
                r.push_back(ql.layMaKhoaCuaNganh(ts.getNganhTrungTuyen()));
                r.push_back("NV" + to_string(ts.getNguyenVongTrungTuyen()));
                char bDiem[32]; sprintf(bDiem, "%.2f", ts.tinhTongDiem());
                r.push_back(bDiem);
                rows.push_back(r);
            }

            Vector<string> filterLines;
            if (namLoc > 0) filterLines.push_back("Nam tuyen sinh: " + to_string(namLoc) + " (Khoa K" + to_string(namLoc % 100) + ")");
            if (filterTanSVKhoa != "ALL") filterLines.push_back("Khoa dao tao: " + ql.layTenKhoa(filterTanSVKhoa));
            if (filterTanSVNganh != "ALL") filterLines.push_back("Nganh dao tao: " + ql.layTenNganh(filterTanSVNganh));
            if (filterTanSVLop != "ALL") filterLines.push_back("Lop sinh hoat: " + filterTanSVLop);
            if (!kwSearch.empty()) filterLines.push_back("Tu khoa tim kiem: " + Utils::trim(searchTanSV));

            string outPath;
            string reportTitle;
            if (filterTanSVLop != "ALL") {
                outPath = "data/BaoCao_TanSinhVien_Lop_" + filterTanSVLop + ".xls";
                reportTitle = "DANH SACH TAN SINH VIEN LOP " + filterTanSVLop + " (" + namTitle + ")";
            } else if (filterTanSVKhoa != "ALL") {
                outPath = "data/BaoCao_TanSinhVien_" + filterTanSVKhoa + "_" + namSuffix + ".xls";
                reportTitle = "DANH SACH TAN SINH VIEN KHOA " + filterTanSVKhoa + " (" + namTitle + ")";
            } else {
                outPath = "data/BaoCao_TanSinhVien_DUT_" + namSuffix + ".xls";
                reportTitle = "DANH SACH TAN SINH VIEN DUT " + namTitle;
            }

            bool okExp = ql.xuatBangDuLieuExcel(outPath, reportTitle, hd, wd, rows, filterLines, "tan sinh vien");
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

        // 2.4. PHAN TRANG & BANG DU LIEU
        pagTanSV.update(cntFiltered);
        int offsetTSV = pagTanSV.getOffset();
        int endTSV = (offsetTSV + pagTanSV.getPageSize() < cntFiltered) ?
                     (offsetTSV + pagTanSV.getPageSize()) : cntFiltered;

        if (ImGui::BeginTable("TblTanSinhVienDUT_v2", 9, GetCommonTableFlags(), ImVec2(0, CalcAvailHeight()))) {
            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 35);
            ImGui::TableSetupColumn("Ma Sinh Vien DUT", ImGuiTableColumnFlags_WidthFixed, 125);
            ImGui::TableSetupColumn("Ho va Ten", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Lop Sinh Hoat", ImGuiTableColumnFlags_WidthFixed, 130);
            ImGui::TableSetupColumn("Nganh Trung Tuyen", ImGuiTableColumnFlags_WidthFixed, 200);
            ImGui::TableSetupColumn("Khoa", ImGuiTableColumnFlags_WidthFixed, 68);
            ImGui::TableSetupColumn("NV", ImGuiTableColumnFlags_WidthFixed, 46);
            ImGui::TableSetupColumn("Tong Diem", ImGuiTableColumnFlags_WidthFixed, 76);
            ImGui::TableSetupColumn("Thao Tac", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 102);

            RenderSortableTableHeadersRow(9, pagTanSV);
            if (pagTanSV.sortCol >= 1 && pagTanSV.sortCol <= 7 && filteredTSV.size() > 1) {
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
                        if (swapIt) {
                            size_t tmp = filteredTSV[a];
                            filteredTSV[a] = filteredTSV[b];
                            filteredTSV[b] = tmp;
                        }
                    }
                }
            }

            if (filteredTSV.empty()) {
                RenderCommonEmptyRow(9);
            } else {
                for (int idx = offsetTSV; idx < endTSV; ++idx) {
                    size_t realIdx = filteredTSV[idx];
                    const ThiSinh& ts = dsTS[realIdx];
                    string tenNganh = ql.layTenNganh(ts.getNganhTrungTuyen());
                    string maKhoa = ql.layMaKhoaCuaNganh(ts.getNganhTrungTuyen());

                    ImGui::TableNextRow();
                    char rId[32]; sprintf(rId, "##row_tsv_%d", idx + 1); RenderRowHover(rId);

                    AlignAndRenderCenter(0, to_string(idx + 1));
                    AlignAndRenderCenter(1, ts.getMaSinhVien(), ImVec4(1.0f, 0.85f, 0.2f, 1.0f));
                    AlignAndRenderTextLeft(2, ts.getHoTen());
                    AlignAndRenderCenter(3, ts.getLopSinhHoat(), ImVec4(0.35f, 0.85f, 1.0f, 1.0f));
                    AlignAndRenderTextLeft(4, tenNganh);
                    AlignAndRenderCenter(5, maKhoa);
                    AlignAndRenderCenter(6, "NV" + to_string(ts.getNguyenVongTrungTuyen()), ImVec4(0.2f, 0.95f, 0.4f, 1.0f));
                    char bDiem[32]; sprintf(bDiem, "%.2f", ts.tinhTongDiem());
                    AlignAndRenderCenter(7, bDiem, ImVec4(1.0f, 0.9f, 0.3f, 1.0f));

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

        // 2.5. THANH PHAN TRANG
        RenderCommonPaginationBar("pagTanSV", pagTanSV);
    }
    ImGui::EndChild();
}
