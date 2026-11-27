#ifndef GUI_FORM_CONTROLS_H
#define GUI_FORM_CONTROLS_H

#include <string>
#include "imgui.h"
#include "backend/common/Vector.h"
#include "backend/entity/TinhThanh.h"
#include "backend/entity/GioiTinh.h"
#include "backend/entity/DanhMucNganh.h"

bool RenderSearchableComboTinhThanh(const char* comboId, const Vector<TinhThanh>& ds, std::string& selectedMa);
bool RenderComboGioiTinh(const char* comboId, const Vector<GioiTinh>& ds, std::string& selectedMa);
bool RenderComboNganh(const char* comboId, const Vector<DanhMucNganh>& dsNganh, std::string& selectedMaNganh,
                      const std::string& exclude1 = "", const std::string& exclude2 = "");

void RenderRowHover(const char* rowId, bool isSelected = false);

bool RenderIconButtonView(const char* id, ImVec2 size = ImVec2(26, 22), const char* tooltip = "Xem chi tiet ho so thi sinh");
bool RenderIconButtonEdit(const char* id, ImVec2 size = ImVec2(26, 22), const char* tooltip = "Sua thong tin ho so");
bool RenderIconButtonDelete(const char* id, ImVec2 size = ImVec2(26, 22), const char* tooltip = "Xoa ho so thi sinh");

int getDaysInMonth(int m, int y);
int getFirstDayOfWeek(int m, int y);
void getCurrentSystemDate(int& d, int& m, int& y);
bool RenderDatePickerCalendar(const char* btnLabel, const char* popupId, int& d, int& m, int& y);
bool RenderYearPickerButton(const char* popupId, int& selectedYear, int currentSystemYear, bool allowAll = true);

#endif // GUI_FORM_CONTROLS_H
