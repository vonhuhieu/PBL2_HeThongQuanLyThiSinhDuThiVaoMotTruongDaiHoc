#include "frontend/components/dungchung/CommonTable.h"
#include "frontend/components/dungchung/FormControls.h"
#include <windows.h>
#include <shellapi.h>
#include <cstdio>
#include <string>
using namespace std;

// ------------------------------------------------------------------------------
void AlignAndRenderCenter(int colIdx, const string& text, const ImVec4& color, float minH) {
    ImGui::TableSetColumnIndex(colIdx);
    float availW = ImGui::GetContentRegionAvail().x;
    float textW = ImGui::CalcTextSize(text.c_str()).x;
    float textH = ImGui::GetTextLineHeight();

    float padY = (minH - textH) * 0.5f;
    if (padY > 0.0f) {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + padY);
    }
    if (availW > textW) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availW - textW) * 0.5f);
    }
    ImGui::TextColored(color, "%s", text.c_str());
}

void AlignAndRenderCenter(const string& text, const ImVec4& color, float minH) {
    float availW = ImGui::GetContentRegionAvail().x;
    float textW = ImGui::CalcTextSize(text.c_str()).x;
    float textH = ImGui::GetTextLineHeight();

    float padY = (minH - textH) * 0.5f;
    if (padY > 0.0f) {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + padY);
    }
    if (availW > textW) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availW - textW) * 0.5f);
    }
    ImGui::TextColored(color, "%s", text.c_str());
}

void AlignAndRenderTextLeft(int colIdx, const string& text, const ImVec4& color, float minH) {
    ImGui::TableSetColumnIndex(colIdx);
    float availW = ImGui::GetContentRegionAvail().x;
    float wrapW = (availW > 20.0f) ? availW : 120.0f;
    ImVec2 textSize = ImGui::CalcTextSize(text.c_str(), nullptr, false, wrapW);

    float padY = (minH - textSize.y) * 0.5f;
    if (padY > 0.0f) {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + padY);
    }
    if (textSize.y <= ImGui::GetTextLineHeight() * 1.35f) {
        ImGui::TextColored(color, "%s", text.c_str());
    } else {
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrapW);
        ImGui::TextColored(color, "%s", text.c_str());
        ImGui::PopTextWrapPos();
    }
}

void AlignAndRenderTextLeft(const string& text, const ImVec4& color, float minH) {
    float availW = ImGui::GetContentRegionAvail().x;
    float wrapW = (availW > 20.0f) ? availW : 120.0f;
    ImVec2 textSize = ImGui::CalcTextSize(text.c_str(), nullptr, false, wrapW);

    float padY = (minH - textSize.y) * 0.5f;
    if (padY > 0.0f) {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + padY);
    }
    if (textSize.y <= ImGui::GetTextLineHeight() * 1.35f) {
        ImGui::TextColored(color, "%s", text.c_str());
    } else {
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrapW);
        ImGui::TextColored(color, "%s", text.c_str());
        ImGui::PopTextWrapPos();
    }
}

void AlignAndRenderTextRight(int colIdx, const string& text, const ImVec4& color, float minH) {
    ImGui::TableSetColumnIndex(colIdx);
    float availW = ImGui::GetContentRegionAvail().x;
    float wrapW = (availW > 20.0f) ? availW : 120.0f;
    ImVec2 textSize = ImGui::CalcTextSize(text.c_str(), nullptr, false, wrapW);

    float padY = (minH - textSize.y) * 0.5f;
    if (padY > 0.0f) {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + padY);
    }
    if (textSize.y <= ImGui::GetTextLineHeight() * 1.35f) {
        if (availW > textSize.x) {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availW - textSize.x));
        }
        ImGui::TextColored(color, "%s", text.c_str());
    } else {
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrapW);
        ImGui::TextColored(color, "%s", text.c_str());
        ImGui::PopTextWrapPos();
    }
}

void RenderCommonActionToolbar(const string& screenId,
                                      const ActionToolbarConfig& cfg,
                                      bool& outAddClicked,
                                      bool& outExportClicked,
                                      bool& outImportClicked) {
    float wAdd = 125.0f;
    float wExport = 135.0f;
    float wImport = 185.0f;
    float spacing = 8.0f;
    float totalW = 0.0f;

    if (cfg.showAdd) totalW += wAdd + spacing;
    if (cfg.showExport) totalW += wExport + spacing;
    if (cfg.showImport) totalW += wImport + spacing;
    if (totalW > 0.0f) totalW -= spacing;

    float availW = ImGui::GetContentRegionAvail().x;
    if (availW > totalW) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availW - totalW));
    }

    bool isFirst = true;
    if (cfg.showAdd) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.55f, 0.34f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.24f, 0.68f, 0.42f, 1.0f));
        if (ImGui::Button((cfg.addLabel + "##" + screenId).c_str(), ImVec2(wAdd, 28))) {
            outAddClicked = true;
        }
        ImGui::PopStyleColor(2);
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", cfg.addTooltip.c_str());
        isFirst = false;
    }
    if (cfg.showExport) {
        if (!isFirst) ImGui::SameLine(0, spacing);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.50f, 0.75f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.28f, 0.62f, 0.88f, 1.0f));
        if (ImGui::Button((cfg.exportLabel + "##" + screenId).c_str(), ImVec2(wExport, 28))) {
            outExportClicked = true;
        }
        ImGui::PopStyleColor(2);
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", cfg.exportTooltip.c_str());
        isFirst = false;
    }
    if (cfg.showImport) {
        if (!isFirst) ImGui::SameLine(0, spacing);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.35f, 0.15f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.60f, 0.45f, 0.18f, 1.0f));
        if (ImGui::Button((cfg.importLabel + "##" + screenId).c_str(), ImVec2(wImport, 28))) {
            outImportClicked = true;
        }
        ImGui::PopStyleColor(2);
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", cfg.importTooltip.c_str());
    }
}

void RenderCommonActionCell(const string& rowKey,
                                   bool& outViewClicked,
                                   bool& outEditClicked,
                                   bool& outDeleteClicked,
                                   bool enableView,
                                   bool enableEdit,
                                   bool enableDelete,
                                   const char* viewTip,
                                   const char* editTip,
                                   const char* delTip,
                                   float minH) {
    float availW = ImGui::GetContentRegionAvail().x;
    float contentW = (enableView ? 26.0f : 0.0f) + (enableEdit ? 26.0f : 0.0f) + (enableDelete ? 26.0f : 0.0f);
    int count = (enableView ? 1 : 0) + (enableEdit ? 1 : 0) + (enableDelete ? 1 : 0);
    if (count > 1) contentW += (count - 1) * 4.0f;

    if (availW > contentW) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availW - contentW) * 0.5f);
    }
    float padY = (minH - 22.0f) * 0.5f;
    if (padY > 0.0f) {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + padY);
    }

    bool isFirst = true;
    if (enableView) {
        if (RenderIconButtonView(("##btnV_" + rowKey).c_str(), ImVec2(26, 22), viewTip)) {
            outViewClicked = true;
        }
        isFirst = false;
    }
    if (enableEdit) {
        if (!isFirst) ImGui::SameLine(0, 4);
        if (RenderIconButtonEdit(("##btnE_" + rowKey).c_str(), ImVec2(26, 22), editTip)) {
            outEditClicked = true;
        }
        isFirst = false;
    }
    if (enableDelete) {
        if (!isFirst) ImGui::SameLine(0, 4);
        if (RenderIconButtonDelete(("##btnD_" + rowKey).c_str(), ImVec2(26, 22), delTip)) {
            outDeleteClicked = true;
        }
    }
}

void RenderCommonEmptyRow(int colSpan, const char* msg) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    float availW = ImGui::GetWindowWidth() - 50.0f;
    float textW = ImGui::CalcTextSize(msg).x;
    if (availW > textW) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availW - textW) * 0.5f);
    }
    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "%s", msg);
}

void RenderCommonPaginationBar(const string& barId, PaginationState& state, bool showPagination) {
    if (!showPagination) return;
    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.11f, 0.14f, 0.19f, 0.95f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 4.0f);
    ImGui::BeginChild(("PaginationBar_" + barId).c_str(), ImVec2(0, 36), false, ImGuiWindowFlags_NoScrollbar);
    {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5.0f);
        ImGui::TextColored(ImVec4(0.65f, 0.75f, 0.85f, 1.0f), "So dong/trang:");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100);
        static const char* PAGE_SIZE_LABELS[] = { "10 / trang", "25 / trang", "50 / trang", "100 / trang" };
        if (ImGui::Combo(("##pSize_" + barId).c_str(), &state.pageSizeIndex, PAGE_SIZE_LABELS, 4)) {
            state.updateTotal(state.totalRecords);
        }

        ImGui::SameLine(0, 15);
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "|  %s", state.getRangeDisplay().c_str());

        // Phía phải: 5 nút điều hướng phân trang
        float navW = 280.0f;
        float availW = ImGui::GetContentRegionAvail().x;
        if (availW > navW) {
            ImGui::SameLine(ImGui::GetWindowWidth() - navW - 20.0f);
        }

        bool disablePrev = (state.currentPage <= 1);
        bool disableNext = (state.currentPage >= state.totalPages);

        if (disablePrev) ImGui::BeginDisabled();
        if (ImGui::Button(("|<<##first_" + barId).c_str(), ImVec2(32, 24))) {
            state.currentPage = 1;
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Ve trang dau tien (Trang 1)");
        ImGui::SameLine(0, 4);
        if (ImGui::Button(("<##prev_" + barId).c_str(), ImVec2(32, 24))) {
            state.currentPage--;
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Trang truoc");
        if (disablePrev) ImGui::EndDisabled();

        ImGui::SameLine(0, 4);
        char pageLabel[32];
        sprintf(pageLabel, "Trang %d/%d##%s", state.currentPage, state.totalPages, barId.c_str());
        if (ImGui::Button(pageLabel, ImVec2(100, 24))) {
            state.targetJumpPage = state.currentPage;
            ImGui::OpenPopup(("JumpPagePopup_" + barId).c_str());
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Click de nhap so trang muon chuyen toi");

        if (ImGui::BeginPopup(("JumpPagePopup_" + barId).c_str())) {
            ImGui::Text("Chuyen toi trang (1 - %d):", state.totalPages);
            ImGui::SetNextItemWidth(120);
            ImGui::InputInt(("##jumpVal_" + barId).c_str(), &state.targetJumpPage);
            if (state.targetJumpPage < 1) state.targetJumpPage = 1;
            if (state.targetJumpPage > state.totalPages) state.targetJumpPage = state.totalPages;
            ImGui::SameLine();
            if (ImGui::Button("Den")) {
                state.currentPage = state.targetJumpPage;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        ImGui::SameLine(0, 4);
        if (disableNext) ImGui::BeginDisabled();
        if (ImGui::Button((">##next_" + barId).c_str(), ImVec2(32, 24))) {
            state.currentPage++;
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Trang tiep theo");
        ImGui::SameLine(0, 4);
        if (ImGui::Button((">>|##last_" + barId).c_str(), ImVec2(32, 24))) {
            state.currentPage = state.totalPages;
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Den trang cuoi cung");
        if (disableNext) ImGui::EndDisabled();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

float CalcAvailHeight(float reserveBottom) {
    float h = ImGui::GetContentRegionAvail().y - reserveBottom;
    return (h < SidebarUI::MIN_TABLE_HEIGHT) ? SidebarUI::MIN_TABLE_HEIGHT : h;
}

void OpenFileInDefaultApp(const string& filePath) {
    ShellExecuteA(NULL, "open", filePath.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

bool RenderSortableTableHeadersRow(int colCount,
                                   int& activeSortCol,
                                   bool& sortAsc,
                                   int firstSortableCol,
                                   int lastSortableCol) {
    if (lastSortableCol < 0) lastSortableCol = colCount - 2;
    bool sortChanged = false;

    ImGui::TableNextRow(ImGuiTableRowFlags_Headers);
    for (int col = 0; col < colCount; ++col) {
        if (!ImGui::TableSetColumnIndex(col)) continue;
        const char* colName = ImGui::TableGetColumnName(col);
        if (!colName) colName = "";
        ImGui::TableHeader(colName);

        if (col >= firstSortableCol && col <= lastSortableCol) {
            if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) {
                if (activeSortCol == col) {
                    sortAsc = !sortAsc;
                } else {
                    activeSortCol = col;
                    sortAsc = true;
                }
                sortChanged = true;
            }

            ImVec2 rMin = ImGui::GetItemRectMin();
            ImVec2 rMax = ImGui::GetItemRectMax();
            ImDrawList* drawList = ImGui::GetWindowDrawList();
            float arrowX = rMax.x - 12.0f;
            float centerY = (rMin.y + rMax.y) * 0.5f;

            if (activeSortCol == col) {
                ImU32 activeColor = ImGui::GetColorU32(ImVec4(1.0f, 0.85f, 0.35f, 1.0f));
                if (sortAsc) {
                    drawList->AddTriangleFilled(ImVec2(arrowX, centerY - 4.0f),
                                                ImVec2(arrowX - 4.0f, centerY + 2.0f),
                                                ImVec2(arrowX + 4.0f, centerY + 2.0f), activeColor);
                } else {
                    drawList->AddTriangleFilled(ImVec2(arrowX, centerY + 4.0f),
                                                ImVec2(arrowX - 4.0f, centerY - 2.0f),
                                                ImVec2(arrowX + 4.0f, centerY - 2.0f), activeColor);
                }
            } else {
                ImU32 neutralColor = ImGui::GetColorU32(ImVec4(0.50f, 0.60f, 0.72f, 0.60f));
                drawList->AddTriangleFilled(ImVec2(arrowX, centerY - 4.0f),
                                            ImVec2(arrowX - 3.5f, centerY - 0.5f),
                                            ImVec2(arrowX + 3.5f, centerY - 0.5f), neutralColor);
                drawList->AddTriangleFilled(ImVec2(arrowX, centerY + 4.0f),
                                            ImVec2(arrowX - 3.5f, centerY + 0.5f),
                                            ImVec2(arrowX + 3.5f, centerY + 0.5f), neutralColor);
            }
        }
    }
    return sortChanged;
}

