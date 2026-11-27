#include "frontend/components/views/xettuyen/ThuKhoaPhoDiemView.h"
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

void RenderThuKhoaPhoDiemView(QuanLyThiSinh& ql, AppUIState& st) {
                        int namLoc = st.filterXetTuyenNam;

                        ImGui::Spacing();
                        // 2 CỘT THỐNG KÊ
                        ImGui::Columns(2, "AdmissionCols", true);

                        // CỘT 1: THỦ KHOA
                        if (namLoc > 0) {
                            ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.35f, 1.0f), "DANH SACH THU KHOA KY THI TUYEN SINH (KHOA %d):", namLoc);
                        } else {
                            ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.35f, 1.0f), "DANH SACH THU KHOA KY THI TUYEN SINH (TAT CA CAC KHOA):");
                        }
                        ImGui::Separator();

                        Vector<ThiSinh> dsTK = ql.getDanhSachThuKhoa(namLoc);
                        if (dsTK.empty()) {
                            ImGui::Text("(Chua co thi sinh nao trong CSDL)");
                        } else {
                            if (ImGui::BeginTable("ThuKhoaTable", 5, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, CalcAvailHeight(8.0f)))) {
                                ImGui::TableSetupColumn("SBD", ImGuiTableColumnFlags_WidthFixed, 80);
                                ImGui::TableSetupColumn("Ho va Ten", ImGuiTableColumnFlags_WidthStretch);
                                ImGui::TableSetupColumn("Que Quan", ImGuiTableColumnFlags_WidthFixed, 110);
                                ImGui::TableSetupColumn("Tong Diem", ImGuiTableColumnFlags_WidthFixed, 85);
                                ImGui::TableSetupColumn("Danh Hieu", ImGuiTableColumnFlags_WidthFixed, 110);
                                ImGui::TableHeadersRow();

                                for (size_t i = 0; i < dsTK.size(); ++i) {
                                    ImGui::TableNextRow();
                                    ImGui::TableSetColumnIndex(0);
                                    char rId[32]; sprintf(rId, "##row_tk_%d", (int)i); RenderRowHover(rId);
                                    ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "%s", dsTK[i].getSoBaoDanh().c_str());
                                    ImGui::TableSetColumnIndex(1);
                                    ImGui::Text("%s", dsTK[i].getHoTen().c_str());
                                    ImGui::TableSetColumnIndex(2);
                                    ImGui::Text("%s", ql.layTenTinhThanh(dsTK[i].getQueQuan()).c_str());
                                    ImGui::TableSetColumnIndex(3);
                                    ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.2f, 1.0f), "%.2f", dsTK[i].tinhTongDiem());
                                    ImGui::TableSetColumnIndex(4);
                                    ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.2f, 1.0f), "THU KHOA");
                                }
                                ImGui::EndTable();
                            }
                        }

                        ImGui::NextColumn();

                        // CỘT 2: THỐNG KÊ TỶ LỆ TRÚNG TUYỂN / TRƯỢT
                        if (namLoc > 0) {
                            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "THONG KE TY LE TRUNG TUYEN / TRUOT (KHOA %d):", namLoc);
                        } else {
                            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "THONG KE TY LE TRUNG TUYEN / TRUOT (TAT CA CAC KHOA):");
                        }
                        ImGui::Separator();

                        ThongKeTrungTuyen tk = ql.tinhThongKeTrungTuyen(namLoc);

                        auto veThanhTyLe = [&](const char* label, int count, int mauSo, ImVec4 color, float barH) {
                            float pct = (mauSo > 0) ? ((float)count / mauSo) : 0.0f;
                            ImGui::Text("%s", label);
                            char valBuf[64];
                            sprintf(valBuf, "%d thi sinh (%.1f%%)", count, pct * 100.0f);
                            float txtW = ImGui::CalcTextSize(valBuf).x;
                            float targetX = ImGui::GetContentRegionAvail().x - txtW;
                            if (targetX > 0.0f) {
                                ImGui::SameLine();
                                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - txtW);
                            } else {
                                ImGui::SameLine();
                            }
                            ImGui::TextColored(color, "%s", valBuf);
                            ImGui::PushStyleColor(ImGuiCol_PlotHistogram, color);
                            ImGui::ProgressBar(pct, ImVec2(-1, barH), "");
                            ImGui::PopStyleColor();
                            ImGui::Spacing();
                        };

                        ImGui::BeginChild("AdmissionRateView", ImVec2(0, CalcAvailHeight(8.0f)), true);
                        {
                            if (namLoc > 0) {
                                ImGui::TextColored(ImVec4(0.85f, 0.90f, 0.98f, 1.0f), "TONG SO THI SINH DU THI KHOA %d: %d thi sinh", namLoc, tk.tongThiSinh);
                            } else {
                                ImGui::TextColored(ImVec4(0.85f, 0.90f, 0.98f, 1.0f), "TONG SO THI SINH DU THI (TAT CA CAC KHOA): %d thi sinh", tk.tongThiSinh);
                            }
                            ImGui::Spacing();
                            ImGui::Separator();
                            ImGui::Spacing();

                            // 2 CHỈ SỐ CHÍNH: TRÚNG TUYỂN vs KHÔNG TRÚNG TUYỂN (TRƯỢT)
                            veThanhTyLe("TY LE TRUNG TUYEN (DAU):", tk.soTrungTuyen, tk.tongThiSinh, ImVec4(0.20f, 0.82f, 0.42f, 1.0f), 22.0f);
                            veThanhTyLe("TY LE KHONG TRUNG TUYEN (TRUOT):", tk.soTruot, tk.tongThiSinh, ImVec4(0.90f, 0.30f, 0.30f, 1.0f), 22.0f);

                            ImGui::Spacing();
                            ImGui::Separator();
                            ImGui::Spacing();

                            // PHÂN RÃ TRÚNG TUYỂN THEO NGUYỆN VỌNG
                            ImGui::TextColored(ImVec4(0.45f, 0.90f, 0.60f, 1.0f), "CHI TIET TRUNG TUYEN THEO NGUYEN VONG (tren %d thi sinh dau):", tk.soTrungTuyen);
                            ImGui::Spacing();
                            veThanhTyLe("  - Trung tuyen Nguyen vong 1 (NV1):", tk.trungNV1, tk.soTrungTuyen, ImVec4(0.25f, 0.85f, 0.55f, 1.0f), 14.0f);
                            veThanhTyLe("  - Trung tuyen Nguyen vong 2 (NV2):", tk.trungNV2, tk.soTrungTuyen, ImVec4(0.30f, 0.72f, 0.95f, 1.0f), 14.0f);
                            veThanhTyLe("  - Trung tuyen Nguyen vong 3 (NV3):", tk.trungNV3, tk.soTrungTuyen, ImVec4(0.65f, 0.55f, 0.95f, 1.0f), 14.0f);

                            ImGui::Spacing();
                            ImGui::Separator();
                            ImGui::Spacing();

                            // PHÂN RÃ NGUYÊN NHÂN KHÔNG TRÚNG TUYỂN
                            ImGui::TextColored(ImVec4(0.95f, 0.55f, 0.45f, 1.0f), "CHI TIET NGUYEN NHAN TRUOT (tren %d thi sinh truot):", tk.soTruot);
                            ImGui::Spacing();
                            char lietLbl[80];
                            sprintf(lietLbl, "  - Bi diem liet (co mon <= %.2f):", ql.getDiemLiet());
                            veThanhTyLe(lietLbl, tk.truotDiemLiet, tk.soTruot, ImVec4(0.95f, 0.28f, 0.28f, 1.0f), 14.0f);
                            char sanLbl[80];
                            sprintf(sanLbl, "  - Khong dat diem san (< %.2f):", ql.getDiemSan());
                            veThanhTyLe(sanLbl, tk.truotDiemSan, tk.soTruot, ImVec4(0.95f, 0.60f, 0.22f, 1.0f), 14.0f);
                            veThanhTyLe("  - Khong du diem chuan / Het chi tieu:", tk.truotDiemChuan, tk.soTruot, ImVec4(0.90f, 0.80f, 0.25f, 1.0f), 14.0f);
                        }
                        ImGui::EndChild();

                        ImGui::Columns(1);
}
