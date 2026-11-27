#include "frontend/components/views/danhmuc/CauHinhView.h"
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

void RenderCauHinhView(QuanLyThiSinh& ql, AppUIState& st) {
    auto& bufTenTruong = st.bufTenTruong; auto& bufNamTuyenSinh = st.bufNamTuyenSinh;
    auto& formDiemLiet = st.formDiemLiet; auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

                        ImGui::Spacing();
                        ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "THIET LAP THAM SO KY THI (MySQL: cau_hinh):");
                        ImGui::Separator();

                        int curD = 1, curM = 1, curY = AdmissionConst::NAM_TUYEN_SINH_MAC_DINH;
                        getCurrentSystemDate(curD, curM, curY);
                        sprintf(bufNamTuyenSinh, "%d", curY);

                        ImGui::BeginChild("SystemParamsChild", ImVec2(0, 260), true);
                        {
                            ImGui::Text("Ten Truong Dai Hoc:");
                            ImGui::SetNextItemWidth(450);
                            ImGui::InputText("##truongSys", bufTenTruong, sizeof(bufTenTruong));

                            ImGui::Spacing();
                            ImGui::Text("Nam Tuyen Sinh Hien Tai (Tu dong lay theo nam he thong):");
                            ImGui::SetNextItemWidth(200);
                            ImGui::BeginDisabled();
                            ImGui::InputText("##namSys", bufNamTuyenSinh, sizeof(bufNamTuyenSinh), ImGuiInputTextFlags_ReadOnly);
                            ImGui::EndDisabled();

                            ImGui::Spacing();
                            ImGui::Text("Nguong Diem Liet Mon Thi (mac dinh %.2f):", AdmissionConst::DIEM_LIET);
                            ImGui::SetNextItemWidth(200);
                            ImGui::InputFloat("##dlSys", &formDiemLiet, 0.25f, 1.0f, "%.2f");
                            if (formDiemLiet < (float)AdmissionConst::DIEM_TOI_THIEU_MON) formDiemLiet = (float)AdmissionConst::DIEM_TOI_THIEU_MON;
                            if (formDiemLiet > (float)AdmissionConst::DIEM_TOI_DA_MON) formDiemLiet = (float)AdmissionConst::DIEM_TOI_DA_MON;

                            ImGui::Spacing();
                            ImGui::Separator();
                            ImGui::Spacing();
                            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.50f, 0.75f, 1.0f));
                            if (ImGui::Button("[ Luu Cau Hinh He Thong ]", ImVec2(220, 32))) {
                                ql.setTenTruong(Utils::trim(bufTenTruong));
                                ql.setNamTuyenSinhHienHanh(curY);
                                ql.setDiemLiet((double)formDiemLiet);
                                showToast = true;
                                toastMsg = "Da luu cau hinh he thong thanh cong!";
                            }
                            ImGui::PopStyleColor();
                        }
                        ImGui::EndChild();
}
