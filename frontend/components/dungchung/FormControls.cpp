#include "frontend/components/dungchung/FormControls.h"
#include "backend/common/Utils.h"
#include <ctime>
#include <cstdio>
#include <cstring>
#include <string>
using namespace std;

// Searchable Combobox chọn Tỉnh / Thành phố từ danh mục hệ thống
bool RenderSearchableComboTinhThanh(const char* comboId, const Vector<TinhThanh>& ds, string& selectedMa) {
    static char filterBuf[64] = "";
    bool changed = false;

    string currentLabel = "Chon tinh / thanh pho...";
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].ma == selectedMa) {
            currentLabel = ds[i].ten;
            break;
        }
    }

    ImGui::SetNextItemWidth(-1);
    ImGui::SetNextWindowSizeConstraints(ImVec2(480.0f, 100.0f), ImVec2(650.0f, 350.0f));
    if (ImGui::BeginCombo(comboId, currentLabel.c_str())) {
        if (ImGui::IsWindowAppearing()) {
            filterBuf[0] = '\0';
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##filterTinh", "Tim kiem tinh / thanh pho...", filterBuf, sizeof(filterBuf));
        ImGui::Separator();

        string query = Utils::toLower(Utils::trim(filterBuf));
        int matchCount = 0;

        for (size_t i = 0; i < ds.size(); ++i) {
            string itemName = Utils::toLower(ds[i].ten);
            string itemMa   = Utils::toLower(ds[i].ma);
            if (query.empty() || itemName.find(query) != string::npos || itemMa.find(query) != string::npos) {
                matchCount++;
                bool isSelected = (selectedMa == ds[i].ma);
                string displayLabel = ds[i].ten;
                if (ImGui::Selectable(displayLabel.c_str(), isSelected)) {
                    selectedMa = ds[i].ma;
                    changed = true;
                    ImGui::CloseCurrentPopup();
                }
                if (isSelected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
        }

        if (matchCount == 0) {
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "  (Khong tim thay tinh/thanh)");
        }

        ImGui::EndCombo();
    }
    return changed;
}

// Combobox chọn Giới tính từ danh mục hệ thống
bool RenderComboGioiTinh(const char* comboId, const Vector<GioiTinh>& ds, string& selectedMa) {
    bool changed = false;
    string currentLabel = "Chon gioi tinh...";
    for (size_t i = 0; i < ds.size(); ++i) {
        if (Utils::toUpper(ds[i].ma) == Utils::toUpper(selectedMa)) {
            currentLabel = ds[i].ten;
            break;
        }
    }

    ImGui::SetNextItemWidth(-1);
    ImGui::SetNextWindowSizeConstraints(ImVec2(480.0f, 100.0f), ImVec2(650.0f, 350.0f));
    if (ImGui::BeginCombo(comboId, currentLabel.c_str())) {
        for (size_t i = 0; i < ds.size(); ++i) {
            bool isSelected = (Utils::toUpper(selectedMa) == Utils::toUpper(ds[i].ma));
            string displayLabel = ds[i].ten;
            if (ImGui::Selectable(displayLabel.c_str(), isSelected)) {
                selectedMa = ds[i].ma;
                changed = true;
                ImGui::CloseCurrentPopup();
            }
            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
    return changed;
}

// Combobox chọn Ngành tuyển sinh DUT từ Danh mục ngành (hỗ trợ loại trừ/vô hiệu hóa các ngành đã chọn ở NV khác)
bool RenderComboNganh(const char* comboId, const Vector<DanhMucNganh>& dsNganh, string& selectedMaNganh,
                             const string& exclude1, const string& exclude2) {
    bool changed = false;
    string currentLabel = "(Chua chon / Bo trong)";
    for (size_t i = 0; i < dsNganh.size(); ++i) {
        if (dsNganh[i].maNganh == selectedMaNganh) {
            currentLabel = dsNganh[i].tenNganh;
            break;
        }
    }

    ImGui::SetNextItemWidth(-1);
    ImGui::SetNextWindowSizeConstraints(ImVec2(480.0f, 100.0f), ImVec2(650.0f, 350.0f));
    if (ImGui::BeginCombo(comboId, currentLabel.c_str())) {
        if (ImGui::Selectable("(Bo trong / Khong dang ky)", selectedMaNganh.empty())) {
            selectedMaNganh = "";
            changed = true;
        }
        for (size_t i = 0; i < dsNganh.size(); ++i) {
            const string& ma = dsNganh[i].maNganh;
            bool isSelected = (!selectedMaNganh.empty() && selectedMaNganh == ma);
            bool isExcluded = (!exclude1.empty() && ma == exclude1) || (!exclude2.empty() && ma == exclude2);

            if (isExcluded) {
                string lblDisabled = dsNganh[i].tenNganh + " (Da chon o NV khac)##" + ma;
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.5f, 0.5f, 0.6f));
                ImGui::Selectable(lblDisabled.c_str(), false, ImGuiSelectableFlags_Disabled);
                ImGui::PopStyleColor();
            } else {
                string lbl = dsNganh[i].tenNganh + "##" + ma;
                if (ImGui::Selectable(lbl.c_str(), isSelected)) {
                    selectedMaNganh = ma;
                    changed = true;
                }
                if (isSelected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
        }
        ImGui::EndCombo();
    }
    return changed;
}

// Bổ sung hiệu ứng Hover nổi bật vào từng hàng cho toàn bộ các bảng trong ứng dụng
void RenderRowHover(const char* rowId, bool isSelected) {
    ImGui::Selectable(rowId, isSelected, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowItemOverlap, ImVec2(0, 0));
    ImGui::SameLine();
}

// ------------------------------------------------------------------------------
// CÁC HÀM RENDER ICON BUTTONS VECTOR CHO CỘT THAO TÁC (XEM, SỬA, XÓA)
// Độc lập hoàn toàn với font chữ, vẽ trực tiếp bằng ImDrawList sắc nét ở mọi độ phân giải
// ------------------------------------------------------------------------------
bool RenderIconButtonView(const char* id, ImVec2 size, const char* tooltip) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.50f, 0.44f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.20f, 0.65f, 0.55f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.10f, 0.40f, 0.35f, 1.0f));
    bool clicked = ImGui::Button(id, size);
    ImGui::PopStyleColor(3);

    // Vẽ icon con mắt vector cách điệu lên button
    ImVec2 bMin = ImGui::GetItemRectMin();
    ImVec2 bMax = ImGui::GetItemRectMax();
    ImVec2 center = ImVec2((bMin.x + bMax.x) * 0.5f, (bMin.y + bMax.y) * 0.5f);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 iconColor = ImGui::GetColorU32(ImVec4(0.95f, 0.98f, 1.0f, 1.0f));

    float rX = 6.5f;
    float rY = 4.0f;
    // Đường cong mí mắt trên
    dl->AddBezierQuadratic(ImVec2(center.x - rX, center.y), ImVec2(center.x, center.y - rY * 1.4f), ImVec2(center.x + rX, center.y), iconColor, 1.5f);
    // Đường cong mí mắt dưới
    dl->AddBezierQuadratic(ImVec2(center.x - rX, center.y), ImVec2(center.x, center.y + rY * 1.4f), ImVec2(center.x + rX, center.y), iconColor, 1.5f);
    // Tròng mắt ở giữa
    dl->AddCircleFilled(center, 2.0f, iconColor);

    if (ImGui::IsItemHovered() && tooltip) {
        ImGui::SetTooltip("%s", tooltip);
    }
    return clicked;
}

bool RenderIconButtonEdit(const char* id, ImVec2 size, const char* tooltip) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.45f, 0.80f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.25f, 0.55f, 0.92f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.12f, 0.35f, 0.70f, 1.0f));
    bool clicked = ImGui::Button(id, size);
    ImGui::PopStyleColor(3);

    // Vẽ icon chiếc bút chì vector nghiêng 45 độ
    ImVec2 bMin = ImGui::GetItemRectMin();
    ImVec2 bMax = ImGui::GetItemRectMax();
    ImVec2 center = ImVec2((bMin.x + bMax.x) * 0.5f, (bMin.y + bMax.y) * 0.5f);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 iconColor = ImGui::GetColorU32(ImVec4(0.95f, 0.98f, 1.0f, 1.0f));

    // Thân bút chì
    dl->AddLine(ImVec2(center.x - 3.5f, center.y + 3.5f), ImVec2(center.x + 4.0f, center.y - 4.0f), iconColor, 2.2f);
    // Ngòi bút chì
    dl->AddTriangleFilled(ImVec2(center.x - 3.5f, center.y + 3.5f),
                          ImVec2(center.x - 6.5f, center.y + 5.0f),
                          ImVec2(center.x - 4.5f, center.y + 6.5f), iconColor);
    // Đuôi tẩy
    dl->AddCircleFilled(ImVec2(center.x + 4.2f, center.y - 4.2f), 1.6f, iconColor);

    if (ImGui::IsItemHovered() && tooltip) {
        ImGui::SetTooltip("%s", tooltip);
    }
    return clicked;
}

bool RenderIconButtonDelete(const char* id, ImVec2 size, const char* tooltip) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.25f, 0.25f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.88f, 0.32f, 0.32f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.60f, 0.18f, 0.18f, 1.0f));
    bool clicked = ImGui::Button(id, size);
    ImGui::PopStyleColor(3);

    // Vẽ icon thùng rác vector
    ImVec2 bMin = ImGui::GetItemRectMin();
    ImVec2 bMax = ImGui::GetItemRectMax();
    ImVec2 center = ImVec2((bMin.x + bMax.x) * 0.5f, (bMin.y + bMax.y) * 0.5f);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 iconColor = ImGui::GetColorU32(ImVec4(0.95f, 0.98f, 1.0f, 1.0f));

    // Nắp thùng rác
    dl->AddLine(ImVec2(center.x - 5.0f, center.y - 3.5f), ImVec2(center.x + 5.0f, center.y - 3.5f), iconColor, 1.4f);
    // Quai nắp
    dl->AddLine(ImVec2(center.x - 2.0f, center.y - 5.5f), ImVec2(center.x + 2.0f, center.y - 5.5f), iconColor, 1.4f);
    // Thân thùng rác (hình thang nhỏ dần xuống đáy)
    dl->AddLine(ImVec2(center.x - 4.0f, center.y - 2.0f), ImVec2(center.x - 3.0f, center.y + 5.5f), iconColor, 1.4f);
    dl->AddLine(ImVec2(center.x + 4.0f, center.y - 2.0f), ImVec2(center.x + 3.0f, center.y + 5.5f), iconColor, 1.4f);
    dl->AddLine(ImVec2(center.x - 3.0f, center.y + 5.5f), ImVec2(center.x + 3.0f, center.y + 5.5f), iconColor, 1.4f);
    // Nan thùng
    dl->AddLine(ImVec2(center.x - 1.2f, center.y - 1.0f), ImVec2(center.x - 1.0f, center.y + 4.0f), iconColor, 1.0f);
    dl->AddLine(ImVec2(center.x + 1.2f, center.y - 1.0f), ImVec2(center.x + 1.0f, center.y + 4.0f), iconColor, 1.0f);

    if (ImGui::IsItemHovered() && tooltip) {
        ImGui::SetTooltip("%s", tooltip);
    }
    return clicked;
}

// ------------------------------------------------------------------------------

int getDaysInMonth(int m, int y) {
    if (m == 2) {
        bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        return leap ? 29 : 28;
    }
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

int getFirstDayOfWeek(int m, int y) {
    struct tm t = {};
    t.tm_mday = 1;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    mktime(&t);
    return (t.tm_wday + 6) % 7; // 0 = Mon, ..., 6 = Sun
}

void getCurrentSystemDate(int& d, int& m, int& y) {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    if (t) {
        d = t->tm_mday;
        m = t->tm_mon + 1;
        y = t->tm_year + 1900;
    } else {
        d = 1; m = 1; y = 2005;
    }
}

// DatePicker Calendar Modal
bool RenderDatePickerCalendar(const char* btnLabel, const char* popupId, int& d, int& m, int& y) {
    bool selected = false;
    if (ImGui::Button(btnLabel, ImVec2(90, 24))) {
        ImGui::OpenPopup(popupId);
    }
    if (ImGui::BeginPopup(popupId)) {
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CHON NGAY SINH:");
        ImGui::Separator();

        if (ImGui::Button("<##prevY")) { y--; }
        ImGui::SameLine();
        ImGui::Text("%d", y);
        ImGui::SameLine();
        if (ImGui::Button(">##nextY")) { y++; }

        ImGui::SameLine(130);
        if (ImGui::Button("<##prevM")) { m--; if (m < 1) { m = 12; y--; } }
        ImGui::SameLine();
        ImGui::Text("Thang %02d", m);
        ImGui::SameLine();
        if (ImGui::Button(">##nextM")) { m++; if (m > 12) { m = 1; y++; } }

        ImGui::Separator();

        const char* daysHeader[] = { "T2", "T3", "T4", "T5", "T6", "T7", "CN" };
        for (int i = 0; i < 7; ++i) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "%s", daysHeader[i]);
            if (i < 6) ImGui::SameLine(0.0f, 14.0f);
        }
        ImGui::Separator();

        int firstDay = getFirstDayOfWeek(m, y);
        int totalDays = getDaysInMonth(m, y);

        for (int i = 0; i < firstDay; ++i) {
            ImGui::Text("  ");
            ImGui::SameLine(0.0f, 18.0f);
        }

        for (int day = 1; day <= totalDays; ++day) {
            char dayStr[8];
            sprintf(dayStr, "%02d", day);
            bool isCurrent = (day == d);

            if (isCurrent) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.9f, 1.0f));
            }

            if (ImGui::SmallButton(dayStr)) {
                d = day;
                selected = true;
                ImGui::CloseCurrentPopup();
            }

            if (isCurrent) {
                ImGui::PopStyleColor();
            }

            int curCol = (firstDay + day - 1) % 7;
            if (curCol < 6 && day < totalDays) {
                ImGui::SameLine(0.0f, 10.0f);
            }
        }

        ImGui::Separator();
        if (ImGui::Button("Hom nay", ImVec2(80, 22))) {
            getCurrentSystemDate(d, m, y);
            selected = true;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Dong", ImVec2(60, 22))) {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
    return selected;
}

bool RenderYearPickerButton(const char* popupId, int& selectedYear, int currentSystemYear, bool allowAll) {
    bool changed = false;
    string yearBtnLabel = (selectedYear == 0) ? "Tat ca" : to_string(selectedYear);
    if (ImGui::Button((yearBtnLabel + "##btn_" + popupId).c_str(), ImVec2(95, 24))) {
        ImGui::OpenPopup(popupId);
    }
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Chon nam tuyen sinh (Khoa hoc)");
    }

    if (ImGui::BeginPopup(popupId)) {
        static int yearBase = 2021;
        if (ImGui::ArrowButton((string("##yPrev_") + popupId).c_str(), ImGuiDir_Left)) {
            yearBase -= 6;
        }
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1.0f, 0.9f, 0.4f, 1.0f), "  %d - %d  ", yearBase, yearBase + 5);
        ImGui::SameLine();
        if (ImGui::ArrowButton((string("##yNext_") + popupId).c_str(), ImGuiDir_Right)) {
            yearBase += 6;
        }

        if (allowAll) {
            ImGui::Spacing();
            bool isAllYears = (selectedYear == 0);
            if (isAllYears) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.55f, 0.35f, 1.0f));
            if (ImGui::Button((string("Tat Ca Cac Nam##all_") + popupId).c_str(), ImVec2(170, 26))) {
                selectedYear = 0;
                changed = true;
                ImGui::CloseCurrentPopup();
            }
            if (isAllYears) ImGui::PopStyleColor();
        }

        ImGui::Spacing();
        for (int y = yearBase; y < yearBase + 6; ++y) {
            if ((y - yearBase) % 2 != 0) ImGui::SameLine();

            bool isSelected = (selectedYear == y);
            bool isCurrentSystemYear = (y == currentSystemYear);

            if (isSelected) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.50f, 0.80f, 1.0f));
            } else if (isCurrentSystemYear) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.36f, 0.48f, 1.0f));
            }

            char yBtnId[64];
            sprintf(yBtnId, "%d##%s_%d", y, popupId, y);
            if (ImGui::Button(yBtnId, ImVec2(80, 28))) {
                selectedYear = y;
                changed = true;
                ImGui::CloseCurrentPopup();
            }

            if (isSelected || isCurrentSystemYear) {
                ImGui::PopStyleColor();
            }
        }

        ImGui::Spacing();
        ImGui::Separator();
        if (ImGui::Button((string("Dong##close_") + popupId).c_str(), ImVec2(170, 24))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    return changed;
}

