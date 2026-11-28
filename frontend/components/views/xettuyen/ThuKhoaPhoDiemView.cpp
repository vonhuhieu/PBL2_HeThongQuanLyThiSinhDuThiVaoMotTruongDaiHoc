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

                        // CỘT 1: THỦ KHOA TOÀN KHÓA + THỐNG KÊ & THỦ KHOA THEO TỪNG KHOA (DÙNG CHUNG CommonTable)
                        if (namLoc > 0) {
                            ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.35f, 1.0f), "THU KHOA TOAN KHOA (KHOA %d):", namLoc);
                        } else {
                            ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.35f, 1.0f), "THU KHOA TOAN KHOA (TAT CA CAC KHOA):");
                        }
                        ImGui::Separator();

                        Vector<ThiSinh> dsTK = ql.getDanhSachThuKhoa(namLoc);
                        float tkTableH = dsTK.empty() ? 72.0f : (36.0f + (float)dsTK.size() * 32.0f);
                        if (tkTableH < 72.0f) tkTableH = 72.0f;
                        if (tkTableH > 145.0f) tkTableH = 145.0f;

                        if (ImGui::BeginTable("ThuKhoaTable_Common", 6, GetCommonTableFlags(), ImVec2(0, tkTableH))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 35);
                            ImGui::TableSetupColumn("SBD", ImGuiTableColumnFlags_WidthFixed, 76);
                            ImGui::TableSetupColumn("Ho va Ten", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Que Quan", ImGuiTableColumnFlags_WidthFixed, 110);
                            ImGui::TableSetupColumn("Tong Diem", ImGuiTableColumnFlags_WidthFixed, 82);
                            ImGui::TableSetupColumn("Danh Hieu", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort, 94);

                            RenderSortableTableHeadersRow(6, st.pagThuKhoa, 1, 4);
                            if (st.pagThuKhoa.sortCol >= 1 && st.pagThuKhoa.sortCol <= 4 && dsTK.size() > 1) {
                                for (size_t a = 0; a + 1 < dsTK.size(); ++a) {
                                    for (size_t b = a + 1; b < dsTK.size(); ++b) {
                                        bool swapIt = false;
                                        switch (st.pagThuKhoa.sortCol) {
                                            case 1: swapIt = st.pagThuKhoa.sortAsc ? (dsTK[a].getSoBaoDanh() > dsTK[b].getSoBaoDanh()) : (dsTK[a].getSoBaoDanh() < dsTK[b].getSoBaoDanh()); break;
                                            case 2: swapIt = st.pagThuKhoa.sortAsc ? (Utils::toLower(dsTK[a].getHoTen()) > Utils::toLower(dsTK[b].getHoTen())) : (Utils::toLower(dsTK[a].getHoTen()) < Utils::toLower(dsTK[b].getHoTen())); break;
                                            case 3: swapIt = st.pagThuKhoa.sortAsc ? (Utils::toLower(ql.layTenTinhThanh(dsTK[a].getQueQuan())) > Utils::toLower(ql.layTenTinhThanh(dsTK[b].getQueQuan()))) : (Utils::toLower(ql.layTenTinhThanh(dsTK[a].getQueQuan())) < Utils::toLower(ql.layTenTinhThanh(dsTK[b].getQueQuan()))); break;
                                            case 4: swapIt = st.pagThuKhoa.sortAsc ? (dsTK[a].tinhTongDiem() > dsTK[b].tinhTongDiem()) : (dsTK[a].tinhTongDiem() < dsTK[b].tinhTongDiem()); break;
                                        }
                                        if (swapIt) {
                                            ThiSinh tmp = dsTK[a];
                                            dsTK[a] = dsTK[b];
                                            dsTK[b] = tmp;
                                        }
                                    }
                                }
                            }

                            if (dsTK.empty()) {
                                RenderCommonEmptyRow(6, "Chua co thi sinh nao trong CSDL.");
                            } else {
                                for (size_t i = 0; i < dsTK.size(); ++i) {
                                    ImGui::TableNextRow();
                                    char rId[32]; sprintf(rId, "##row_tk_%d", (int)i + 1); RenderRowHover(rId);

                                    AlignAndRenderCenter(0, to_string((int)i + 1));
                                    AlignAndRenderCenter(1, dsTK[i].getSoBaoDanh(), ImVec4(0.4f, 0.8f, 1.0f, 1.0f));
                                    AlignAndRenderTextLeft(2, dsTK[i].getHoTen());
                                    AlignAndRenderTextLeft(3, ql.layTenTinhThanh(dsTK[i].getQueQuan()));
                                    char bDiem[32]; sprintf(bDiem, "%.2f", dsTK[i].tinhTongDiem());
                                    AlignAndRenderCenter(4, bDiem, ImVec4(1.0f, 0.85f, 0.2f, 1.0f));
                                    AlignAndRenderCenter(5, "THU KHOA", ImVec4(1.0f, 0.85f, 0.2f, 1.0f));
                                }
                            }
                            ImGui::EndTable();
                        }

                        ImGui::Spacing();
                        ImGui::Spacing();

                        // PHẦN DƯỚI CỘT 1: THỐNG KÊ & THỦ KHOA THEO TỪNG KHOA ĐÀO TẠO (DÙNG CHUNG CommonTable + PHÂN TRANG)
                        if (namLoc > 0) {
                            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "THONG KE & THU KHOA THEO KHOA (KHOA %d):", namLoc);
                        } else {
                            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "THONG KE & THU KHOA THEO KHOA (TAT CA CAC KHOA):");
                        }
                        ImGui::Separator();

                        const bool showPaginationKhoa = false;
                        Vector<ThongKeKhoaItem> dsThongKeKhoa = ql.tinhThongKeTheoKhoa(namLoc);
                        int offsetTKK = 0;
                        int endTKK = (int)dsThongKeKhoa.size();
                        if (showPaginationKhoa) {
                            st.pagThongKeKhoa.update((int)dsThongKeKhoa.size());
                            offsetTKK = st.pagThongKeKhoa.getOffset();
                            endTKK = (offsetTKK + st.pagThongKeKhoa.getPageSize() < (int)dsThongKeKhoa.size())
                                ? (offsetTKK + st.pagThongKeKhoa.getPageSize())
                                : (int)dsThongKeKhoa.size();
                        }

                        float khoaTableH = showPaginationKhoa ? CalcAvailHeight() : CalcAvailHeight(8.0f);
                        if (ImGui::BeginTable("ThongKeTheoKhoaTable_Common", 6, GetCommonTableFlags(), ImVec2(0, khoaTableH))) {
                            ImGui::TableSetupColumn("STT", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoSort | ImGuiTableColumnFlags_NoResize, 35);
                            ImGui::TableSetupColumn("Khoa", ImGuiTableColumnFlags_WidthFixed, 68);
                            ImGui::TableSetupColumn("Trung tuyen", ImGuiTableColumnFlags_WidthFixed, 92);
                            ImGui::TableSetupColumn("Diem TB", ImGuiTableColumnFlags_WidthFixed, 72);
                            ImGui::TableSetupColumn("Thu khoa Khoa", ImGuiTableColumnFlags_WidthStretch);
                            ImGui::TableSetupColumn("Cao nhat", ImGuiTableColumnFlags_WidthFixed, 76);

                            RenderSortableTableHeadersRow(6, st.pagThongKeKhoa, 1, 5);
                            if (st.pagThongKeKhoa.sortCol >= 1 && st.pagThongKeKhoa.sortCol <= 5 && dsThongKeKhoa.size() > 1) {
                                for (size_t a = 0; a + 1 < dsThongKeKhoa.size(); ++a) {
                                    for (size_t b = a + 1; b < dsThongKeKhoa.size(); ++b) {
                                        bool swapIt = false;
                                        string tkA = dsThongKeKhoa[a].dsThuKhoaKhoa.empty() ? "" : Utils::toLower(dsThongKeKhoa[a].dsThuKhoaKhoa[0].getHoTen());
                                        string tkB = dsThongKeKhoa[b].dsThuKhoaKhoa.empty() ? "" : Utils::toLower(dsThongKeKhoa[b].dsThuKhoaKhoa[0].getHoTen());
                                        switch (st.pagThongKeKhoa.sortCol) {
                                            case 1: swapIt = st.pagThongKeKhoa.sortAsc ? (dsThongKeKhoa[a].maKhoa > dsThongKeKhoa[b].maKhoa) : (dsThongKeKhoa[a].maKhoa < dsThongKeKhoa[b].maKhoa); break;
                                            case 2: swapIt = st.pagThongKeKhoa.sortAsc ? (dsThongKeKhoa[a].soTrungTuyen > dsThongKeKhoa[b].soTrungTuyen) : (dsThongKeKhoa[a].soTrungTuyen < dsThongKeKhoa[b].soTrungTuyen); break;
                                            case 3: swapIt = st.pagThongKeKhoa.sortAsc ? (dsThongKeKhoa[a].diemTrungBinh > dsThongKeKhoa[b].diemTrungBinh) : (dsThongKeKhoa[a].diemTrungBinh < dsThongKeKhoa[b].diemTrungBinh); break;
                                            case 4: swapIt = st.pagThongKeKhoa.sortAsc ? (tkA > tkB) : (tkA < tkB); break;
                                            case 5: swapIt = st.pagThongKeKhoa.sortAsc ? (dsThongKeKhoa[a].diemCaoNhat > dsThongKeKhoa[b].diemCaoNhat) : (dsThongKeKhoa[a].diemCaoNhat < dsThongKeKhoa[b].diemCaoNhat); break;
                                        }
                                        if (swapIt) {
                                            ThongKeKhoaItem tmp = dsThongKeKhoa[a];
                                            dsThongKeKhoa[a] = dsThongKeKhoa[b];
                                            dsThongKeKhoa[b] = tmp;
                                        }
                                    }
                                }
                            }

                            if (dsThongKeKhoa.empty()) {
                                RenderCommonEmptyRow(6, "Chua co du lieu trung tuyen theo Khoa.");
                            } else {
                                for (int idx = offsetTKK; idx < endTKK; ++idx) {
                                    const ThongKeKhoaItem& item = dsThongKeKhoa[idx];
                                    ImGui::TableNextRow();

                                    char rkId[32]; sprintf(rkId, "##row_tkk_%d", idx + 1);
                                    RenderRowHover(rkId);
                                    bool rowHovered = ImGui::IsItemHovered();

                                    AlignAndRenderCenter(0, to_string(idx + 1));
                                    if (ImGui::IsItemHovered()) rowHovered = true;

                                    AlignAndRenderCenter(1, item.maKhoa, ImVec4(0.35f, 0.85f, 1.0f, 1.0f));
                                    if (ImGui::IsItemHovered()) rowHovered = true;

                                    AlignAndRenderCenter(2, to_string(item.soTrungTuyen) + " SV");
                                    if (ImGui::IsItemHovered()) rowHovered = true;

                                    char bTB[32]; sprintf(bTB, "%.2f", item.diemTrungBinh);
                                    AlignAndRenderCenter(3, bTB, ImVec4(0.82f, 0.88f, 0.96f, 1.0f));
                                    if (ImGui::IsItemHovered()) rowHovered = true;

                                    string tkLabel = "-";
                                    if (!item.dsThuKhoaKhoa.empty()) {
                                        tkLabel = item.dsThuKhoaKhoa[0].getHoTen();
                                        if (item.dsThuKhoaKhoa.size() > 1) {
                                            tkLabel += " (+" + to_string((int)item.dsThuKhoaKhoa.size() - 1) + ")";
                                        }
                                    }
                                    AlignAndRenderTextLeft(4, tkLabel);
                                    if (ImGui::IsItemHovered()) rowHovered = true;

                                    char bMax[32]; sprintf(bMax, "%.2f", item.diemCaoNhat);
                                    AlignAndRenderCenter(5, bMax, ImVec4(1.0f, 0.85f, 0.2f, 1.0f));
                                    if (ImGui::IsItemHovered()) rowHovered = true;

                                    if (rowHovered) {
                                        ImGui::BeginTooltip();
                                        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.35f, 1.0f), "Khoa %s (%s)",
                                                           item.tenKhoa.c_str(), item.maKhoa.c_str());
                                        ImGui::Separator();
                                        ImGui::Text("Trung tuyen: %d SV", item.soTrungTuyen);
                                        ImGui::Text("Diem: Cao nhat %.2f | TB %.2f | Thap nhat %.2f",
                                                    item.diemCaoNhat, item.diemTrungBinh, item.diemThapNhat);
                                        if (!item.dsThuKhoaKhoa.empty()) {
                                            ImGui::Spacing();
                                            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "Thu khoa Khoa:");
                                            for (size_t j = 0; j < item.dsThuKhoaKhoa.size(); ++j) {
                                                const ThiSinh& tkTS = item.dsThuKhoaKhoa[j];
                                                ImGui::BulletText("%s (%s) - %s [%.2f]",
                                                                  tkTS.getHoTen().c_str(),
                                                                  tkTS.getSoBaoDanh().c_str(),
                                                                  ql.layTenNganh(tkTS.getNganhTrungTuyen()).c_str(),
                                                                  tkTS.tinhTongDiem());
                                            }
                                        }
                                        ImGui::EndTooltip();
                                    }
                                }
                            }
                            ImGui::EndTable();
                        }

                        RenderCommonPaginationBar("pagThongKeKhoa", st.pagThongKeKhoa, showPaginationKhoa);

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
                            veThanhTyLe("  - Khong dat diem san nganh:", tk.truotDiemSan, tk.soTruot, ImVec4(0.95f, 0.60f, 0.22f, 1.0f), 14.0f);
                            veThanhTyLe("  - Khong du diem chuan / Het chi tieu:", tk.truotDiemChuan, tk.soTruot, ImVec4(0.90f, 0.80f, 0.25f, 1.0f), 14.0f);
                        }
                        ImGui::EndChild();

                        ImGui::Columns(1);
}
