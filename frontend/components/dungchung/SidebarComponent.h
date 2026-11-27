#ifndef GUI_SIDEBAR_COMPONENT_H
#define GUI_SIDEBAR_COMPONENT_H

enum PageId {
    PAGE_HOSO_THISINH = 0,
    PAGE_XETTUYEN_DIEMCHUAN,
    PAGE_XETTUYEN_TANSV,
    PAGE_XETTUYEN_THUKHOA,
    PAGE_DM_KHOA,
    PAGE_DM_NGANH,
    PAGE_DM_TINHTHANH,
    PAGE_DM_GIOITINH,
    PAGE_DM_CAUHINH
};

bool RenderHamburgerButton(const char* id, bool collapsed);
void RenderSidebarGroupHeader(const char* title, bool collapsed);
void RenderSidebarItem(const char* badge, const char* label, PageId id, PageId& activePage, bool collapsed);
void RenderSidebar(PageId& activePage, bool& collapsed);

#endif // GUI_SIDEBAR_COMPONENT_H
