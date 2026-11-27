#include "frontend/components/dungchung/SidebarComponent.h"
#include "backend/config/Constants.h"
#include "imgui.h"
#include <cstdio>
using namespace std;

bool RenderHamburgerButton(const char* id, bool collapsed) {
    ImVec2 size(32.0f, 28.0f);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(SidebarUI::BADGE_BG_R, SidebarUI::BADGE_BG_G, SidebarUI::BADGE_BG_B, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(SidebarUI::ACTIVE_BG_R, SidebarUI::ACTIVE_BG_G, SidebarUI::ACTIVE_BG_B, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(SidebarUI::ACCENT_R, SidebarUI::ACCENT_G, SidebarUI::ACCENT_B, 0.9f));
    bool clicked = ImGui::Button(id, size);
    ImGui::PopStyleColor(3);

    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImVec2 c((pMin.x + pMax.x) * 0.5f, (pMin.y + pMax.y) * 0.5f);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 lineCol = ImGui::GetColorU32(ImVec4(0.95f, 0.97f, 1.0f, 1.0f));
    float hw = 7.5f;
    dl->AddLine(ImVec2(c.x - hw, c.y - 5.0f), ImVec2(c.x + hw, c.y - 5.0f), lineCol, 2.0f);
    dl->AddLine(ImVec2(c.x - hw, c.y),        ImVec2(c.x + hw, c.y),        lineCol, 2.0f);
    dl->AddLine(ImVec2(c.x - hw, c.y + 5.0f), ImVec2(c.x + hw, c.y + 5.0f), lineCol, 2.0f);

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip(collapsed ? "Mo rong thanh dieu huong" : "Thu gon thanh dieu huong");
    }
    return clicked;
}

void RenderSidebarGroupHeader(const char* title, bool collapsed) {
    ImGui::Spacing();
    if (collapsed) {
        ImGui::Separator();
        ImGui::Spacing();
    } else {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(SidebarUI::GROUP_R, SidebarUI::GROUP_G, SidebarUI::GROUP_B, SidebarUI::GROUP_A));
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 6.0f);
        ImGui::TextUnformatted(title);
        ImGui::PopStyleColor();
        ImGui::Spacing();
    }
}

void RenderSidebarItem(const char* badge, const char* label, PageId id, PageId& activePage, bool collapsed) {
    bool isActive = (activePage == id);
    float fullW = ImGui::GetContentRegionAvail().x;
    if (fullW < 36.0f) fullW = 36.0f;

    char btnId[64];
    sprintf(btnId, "##sb_item_%d", (int)id);
    if (ImGui::InvisibleButton(btnId, ImVec2(fullW, SidebarUI::ITEM_HEIGHT))) {
        activePage = id;
    }
    bool hovered = ImGui::IsItemHovered();

    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    if (isActive) {
        dl->AddRectFilled(pMin, pMax,
            ImGui::GetColorU32(ImVec4(SidebarUI::ACTIVE_BG_R, SidebarUI::ACTIVE_BG_G, SidebarUI::ACTIVE_BG_B, SidebarUI::ACTIVE_BG_A)), 5.0f);
        dl->AddRectFilled(pMin, ImVec2(pMin.x + SidebarUI::ACCENT_BAR_WIDTH, pMax.y),
            ImGui::GetColorU32(ImVec4(SidebarUI::ACCENT_R, SidebarUI::ACCENT_G, SidebarUI::ACCENT_B, SidebarUI::ACCENT_A)), 2.0f);
    } else if (hovered) {
        dl->AddRectFilled(pMin, pMax,
            ImGui::GetColorU32(ImVec4(SidebarUI::HOVER_R, SidebarUI::HOVER_G, SidebarUI::HOVER_B, SidebarUI::HOVER_A)), 5.0f);
    }

    float badgeSz = SidebarUI::BADGE_SIZE;
    float badgeY = pMin.y + (SidebarUI::ITEM_HEIGHT - badgeSz) * 0.5f;
    float badgeX = collapsed
        ? (pMin.x + (fullW - badgeSz) * 0.5f)
        : (pMin.x + 8.0f);

    ImU32 badgeBg = isActive
        ? ImGui::GetColorU32(ImVec4(SidebarUI::ACCENT_R, SidebarUI::ACCENT_G, SidebarUI::ACCENT_B, 0.35f))
        : ImGui::GetColorU32(ImVec4(SidebarUI::BADGE_BG_R, SidebarUI::BADGE_BG_G, SidebarUI::BADGE_BG_B, SidebarUI::BADGE_BG_A));
    dl->AddRectFilled(ImVec2(badgeX, badgeY), ImVec2(badgeX + badgeSz, badgeY + badgeSz), badgeBg, 5.0f);

    ImVec2 bTextSz = ImGui::CalcTextSize(badge);
    ImU32 bTextCol = isActive
        ? ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, 1.0f))
        : ImGui::GetColorU32(ImVec4(SidebarUI::ACCENT_R, SidebarUI::ACCENT_G, SidebarUI::ACCENT_B, 1.0f));
    dl->AddText(ImVec2(badgeX + (badgeSz - bTextSz.x) * 0.5f, badgeY + (badgeSz - bTextSz.y) * 0.5f), bTextCol, badge);

    if (!collapsed) {
        ImVec2 lTextSz = ImGui::CalcTextSize(label);
        ImU32 lTextCol = isActive
            ? ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, 1.0f))
            : ImGui::GetColorU32(ImVec4(SidebarUI::TEXT_R, SidebarUI::TEXT_G, SidebarUI::TEXT_B, SidebarUI::TEXT_A));
        float textX = badgeX + badgeSz + 9.0f;
        float textY = pMin.y + (SidebarUI::ITEM_HEIGHT - lTextSz.y) * 0.5f;
        dl->AddText(ImVec2(textX, textY), lTextCol, label);
    } else if (hovered) {
        ImGui::SetTooltip("%s", label);
    }
}

void RenderSidebar(PageId& activePage, bool& collapsed) {
    float sbWidth = collapsed ? SidebarUI::WIDTH_COLLAPSED : SidebarUI::WIDTH_EXPANDED;
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(SidebarUI::BG_R, SidebarUI::BG_G, SidebarUI::BG_B, SidebarUI::BG_A));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(collapsed ? 6.0f : 8.0f, 8.0f));
    ImGui::BeginChild("LeftSidebar", ImVec2(sbWidth, 0), true, ImGuiWindowFlags_NoScrollbar);
    {
        if (collapsed) {
            float avail = ImGui::GetContentRegionAvail().x;
            if (avail > 32.0f) ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail - 32.0f) * 0.5f);
            if (RenderHamburgerButton("##sb_toggle", collapsed)) collapsed = !collapsed;
        } else {
            if (RenderHamburgerButton("##sb_toggle", collapsed)) collapsed = !collapsed;
            ImGui::SameLine();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5.0f);
            ImGui::TextColored(ImVec4(SidebarUI::ACCENT_R, SidebarUI::ACCENT_G, SidebarUI::ACCENT_B, 1.0f), "  QUAN TRI HE THONG");
        }
        ImGui::Spacing();
        ImGui::Separator();

        ImGui::BeginChild("SidebarMenuScroll", ImVec2(0, 0), false);
        {
            RenderSidebarGroupHeader("HO SO THI SINH", collapsed);
            RenderSidebarItem("HS", "Quan ly ho so thi sinh", PAGE_HOSO_THISINH, activePage, collapsed);

            RenderSidebarGroupHeader("XET TUYEN & THONG KE", collapsed);
            RenderSidebarItem("DC", "Diem chuan & Chi tieu", PAGE_XETTUYEN_DIEMCHUAN, activePage, collapsed);
            RenderSidebarItem("TS", "Tan sinh vien & Lop SH", PAGE_XETTUYEN_TANSV, activePage, collapsed);
            RenderSidebarItem("TK", "Thu khoa & Thong ke", PAGE_XETTUYEN_THUKHOA, activePage, collapsed);

            RenderSidebarGroupHeader("DANH MUC HE THONG", collapsed);
            RenderSidebarItem("KH", "Khoa dao tao", PAGE_DM_KHOA, activePage, collapsed);
            RenderSidebarItem("NG", "Danh muc nganh", PAGE_DM_NGANH, activePage, collapsed);
            RenderSidebarItem("TT", "Tinh / Thanh pho", PAGE_DM_TINHTHANH, activePage, collapsed);
            RenderSidebarItem("GT", "Gioi tinh", PAGE_DM_GIOITINH, activePage, collapsed);
            RenderSidebarItem("CH", "Tham so & Cau hinh", PAGE_DM_CAUHINH, activePage, collapsed);
        }
        ImGui::EndChild();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}
