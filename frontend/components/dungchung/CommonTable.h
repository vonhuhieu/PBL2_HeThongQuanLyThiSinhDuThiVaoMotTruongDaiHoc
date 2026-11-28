#ifndef GUI_COMMON_TABLE_H
#define GUI_COMMON_TABLE_H

#include <string>
#include "imgui.h"
#include "backend/config/Constants.h"
#include "frontend/components/dungchung/TableState.h"

void AlignAndRenderCenter(int colIdx, const std::string& text, const ImVec4& color = ImVec4(0.88f, 0.90f, 0.94f, 1.0f), float minH = 26.0f);
void AlignAndRenderCenter(const std::string& text, const ImVec4& color = ImVec4(0.88f, 0.90f, 0.94f, 1.0f), float minH = 26.0f);
void AlignAndRenderTextLeft(int colIdx, const std::string& text, const ImVec4& color = ImVec4(0.88f, 0.90f, 0.94f, 1.0f), float minH = 26.0f);
void AlignAndRenderTextLeft(const std::string& text, const ImVec4& color = ImVec4(0.88f, 0.90f, 0.94f, 1.0f), float minH = 26.0f);
void AlignAndRenderTextRight(int colIdx, const std::string& text, const ImVec4& color = ImVec4(0.88f, 0.90f, 0.94f, 1.0f), float minH = 26.0f);

void RenderCommonActionToolbar(const std::string& screenId,
                               const ActionToolbarConfig& cfg,
                               bool& outAddClicked,
                               bool& outExportClicked,
                               bool& outImportClicked);

void RenderCommonActionCell(const std::string& rowKey,
                            bool& outViewClicked,
                            bool& outEditClicked,
                            bool& outDeleteClicked,
                            bool enableView = true,
                            bool enableEdit = true,
                            bool enableDelete = true,
                            const char* viewTip = nullptr,
                            const char* editTip = nullptr,
                            const char* delTip = nullptr,
                            float minH = 26.0f);

void RenderCommonEmptyRow(int colSpan, const char* msg = "Khong tim thay du lieu phu hop!");
void RenderCommonPaginationBar(const std::string& barId, PaginationState& state, bool showPagination = true);
float CalcAvailHeight(float reserveBottom = SidebarUI::PAGINATION_RESERVE_H);
void OpenFileInDefaultApp(const std::string& filePath);

// Cờ chuẩn cho mọi bảng dữ liệu (Kéo thả Resize + Cuộn ngang/dọc; Sort tự quản lý qua RenderSortableTableHeadersRow để không bị trùng mũi tên trắng của ImGui)
inline ImGuiTableFlags GetCommonTableFlags() {
    return ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
           ImGuiTableFlags_ScrollY | ImGuiTableFlags_ScrollX |
           ImGuiTableFlags_Resizable;
}

// Vẽ Thead thống nhất cho mọi bảng sortable:
// - Mặc định luôn hiển thị mũi tên kép 2 chiều mờ (▲/▼) ở mọi cột trong [firstSortableCol, lastSortableCol]
// - Cột đang active chỉ hiển thị DUY NHẤT 1 mũi tên vàng sáng (▲ ASC / ▼ DESC), không trùng mũi tên trắng của ImGui
// - Trả về true nếu người dùng vừa click đổi cột/chiều sắp xếp
bool RenderSortableTableHeadersRow(int colCount,
                                   int& activeSortCol,
                                   bool& sortAsc,
                                   int firstSortableCol = 1,
                                   int lastSortableCol = -1);

// Overload tiện lợi gắn trực tiếp vào PaginationState (tự reset về trang 1 khi đổi sort)
inline bool RenderSortableTableHeadersRow(int colCount,
                                          PaginationState& pag,
                                          int firstSortableCol = 1,
                                          int lastSortableCol = -1) {
    if (RenderSortableTableHeadersRow(colCount, pag.sortCol, pag.sortAsc, firstSortableCol, lastSortableCol)) {
        pag.currentPage = 1;
        return true;
    }
    return false;
}

#endif // GUI_COMMON_TABLE_H
