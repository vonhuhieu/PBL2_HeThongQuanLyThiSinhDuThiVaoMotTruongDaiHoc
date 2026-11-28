#include "frontend/components/views/hoso/ThiSinhModals.h"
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

void RenderThiSinhModals(QuanLyThiSinh& ql, AppUIState& st) {
    auto& selectedRow = st.selectedRow; auto& selectedSBD = st.selectedSBD;
    auto& currentPage = st.currentPage; auto& sortCol = st.sortCol; auto& sortAsc = st.sortAsc;
    auto& showDetailModal = st.showDetailModal; auto& showAddModal = st.showAddModal;
    auto& showEditModal = st.showEditModal; auto& showDeleteModal = st.showDeleteModal;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;
    auto& bufSBD = st.bufSBD; auto& bufCCCD = st.bufCCCD; auto& bufHoTen = st.bufHoTen;
    auto& formNgay = st.formNgay; auto& formThang = st.formThang; auto& formNam = st.formNam;
    auto& formQueQuanMa = st.formQueQuanMa; auto& formGioiTinhMa = st.formGioiTinhMa;
    auto& formToan = st.formToan; auto& formLy = st.formLy; auto& formHoa = st.formHoa;
    auto& formErrorMsg = st.formErrorMsg; auto& formNV1 = st.formNV1; auto& formNV2 = st.formNV2; auto& formNV3 = st.formNV3;

        // ==================== MODAL: THÊM THÍ SINH ====================
        if (showAddModal) {
            ImGui::OpenPopup("Them Thi Sinh Moi");
        }
        ImGui::SetNextWindowSize(ImVec2(720.0f, 0.0f), ImGuiCond_Always);
        if (ImGui::BeginPopupModal("Them Thi Sinh Moi", &showAddModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "NHAP HO SO VA DIEM THI THI SINH");
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::BeginTable("FormAddTable", 2, ImGuiTableFlags_SizingFixedFit)) {
                ImGui::TableSetupColumn("ColLabel", ImGuiTableColumnFlags_WidthFixed, 195.0f);
                ImGui::TableSetupColumn("ColInput", ImGuiTableColumnFlags_WidthStretch);

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("So Bao Danh (Tu dong tang):");
                ImGui::TableSetColumnIndex(1);
                ImGui::BeginDisabled();
                ImGui::SetNextItemWidth(260.0f);
                ImGui::InputText("##sbd", bufSBD, IM_ARRAYSIZE(bufSBD));
                ImGui::EndDisabled();

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("So CCCD (12 so)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(260.0f);
                ImGui::InputText("##cccd", bufCCCD, IM_ARRAYSIZE(bufCCCD));

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Ho va Ten*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(260.0f);
                ImGui::InputText("##hoTen", bufHoTen, IM_ARRAYSIZE(bufHoTen));

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Ngay Sinh (dd/mm/yyyy)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(50.0f);
                ImGui::InputInt("##day", &formNgay, 0, 0);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    int maxD = getDaysInMonth(formThang, formNam);
                    if (formNgay < 1) formNgay = 1;
                    if (formNgay > maxD) formNgay = maxD;
                }
                ImGui::SameLine();
                ImGui::Text("/");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(50.0f);
                ImGui::InputInt("##month", &formThang, 0, 0);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    if (formThang < 1) formThang = 1;
                    if (formThang > 12) formThang = 12;
                }
                ImGui::SameLine();
                ImGui::Text("/");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(70.0f);
                ImGui::InputInt("##year", &formNam, 0, 0);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    if (formNam < 1900) formNam = 1900;
                    if (formNam > 2030) formNam = 2030;
                }
                ImGui::SameLine();
                RenderDatePickerCalendar("[ Chon Lich ]", "##calPopupAdd", formNgay, formThang, formNam);

                // Row 5: Quê quán (Searchable Combobox)
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Que Quan (Tinh/TP)*:");
                ImGui::TableSetColumnIndex(1);
                RenderSearchableComboTinhThanh("##comboQueQuanAdd", ql.getDanhSachTinhThanh(), formQueQuanMa);

                // Row 6: Giới tính
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Gioi Tinh*:");
                ImGui::TableSetColumnIndex(1);
                RenderComboGioiTinh("##comboGioiTinhAdd", ql.getDanhSachGioiTinh(), formGioiTinhMa);

                // Row 7: Điểm Toán
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Diem Toan (0.00 - 10.00)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(140.0f);
                ImGui::InputFloat("##toan", &formToan, 0.0f, 0.0f, "%.2f");
                if (formToan < 0.0f) formToan = 0.0f; if (formToan > 10.0f) formToan = 10.0f;

                // Row 8: Điểm Lý
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Diem Ly (0.00 - 10.00)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(140.0f);
                ImGui::InputFloat("##ly", &formLy, 0.0f, 0.0f, "%.2f");
                if (formLy < 0.0f) formLy = 0.0f; if (formLy > 10.0f) formLy = 10.0f;

                // Row 9: Điểm Hóa
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Diem Hoa (0.00 - 10.00)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(140.0f);
                ImGui::InputFloat("##hoa", &formHoa, 0.0f, 0.0f, "%.2f");
                if (formHoa < 0.0f) formHoa = 0.0f; if (formHoa > 10.0f) formHoa = 10.0f;

                // Row 10: Nguyện vọng 1
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::TextColored(ImVec4(0.4f, 0.85f, 1.0f, 1.0f), "Nguyen Vong 1 (NV1)*:");
                ImGui::TableSetColumnIndex(1);
                if (RenderComboNganh("##comboNV1Add", ql.getDanhSachDanhMucNganh(), formNV1, formNV2, formNV3)) {
                    if (!formNV1.empty()) {
                        if (formNV2 == formNV1) formNV2.clear();
                        if (formNV3 == formNV1) formNV3.clear();
                    }
                }

                // Row 11: Nguyện vọng 2
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Nguyen Vong 2 (NV2):");
                ImGui::TableSetColumnIndex(1);
                if (RenderComboNganh("##comboNV2Add", ql.getDanhSachDanhMucNganh(), formNV2, formNV1, formNV3)) {
                    if (!formNV2.empty()) {
                        if (formNV1 == formNV2) formNV1.clear();
                        if (formNV3 == formNV2) formNV3.clear();
                    }
                }

                // Row 12: Nguyện vọng 3
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Nguyen Vong 3 (NV3):");
                ImGui::TableSetColumnIndex(1);
                if (RenderComboNganh("##comboNV3Add", ql.getDanhSachDanhMucNganh(), formNV3, formNV1, formNV2)) {
                    if (!formNV3.empty()) {
                        if (formNV1 == formNV3) formNV1.clear();
                        if (formNV2 == formNV3) formNV2.clear();
                    }
                }

                ImGui::EndTable();
            }

            ImGui::Spacing();
            ImGui::Separator();

            double tongDiem = formToan + formLy + formHoa;
            bool liet = (formToan <= ql.getDiemLiet() || formLy <= ql.getDiemLiet() || formHoa <= ql.getDiemLiet());
            Vector<string> dsNganhAdd;
            if (!formNV1.empty()) dsNganhAdd.push_back(formNV1);
            if (!formNV2.empty()) dsNganhAdd.push_back(formNV2);
            if (!formNV3.empty()) dsNganhAdd.push_back(formNV3);
            double minSanAdd = ql.getDiemSan();
            bool duSan = (!liet && ql.kiemTraDatDiemSanTheoNganh(ql.getNamTuyenSinhHienHanh(), tongDiem, dsNganhAdd, minSanAdd));

            if (liet) {
                ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "Tong Diem: %.2f  |  Trang Thai: [!] BI DIEM LIET (Co mon <= %.2f - Khong du dieu kien)",
                    tongDiem, ql.getDiemLiet());
            } else if (!duSan) {
                ImGui::TextColored(ImVec4(1.0f, 0.65f, 0.25f, 1.0f), "Tong Diem: %.2f  |  Trang Thai: [!] KHONG DAT DIEM SAN (Toi thieu %.2f - Khong du dieu kien)",
                    tongDiem, minSanAdd);
            } else {
                ImGui::TextColored(ImVec4(0.35f, 0.95f, 0.55f, 1.0f), "Tong Diem: %.2f  |  Trang Thai: [OK] DU DIEU KIEN XET TUYEN (San >= %.2f - Dang cho quet)",
                    tongDiem, minSanAdd);
            }

            if (!formErrorMsg.empty()) {
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", formErrorMsg.c_str());
            }

            ImGui::Separator();
            if (ImGui::Button("Xac Nhan Them", ImVec2(120, 30))) {
                string sbd = Utils::toUpper(Utils::trim(bufSBD));
                string cccd = Utils::trim(bufCCCD);
                string hoten = Utils::chuanHoaTen(bufHoTen);
                
                char dateBuf[16];
                sprintf(dateBuf, "%02d/%02d/%04d", formNgay, formThang, formNam);
                string ns = dateBuf;

                if (!Utils::kiemTraSBD(sbd)) {
                    formErrorMsg = "SBD khong hop le!";
                } else if (ql.timViTriTheoSBD(sbd) != -1) {
                    formErrorMsg = "So Bao Danh da ton tai!";
                } else if (!Utils::kiemTraCCCD(cccd)) {
                    formErrorMsg = "So CCCD phai gom dung 12 chu so!";
                } else if (ql.timViTriTheoCCCD(cccd) != -1) {
                    formErrorMsg = "So CCCD da duoc dang ky boi thi sinh khac!";
                } else if (hoten.length() < 2) {
                    formErrorMsg = "Ho va ten phai co it nhat 2 ky tu!";
                } else if (!Utils::kiemTraNgaySinh(ns)) {
                    formErrorMsg = "Ngay sinh khong hop le!";
                } else if (!Utils::kiemTraDuTuoi(ns, AdmissionConst::TUOI_TOI_THIEU)) {
                    formErrorMsg = "Thi sinh phai du toi thieu 18 tuoi!";
                } else if (formNV1.empty()) {
                    formErrorMsg = "Nguyen Vong 1 (NV1) la bat buoc, vui long chon nganh!";
                } else if (!formNV1.empty() && !formNV2.empty() && formNV1 == formNV2) {
                    formErrorMsg = "Nguyen Vong 2 khong duoc trung nganh voi Nguyen Vong 1!";
                } else if (!formNV1.empty() && !formNV3.empty() && formNV1 == formNV3) {
                    formErrorMsg = "Nguyen Vong 3 khong duoc trung nganh voi Nguyen Vong 1!";
                } else if (!formNV2.empty() && !formNV3.empty() && formNV2 == formNV3) {
                    formErrorMsg = "Nguyen Vong 3 khong duoc trung nganh voi Nguyen Vong 2!";
                } else {
                    ThiSinh moi(cccd, hoten, ns, formQueQuanMa, formGioiTinhMa, sbd, (double)formToan, (double)formLy, (double)formHoa, ql.getNamTuyenSinhHienHanh());
                    string nvTrangThai = duSan ? AdmissionConst::TT_NV_DANG_XET : AdmissionConst::TT_NV_KHONG_TRUNG;
                    Vector<NguyenVong> dsNV;
                    if (!formNV1.empty()) dsNV.push_back(NguyenVong(0, sbd, 1, formNV1, nvTrangThai));
                    if (!formNV2.empty()) dsNV.push_back(NguyenVong(0, sbd, 2, formNV2, nvTrangThai));
                    if (!formNV3.empty()) dsNV.push_back(NguyenVong(0, sbd, 3, formNV3, nvTrangThai));
                    moi.setDsNguyenVong(dsNV);

                    if (ql.themThiSinh(moi)) {
                        sortCol = 0; // Sắp xếp theo ngày sửa/tạo mới nhất
                        sortAsc = false;
                        currentPage = 1;
                        selectedSBD = sbd;
                        showAddModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Them thi sinh moi thanh cong! Ho so da duoc dua len dau bang.";
                    } else {
                        formErrorMsg = "Loi rang buoc tham chieu Que quan hoac Gioi tinh!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo", ImVec2(100, 30))) {
                showAddModal = false;
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }

        // ==================== MODAL: SỬA THÍ SINH ====================
        if (showEditModal) {
            ImGui::OpenPopup("Cap Nhat Thong Tin Thi Sinh");
        }
        ImGui::SetNextWindowSize(ImVec2(720.0f, 0.0f), ImGuiCond_Always);
        if (ImGui::BeginPopupModal("Cap Nhat Thong Tin Thi Sinh", &showEditModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CAP NHAT THONG TIN THI SINH (SBD: %s)", bufSBD);
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::BeginTable("FormEditTable", 2, ImGuiTableFlags_SizingFixedFit)) {
                ImGui::TableSetupColumn("ColLabelEd", ImGuiTableColumnFlags_WidthFixed, 195.0f);
                ImGui::TableSetupColumn("ColInputEd", ImGuiTableColumnFlags_WidthStretch);

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("So Bao Danh (SBD):");
                ImGui::TableSetColumnIndex(1);
                ImGui::BeginDisabled();
                ImGui::SetNextItemWidth(260.0f);
                ImGui::InputText("##sbdEd", bufSBD, IM_ARRAYSIZE(bufSBD));
                ImGui::EndDisabled();

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("So CCCD (12 so)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(260.0f);
                ImGui::InputText("##cccdEd", bufCCCD, IM_ARRAYSIZE(bufCCCD));

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Ho va Ten*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(260.0f);
                ImGui::InputText("##hoTenEd", bufHoTen, IM_ARRAYSIZE(bufHoTen));

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Ngay Sinh (dd/mm/yyyy)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(50.0f);
                ImGui::InputInt("##dayEd", &formNgay, 0, 0);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    int maxD = getDaysInMonth(formThang, formNam);
                    if (formNgay < 1) formNgay = 1;
                    if (formNgay > maxD) formNgay = maxD;
                }
                ImGui::SameLine();
                ImGui::Text("/");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(50.0f);
                ImGui::InputInt("##monthEd", &formThang, 0, 0);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    if (formThang < 1) formThang = 1;
                    if (formThang > 12) formThang = 12;
                }
                ImGui::SameLine();
                ImGui::Text("/");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(70.0f);
                ImGui::InputInt("##yearEd", &formNam, 0, 0);
                if (ImGui::IsItemDeactivatedAfterEdit()) {
                    if (formNam < 1900) formNam = 1900;
                    if (formNam > 2030) formNam = 2030;
                }
                ImGui::SameLine();
                RenderDatePickerCalendar("[ Chon Lich ]", "##calPopupEdit", formNgay, formThang, formNam);

                // Row 5: Quê quán (Searchable Combobox)
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Que Quan (Tinh/TP)*:");
                ImGui::TableSetColumnIndex(1);
                RenderSearchableComboTinhThanh("##comboQueQuanEdit", ql.getDanhSachTinhThanh(), formQueQuanMa);

                // Row 6: Giới tính
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Gioi Tinh*:");
                ImGui::TableSetColumnIndex(1);
                RenderComboGioiTinh("##comboGioiTinhEdit", ql.getDanhSachGioiTinh(), formGioiTinhMa);

                // Row 7: Điểm Toán
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Diem Toan (0.00 - 10.00)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(140.0f);
                ImGui::InputFloat("##toanEd", &formToan, 0.0f, 0.0f, "%.2f");
                if (formToan < 0.0f) formToan = 0.0f; if (formToan > 10.0f) formToan = 10.0f;

                // Row 8: Điểm Lý
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Diem Ly (0.00 - 10.00)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(140.0f);
                ImGui::InputFloat("##lyEd", &formLy, 0.0f, 0.0f, "%.2f");
                if (formLy < 0.0f) formLy = 0.0f; if (formLy > 10.0f) formLy = 10.0f;

                // Row 9: Điểm Hóa
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Diem Hoa (0.00 - 10.00)*:");
                ImGui::TableSetColumnIndex(1);
                ImGui::SetNextItemWidth(140.0f);
                ImGui::InputFloat("##hoaEd", &formHoa, 0.0f, 0.0f, "%.2f");
                if (formHoa < 0.0f) formHoa = 0.0f; if (formHoa > 10.0f) formHoa = 10.0f;

                // Row 10: Nguyện vọng 1
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::TextColored(ImVec4(0.4f, 0.85f, 1.0f, 1.0f), "Nguyen Vong 1 (NV1)*:");
                ImGui::TableSetColumnIndex(1);
                if (RenderComboNganh("##comboNV1Edit", ql.getDanhSachDanhMucNganh(), formNV1, formNV2, formNV3)) {
                    if (!formNV1.empty()) {
                        if (formNV2 == formNV1) formNV2.clear();
                        if (formNV3 == formNV1) formNV3.clear();
                    }
                }

                // Row 11: Nguyện vọng 2
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Nguyen Vong 2 (NV2):");
                ImGui::TableSetColumnIndex(1);
                if (RenderComboNganh("##comboNV2Edit", ql.getDanhSachDanhMucNganh(), formNV2, formNV1, formNV3)) {
                    if (!formNV2.empty()) {
                        if (formNV1 == formNV2) formNV1.clear();
                        if (formNV3 == formNV2) formNV3.clear();
                    }
                }

                // Row 12: Nguyện vọng 3
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::Text("Nguyen Vong 3 (NV3):");
                ImGui::TableSetColumnIndex(1);
                if (RenderComboNganh("##comboNV3Edit", ql.getDanhSachDanhMucNganh(), formNV3, formNV1, formNV2)) {
                    if (!formNV3.empty()) {
                        if (formNV1 == formNV3) formNV1.clear();
                        if (formNV2 == formNV3) formNV2.clear();
                    }
                }

                ImGui::EndTable();
            }

            ImGui::Spacing();
            ImGui::Separator();

            double tongDiemEd = formToan + formLy + formHoa;
            bool lietEd = (formToan <= ql.getDiemLiet() || formLy <= ql.getDiemLiet() || formHoa <= ql.getDiemLiet());
            Vector<string> dsNganhEd;
            if (!formNV1.empty()) dsNganhEd.push_back(formNV1);
            if (!formNV2.empty()) dsNganhEd.push_back(formNV2);
            if (!formNV3.empty()) dsNganhEd.push_back(formNV3);
            int editTsIdx = ql.timViTriTheoSBD(selectedSBD);
            int namTSEd = (editTsIdx != -1) ? ql.getDanhSach()[editTsIdx].getNamTuyenSinh() : ql.getNamTuyenSinhHienHanh();
            double minSanEd = ql.getDiemSan();
            bool duSanEd = (!lietEd && ql.kiemTraDatDiemSanTheoNganh(namTSEd, tongDiemEd, dsNganhEd, minSanEd));

            if (lietEd) {
                ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "Tong Diem: %.2f  |  Trang Thai: [!] BI DIEM LIET (Co mon <= %.2f - Khong du dieu kien)",
                    tongDiemEd, ql.getDiemLiet());
            } else if (!duSanEd) {
                ImGui::TextColored(ImVec4(1.0f, 0.65f, 0.25f, 1.0f), "Tong Diem: %.2f  |  Trang Thai: [!] KHONG DAT DIEM SAN (Toi thieu %.2f - Khong du dieu kien)",
                    tongDiemEd, minSanEd);
            } else {
                ImGui::TextColored(ImVec4(0.35f, 0.95f, 0.55f, 1.0f), "Tong Diem: %.2f  |  Trang Thai: [OK] DU DIEU KIEN XET TUYEN (San >= %.2f - Dang cho quet)",
                    tongDiemEd, minSanEd);
            }

            if (!formErrorMsg.empty()) {
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", formErrorMsg.c_str());
            }

            ImGui::Separator();
            if (ImGui::Button("Luu Thay Doi", ImVec2(140, 30))) {
                string cccd = Utils::trim(bufCCCD);
                string hoten = Utils::chuanHoaTen(bufHoTen);
                
                char dateBuf[16];
                sprintf(dateBuf, "%02d/%02d/%04d", formNgay, formThang, formNam);
                string ns = dateBuf;

                if (!Utils::kiemTraCCCD(cccd)) {
                    formErrorMsg = "So CCCD phai gom dung 12 chu so!";
                } else if (hoten.length() < 2) {
                    formErrorMsg = "Ho va ten phai co it nhat 2 ky tu!";
                } else if (!Utils::kiemTraNgaySinh(ns)) {
                    formErrorMsg = "Ngay sinh khong hop le!";
                } else if (!Utils::kiemTraDuTuoi(ns, AdmissionConst::TUOI_TOI_THIEU)) {
                    formErrorMsg = "Thi sinh phai du toi thieu 18 tuoi!";
                } else if (formNV1.empty()) {
                    formErrorMsg = "Nguyen Vong 1 (NV1) la bat buoc, vui long chon nganh!";
                } else if (!formNV1.empty() && !formNV2.empty() && formNV1 == formNV2) {
                    formErrorMsg = "Nguyen Vong 2 khong duoc trung nganh voi Nguyen Vong 1!";
                } else if (!formNV1.empty() && !formNV3.empty() && formNV1 == formNV3) {
                    formErrorMsg = "Nguyen Vong 3 khong duoc trung nganh voi Nguyen Vong 1!";
                } else if (!formNV2.empty() && !formNV3.empty() && formNV2 == formNV3) {
                    formErrorMsg = "Nguyen Vong 3 khong duoc trung nganh voi Nguyen Vong 2!";
                } else {
                    int namTS = (selectedRow >= 0 && selectedRow < (int)ql.getDanhSach().size()) ? ql.getDanhSach()[selectedRow].getNamTuyenSinh() : ql.getNamTuyenSinhHienHanh();
                    ThiSinh capNhat(cccd, hoten, ns, formQueQuanMa, formGioiTinhMa, bufSBD, (double)formToan, (double)formLy, (double)formHoa, namTS);
                    capNhat.setMaSinhVien("");
                    capNhat.setLopSinhHoat("");
                    capNhat.setNganhTrungTuyen("");
                    capNhat.setNguyenVongTrungTuyen(0);

                    string nvTrangThaiEd = duSanEd ? AdmissionConst::TT_NV_DANG_XET : AdmissionConst::TT_NV_KHONG_TRUNG;
                    Vector<NguyenVong> dsNV;
                    if (!formNV1.empty()) dsNV.push_back(NguyenVong(0, bufSBD, 1, formNV1, nvTrangThaiEd));
                    if (!formNV2.empty()) dsNV.push_back(NguyenVong(0, bufSBD, 2, formNV2, nvTrangThaiEd));
                    if (!formNV3.empty()) dsNV.push_back(NguyenVong(0, bufSBD, 3, formNV3, nvTrangThaiEd));
                    capNhat.setDsNguyenVong(dsNV);

                    if (ql.capNhatThiSinh(capNhat)) {
                        sortCol = 0; // Sắp xếp theo ngày cập nhật mới nhất
                        sortAsc = false;
                        currentPage = 1;
                        selectedSBD = bufSBD;
                        showEditModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Cap nhat ho so thi sinh thanh cong! Ho so da duoc dua len dau bang.";
                    } else {
                        formErrorMsg = "Trung so CCCD voi thi sinh khac hoac loi tham chieu!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo", ImVec2(100, 30))) {
                showEditModal = false;
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }

        // ==================== MODAL: XÓA THÍ SINH ====================
        if (showDeleteModal) {
            ImGui::OpenPopup("Xac Nhan Xoa Thi Sinh");
        }
        if (ImGui::BeginPopupModal("Xac Nhan Xoa Thi Sinh", &showDeleteModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            int delIdx = ql.timViTriTheoSBD(selectedSBD);
            if (delIdx != -1) {
                const ThiSinh& sel = ql.getDanhSach()[delIdx];
                ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "BAN CO CHAC CHAN MUON XOA THI SINH NAY KHOI CSDL?");
                ImGui::Separator();
                ImGui::Text("SBD     : %s", sel.getSoBaoDanh().c_str());
                ImGui::Text("So CCCD : %s", sel.getSoCCCD().c_str());
                ImGui::Text("Ho Ten  : %s", sel.getHoTen().c_str());
                ImGui::Text("Que Quan: %s", ql.layTenTinhThanh(sel.getQueQuan()).c_str());
                ImGui::Spacing();

                if (ImGui::Button("DONG Y XOA", ImVec2(120, 30))) {
                    ql.xoaThiSinh(sel.getSoBaoDanh());
                    selectedRow = -1;
                    selectedSBD = "";
                    showDeleteModal = false;
                    ImGui::CloseCurrentPopup();
                    showToast = true;
                    toastMsg = "Da xoa thi sinh va dong bo CSDL thanh cong!";
                }
                ImGui::SameLine();
                if (ImGui::Button("Huy Bo", ImVec2(100, 30))) {
                    selectedSBD = "";
                    showDeleteModal = false;
                    ImGui::CloseCurrentPopup();
                }
            } else {
                selectedSBD = "";
                showDeleteModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: XEM CHI TIẾT HỒ SƠ THÍ SINH DUT ====================
        if (showDetailModal) {
            ImGui::OpenPopup("Chi Tiet Ho So Thi Sinh DUT");
        }
        ImGui::SetNextWindowSize(ImVec2(720.0f, 0.0f), ImGuiCond_Always);
        if (ImGui::BeginPopupModal("Chi Tiet Ho So Thi Sinh DUT", &showDetailModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            int detIdx = ql.timViTriTheoSBD(selectedSBD);
            if (detIdx != -1) {
                const ThiSinh& sel = ql.getDanhSach()[detIdx];
                string sbdDet = sel.getSoBaoDanh();
                string cccdDet = sel.getSoCCCD();
                string hoTenDet = sel.getHoTen();
                string ngaySinhDet = sel.getNgaySinh();
                string queQuanDet = sel.getQueQuan();
                string gioiTinhDet = sel.getGioiTinh();
                float toanDet = (float)sel.getDiemToan();
                float lyDet = (float)sel.getDiemLy();
                float hoaDet = (float)sel.getDiemHoa();

                string nv1Det = "", nv2Det = "", nv3Det = "";
                const Vector<NguyenVong>& dsNV = sel.getDsNguyenVong();
                for (size_t nvIdx = 0; nvIdx < dsNV.size(); ++nvIdx) {
                    if (dsNV[nvIdx].thuTuNV == 1) nv1Det = dsNV[nvIdx].maNganh;
                    else if (dsNV[nvIdx].thuTuNV == 2) nv2Det = dsNV[nvIdx].maNganh;
                    else if (dsNV[nvIdx].thuTuNV == 3) nv3Det = dsNV[nvIdx].maNganh;
                }

                int dDet = 1, mDet = 1, yDet = 2008;
                if (ngaySinhDet.length() == 10) {
                    try {
                        dDet = stoi(ngaySinhDet.substr(0, 2));
                        mDet = stoi(ngaySinhDet.substr(3, 2));
                        yDet = stoi(ngaySinhDet.substr(6, 4));
                    } catch (...) {}
                }

                ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CHI TIET HO SO VA DIEM THI THI SINH (SBD: %s)", sbdDet.c_str());
                ImGui::Separator();
                ImGui::Spacing();

                ImGui::BeginDisabled();
                if (ImGui::BeginTable("FormDetailTable", 2, ImGuiTableFlags_SizingFixedFit)) {
                    ImGui::TableSetupColumn("ColLabelDt", ImGuiTableColumnFlags_WidthFixed, 195.0f);
                    ImGui::TableSetupColumn("ColInputDt", ImGuiTableColumnFlags_WidthStretch);

                    // Row 1: SBD
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("So Bao Danh:");
                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(260.0f);
                    char bufSBDDt[32]; strcpy(bufSBDDt, sbdDet.c_str());
                    ImGui::InputText("##sbdDt", bufSBDDt, sizeof(bufSBDDt));

                    // Row 2: CCCD
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("So CCCD:");
                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(260.0f);
                    char bufCCCDDt[32]; strcpy(bufCCCDDt, cccdDet.c_str());
                    ImGui::InputText("##cccdDt", bufCCCDDt, sizeof(bufCCCDDt));

                    // Row 3: Họ và Tên
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Ho va Ten:");
                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(260.0f);
                    char bufHoTenDt[64]; strcpy(bufHoTenDt, hoTenDet.c_str());
                    ImGui::InputText("##hoTenDt", bufHoTenDt, sizeof(bufHoTenDt));

                    // Row 4: Ngày sinh
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Ngay Sinh (dd/mm/yyyy):");
                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(50.0f);
                    ImGui::InputInt("##dayDt", &dDet, 0, 0);
                    ImGui::SameLine(); ImGui::Text("/"); ImGui::SameLine();
                    ImGui::SetNextItemWidth(50.0f);
                    ImGui::InputInt("##monthDt", &mDet, 0, 0);
                    ImGui::SameLine(); ImGui::Text("/"); ImGui::SameLine();
                    ImGui::SetNextItemWidth(70.0f);
                    ImGui::InputInt("##yearDt", &yDet, 0, 0);

                    // Row 5: Quê quán
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Que Quan (Tinh/TP):");
                    ImGui::TableSetColumnIndex(1);
                    RenderSearchableComboTinhThanh("##comboQueQuanDt", ql.getDanhSachTinhThanh(), queQuanDet);

                    // Row 6: Giới tính
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Gioi Tinh:");
                    ImGui::TableSetColumnIndex(1);
                    RenderComboGioiTinh("##comboGioiTinhDt", ql.getDanhSachGioiTinh(), gioiTinhDet);

                    // Row 7: Điểm Toán
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Diem Toan (0.00 - 10.00):");
                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(140.0f);
                    ImGui::InputFloat("##toanDt", &toanDet, 0.0f, 0.0f, "%.2f");

                    // Row 8: Điểm Lý
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Diem Ly (0.00 - 10.00):");
                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(140.0f);
                    ImGui::InputFloat("##lyDt", &lyDet, 0.0f, 0.0f, "%.2f");

                    // Row 9: Điểm Hóa
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Diem Hoa (0.00 - 10.00):");
                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(140.0f);
                    ImGui::InputFloat("##hoaDt", &hoaDet, 0.0f, 0.0f, "%.2f");

                    // Row 10: Nguyện vọng 1
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::TextColored(ImVec4(0.4f, 0.85f, 1.0f, 1.0f), "Nguyen Vong 1 (NV1):");
                    ImGui::TableSetColumnIndex(1);
                    RenderComboNganh("##comboNV1Dt", ql.getDanhSachDanhMucNganh(), nv1Det, nv2Det, nv3Det);

                    // Row 11: Nguyện vọng 2
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Nguyen Vong 2 (NV2):");
                    ImGui::TableSetColumnIndex(1);
                    RenderComboNganh("##comboNV2Dt", ql.getDanhSachDanhMucNganh(), nv2Det, nv1Det, nv3Det);

                    // Row 12: Nguyện vọng 3
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::AlignTextToFramePadding();
                    ImGui::Text("Nguyen Vong 3 (NV3):");
                    ImGui::TableSetColumnIndex(1);
                    RenderComboNganh("##comboNV3Dt", ql.getDanhSachDanhMucNganh(), nv3Det, nv1Det, nv2Det);

                    // Row 13: Kết quả DUT (nếu trúng tuyển)
                    if (sel.daTrungTuyen()) {
                        ImGui::TableNextRow();
                        ImGui::TableSetColumnIndex(0);
                        ImGui::AlignTextToFramePadding();
                        ImGui::TextColored(ImVec4(0.2f, 0.95f, 0.4f, 1.0f), "Trung Tuyen Nganh:");
                        ImGui::TableSetColumnIndex(1);
                        char bufTT[128];
                        sprintf(bufTT, "%s (%s)", ql.layTenNganh(sel.getNganhTrungTuyen()).c_str(), sel.getNganhTrungTuyen().c_str());
                        ImGui::InputText("##ttNganhDt", bufTT, sizeof(bufTT));

                        ImGui::TableNextRow();
                        ImGui::TableSetColumnIndex(0);
                        ImGui::AlignTextToFramePadding();
                        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.3f, 1.0f), "Lop Sinh Hoat DUT:");
                        ImGui::TableSetColumnIndex(1);
                        char bufLSH[64]; strcpy(bufLSH, sel.getLopSinhHoat().c_str());
                        ImGui::InputText("##lshDt", bufLSH, sizeof(bufLSH));

                        ImGui::TableNextRow();
                        ImGui::TableSetColumnIndex(0);
                        ImGui::AlignTextToFramePadding();
                        ImGui::TextColored(ImVec4(0.35f, 0.95f, 0.75f, 1.0f), "Ma Sinh Vien DUT:");
                        ImGui::TableSetColumnIndex(1);
                        char bufMSV[32]; strcpy(bufMSV, sel.getMaSinhVien().c_str());
                        ImGui::InputText("##msvDt", bufMSV, sizeof(bufMSV));
                    }

                    ImGui::EndTable();
                }
                ImGui::EndDisabled();

                ImGui::Spacing();
                ImGui::Separator();

                double tongDiemDt = sel.tinhTongDiem();
                bool lietDt = sel.kiemTraDiemLiet(ql.getDiemLiet());
                double minSanDt = ql.getDiemSan();
                bool duSanDt = (!lietDt && ql.kiemTraDatDiemSanThiSinh(sel, minSanDt));

                string kqStr;
                ImVec4 kqColor;
                if (sel.daTrungTuyen()) {
                    kqStr = "TRUNG TUYEN (Nguyen Vong " + to_string(sel.getNguyenVongTrungTuyen()) + ")";
                    kqColor = ImVec4(0.2f, 0.95f, 0.4f, 1.0f);
                } else if (lietDt) {
                    kqStr = "BI DIEM LIET";
                    kqColor = ImVec4(1.0f, 0.35f, 0.35f, 1.0f);
                } else if (!duSanDt) {
                    char bufSanDt[64];
                    sprintf(bufSanDt, "KHONG DAT DIEM SAN (San toi thieu NV: %.2f)", minSanDt);
                    kqStr = bufSanDt;
                    kqColor = ImVec4(1.0f, 0.65f, 0.25f, 1.0f);
                } else {
                    bool coNVDangXet = false;
                    const Vector<NguyenVong>& nvList = sel.getDsNguyenVong();
                    for (size_t k = 0; k < nvList.size(); ++k) {
                        if (nvList[k].trangThai == AdmissionConst::TT_NV_DANG_XET) {
                            coNVDangXet = true;
                            break;
                        }
                    }
                    if (coNVDangXet || nvList.empty()) {
                        kqStr = "DANG XET TUYEN (Dang cho quet)";
                        kqColor = ImVec4(0.35f, 0.95f, 0.55f, 1.0f);
                    } else {
                        kqStr = "KHONG TRUNG TUYEN";
                        kqColor = ImVec4(0.6f, 0.6f, 0.6f, 1.0f);
                    }
                }

                ImGui::TextColored(kqColor, "Tong Diem: %.2f  |  Ket Qua: %s", 
                    tongDiemDt, kqStr.c_str());

                ImGui::Separator();
                if (ImGui::Button("Dong", ImVec2(100, 30))) {
                    showDetailModal = false;
                    ImGui::CloseCurrentPopup();
                }
            } else {
                showDetailModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
}
