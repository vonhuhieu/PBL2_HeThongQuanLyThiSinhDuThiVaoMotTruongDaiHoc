#include "frontend/components/views/danhmuc/DanhMucModals.h"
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

void RenderDanhMucModals(QuanLyThiSinh& ql, AppUIState& st) {
    auto& showEditTinhThanhModal = st.showEditTinhThanhModal; auto& editTinhThanhMa = st.editTinhThanhMa;
    auto& editTinhThanhTen = st.editTinhThanhTen; auto& editTinhThanhLoai = st.editTinhThanhLoai; auto& editTinhThanhError = st.editTinhThanhError;
    auto& showEditGioiTinhModal = st.showEditGioiTinhModal; auto& editGioiTinhMa = st.editGioiTinhMa;
    auto& editGioiTinhTen = st.editGioiTinhTen; auto& editGioiTinhDesc = st.editGioiTinhDesc; auto& editGioiTinhError = st.editGioiTinhError;
    auto& showAddKhoaModal = st.showAddKhoaModal; auto& addKhoaMa = st.addKhoaMa; auto& addKhoaTen = st.addKhoaTen; auto& addKhoaMaDUT = st.addKhoaMaDUT; auto& addKhoaError = st.addKhoaError;
    auto& showEditKhoaModal = st.showEditKhoaModal; auto& editKhoaMa = st.editKhoaMa; auto& editKhoaTen = st.editKhoaTen; auto& editKhoaMaDUT = st.editKhoaMaDUT; auto& editKhoaError = st.editKhoaError;
    auto& showViewKhoaModal = st.showViewKhoaModal; auto& viewKhoaData = st.viewKhoaData;
    auto& showAddNganhModal = st.showAddNganhModal; auto& addNganhMa = st.addNganhMa; auto& addNganhTen = st.addNganhTen; auto& addNganhKhoa = st.addNganhKhoa; auto& addNganhTienTo = st.addNganhTienTo; auto& addNganhError = st.addNganhError;
    auto& showEditNganhModal = st.showEditNganhModal; auto& editNganhMa = st.editNganhMa; auto& editNganhTen = st.editNganhTen; auto& editNganhKhoa = st.editNganhKhoa; auto& editNganhTienTo = st.editNganhTienTo; auto& editNganhError = st.editNganhError;
    auto& showViewNganhModal = st.showViewNganhModal; auto& viewNganhData = st.viewNganhData;
    auto& showAddNTKModal = st.showAddNTKModal; auto& addNTKNam = st.addNTKNam; auto& addNTKMa = st.addNTKMa; auto& addNTKChiTieu = st.addNTKChiTieu; auto& addNTKSoLop = st.addNTKSoLop; auto& addNTKDiemSan = st.addNTKDiemSan; auto& addNTKError = st.addNTKError;
    auto& showEditNTKModal = st.showEditNTKModal; auto& editNTKNam = st.editNTKNam; auto& editNTKMa = st.editNTKMa; auto& editNTKChiTieu = st.editNTKChiTieu; auto& editNTKSoLop = st.editNTKSoLop; auto& editNTKDiemSan = st.editNTKDiemSan; auto& editNTKError = st.editNTKError;
    auto& showViewNTKModal = st.showViewNTKModal; auto& viewNTKData = st.viewNTKData;
    auto& showAddTinhThanhModal = st.showAddTinhThanhModal; auto& addTinhThanhMa = st.addTinhThanhMa; auto& addTinhThanhTen = st.addTinhThanhTen; auto& addTinhThanhLoai = st.addTinhThanhLoai; auto& addTinhThanhError = st.addTinhThanhError;
    auto& showViewTinhThanhModal = st.showViewTinhThanhModal; auto& viewTinhThanhData = st.viewTinhThanhData;
    auto& showAddGioiTinhModal = st.showAddGioiTinhModal; auto& addGioiTinhMa = st.addGioiTinhMa; auto& addGioiTinhTen = st.addGioiTinhTen; auto& addGioiTinhDesc = st.addGioiTinhDesc; auto& addGioiTinhError = st.addGioiTinhError;
    auto& showViewGioiTinhModal = st.showViewGioiTinhModal; auto& viewGioiTinhData = st.viewGioiTinhData;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

        // ==================== MODAL: SỬA TỈNH THÀNH ====================
        if (showEditTinhThanhModal) {
            ImGui::OpenPopup("Cap Nhat Tinh / Thanh Pho");
        }
        if (ImGui::BeginPopupModal("Cap Nhat Tinh / Thanh Pho", &showEditTinhThanhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CAP NHAT THONG TIN TINH / THANH PHO (MA: %s)", editTinhThanhMa);
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Tinh (PK):");
            ImGui::BeginDisabled();
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editMaTT", editTinhThanhMa, sizeof(editTinhThanhMa));
            ImGui::EndDisabled();

            ImGui::Spacing();
            ImGui::Text("Ten Tinh / Thanh Pho*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editTenTT", editTinhThanhTen, sizeof(editTinhThanhTen));

            ImGui::Spacing();
            ImGui::Text("Loai Hinh (Tinh / TP truc thuoc TW):");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editLoaiTT", editTinhThanhLoai, sizeof(editTinhThanhLoai));

            if (!editTinhThanhError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", editTinhThanhError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Luu Thay Doi", ImVec2(130, 30))) {
                string ten = Utils::trim(editTinhThanhTen);
                string loai = Utils::trim(editTinhThanhLoai);
                if (ten.empty()) {
                    editTinhThanhError = "Ten tinh thanh khong duoc de trong!";
                } else {
                    TinhThanh ttCapNhat(editTinhThanhMa, ten, loai);
                    if (ql.capNhatTinhThanh(ttCapNhat)) {
                        st.pagTinhThanh.resetToFirstPage();
                        showEditTinhThanhModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Cap nhat tinh / thanh pho thanh cong!";
                    } else {
                        editTinhThanhError = "Khong the cap nhat tinh thanh!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo", ImVec2(100, 30))) {
                showEditTinhThanhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: SỬA GIỚI TÍNH ====================
        if (showEditGioiTinhModal) {
            ImGui::OpenPopup("Cap Nhat Gioi Tinh");
        }
        if (ImGui::BeginPopupModal("Cap Nhat Gioi Tinh", &showEditGioiTinhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CAP NHAT THONG TIN GIOI TINH (MA: %s)", editGioiTinhMa);
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Gioi Tinh (PK):");
            ImGui::BeginDisabled();
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editMaGT", editGioiTinhMa, sizeof(editGioiTinhMa));
            ImGui::EndDisabled();

            ImGui::Spacing();
            ImGui::Text("Ten Hien Thi*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editTenGT", editGioiTinhTen, sizeof(editGioiTinhTen));

            ImGui::Spacing();
            ImGui::Text("Ghi Chu Mo Ta:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editDescGT", editGioiTinhDesc, sizeof(editGioiTinhDesc));

            if (!editGioiTinhError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", editGioiTinhError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Luu Thay Doi", ImVec2(130, 30))) {
                string ten = Utils::trim(editGioiTinhTen);
                string desc = Utils::trim(editGioiTinhDesc);
                if (ten.empty()) {
                    editGioiTinhError = "Ten gioi tinh khong duoc de trong!";
                } else {
                    GioiTinh gtCapNhat(editGioiTinhMa, ten, desc);
                    if (ql.capNhatGioiTinh(gtCapNhat)) {
                        st.pagGioiTinh.resetToFirstPage();
                        showEditGioiTinhModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Cap nhat gioi tinh thanh cong!";
                    } else {
                        editGioiTinhError = "Khong the cap nhat gioi tinh!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo", ImVec2(100, 30))) {
                showEditGioiTinhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: THÊM KHOA ====================
        if (showAddKhoaModal) {
            ImGui::OpenPopup("Them Khoa Dao Tao Moi");
        }
        if (ImGui::BeginPopupModal("Them Khoa Dao Tao Moi", &showAddKhoaModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THEM KHOA DAO TAO DUT MOI");
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Khoa (PK - VD: CNTT, DIEN, CKHI)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addMaK", addKhoaMa, sizeof(addKhoaMa));

            ImGui::Spacing();
            ImGui::Text("Ten Khoa Dao Tao*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addTenK", addKhoaTen, sizeof(addKhoaTen));

            ImGui::Spacing();
            ImGui::Text("Ma Khoa Chuan DUT (VD: 102, 105, 101)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addMaDUTK", addKhoaMaDUT, sizeof(addKhoaMaDUT));

            if (!addKhoaError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", addKhoaError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Them Khoa", ImVec2(120, 30))) {
                string ma = Utils::trim(addKhoaMa);
                string ten = Utils::trim(addKhoaTen);
                string dut = Utils::trim(addKhoaMaDUT);
                if (ma.empty() || ten.empty()) {
                    addKhoaError = "Ma khoa va ten khoa khong duoc de trong!";
                } else if (ql.timViTriKhoa(ma) >= 0) {
                    addKhoaError = "Ma khoa da ton tai trong he thong!";
                } else {
                    Khoa k(ma, ten, dut);
                    if (ql.themKhoa(k)) {
                        st.pagKhoa.resetToFirstPage();
                        showAddKhoaModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Them khoa dao tao thanh cong!";
                    } else {
                        addKhoaError = "Khong the them khoa vao CSDL!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##addK", ImVec2(100, 30))) {
                showAddKhoaModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: SỬA KHOA ====================
        if (showEditKhoaModal) {
            ImGui::OpenPopup("Cap Nhat Khoa Dao Tao");
        }
        if (ImGui::BeginPopupModal("Cap Nhat Khoa Dao Tao", &showEditKhoaModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CAP NHAT KHOA DAO TAO (MA: %s)", editKhoaMa);
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Khoa (PK):");
            ImGui::BeginDisabled();
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editMaK", editKhoaMa, sizeof(editKhoaMa));
            ImGui::EndDisabled();

            ImGui::Spacing();
            ImGui::Text("Ten Khoa Dao Tao*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editTenK", editKhoaTen, sizeof(editKhoaTen));

            ImGui::Spacing();
            ImGui::Text("Ma Khoa Chuan DUT (VD: 102, 105...)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editMaDUTK", editKhoaMaDUT, sizeof(editKhoaMaDUT));

            if (!editKhoaError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", editKhoaError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Luu Thay Doi##editK", ImVec2(130, 30))) {
                string ten = Utils::trim(editKhoaTen);
                string dut = Utils::trim(editKhoaMaDUT);
                if (ten.empty()) {
                    editKhoaError = "Ten khoa khong duoc de trong!";
                } else {
                    Khoa k(editKhoaMa, ten, dut);
                    if (ql.capNhatKhoa(k)) {
                        st.pagKhoa.resetToFirstPage();
                        showEditKhoaModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Cap nhat khoa thanh cong!";
                    } else {
                        editKhoaError = "Khong the cap nhat khoa vao CSDL!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##editK", ImVec2(100, 30))) {
                showEditKhoaModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: XEM KHOA ====================
        if (showViewKhoaModal) {
            ImGui::OpenPopup("Chi Tiet Khoa Dao Tao");
        }
        if (ImGui::BeginPopupModal("Chi Tiet Khoa Dao Tao", &showViewKhoaModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THONG TIN KHOA DAO TAO DUT");
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::BulletText("Ma Khoa (PK)         : %s", viewKhoaData.maKhoa.c_str());
            ImGui::BulletText("Ten Khoa Dao Tao     : %s", viewKhoaData.tenKhoa.c_str());
            ImGui::BulletText("Ma Dinh Danh DUT (MSV): %s", viewKhoaData.maKhoaTheoChuanDUT.c_str());
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            if (ImGui::Button("Dong##viewK", ImVec2(100, 30))) {
                showViewKhoaModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: THÊM NGÀNH ====================
        if (showAddNganhModal) {
            ImGui::OpenPopup("Them Nganh Dao Tao Moi");
        }
        if (ImGui::BeginPopupModal("Them Nganh Dao Tao Moi", &showAddNganhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THEM NGANH DAO TAO DUT MOI");
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Nganh (PK - Chuan Bo GD&DT)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addMaN", addNganhMa, sizeof(addNganhMa));

            ImGui::Spacing();
            ImGui::Text("Ten Nganh Dao Tao*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addTenN", addNganhTen, sizeof(addNganhTen));

            ImGui::Spacing();
            ImGui::Text("Khoa Truc Thuoc (FK)*:");
            ImGui::SetNextItemWidth(320);
            if (ImGui::BeginCombo("##addKhoaN", addNganhKhoa.c_str())) {
                for (size_t k = 0; k < ql.getDanhSachKhoa().size(); ++k) {
                    const Khoa& kh = ql.getDanhSachKhoa()[k];
                    bool isSel = (addNganhKhoa == kh.maKhoa);
                    if (ImGui::Selectable(kh.maKhoa.c_str(), isSel)) addNganhKhoa = kh.maKhoa;
                }
                ImGui::EndCombo();
            }

            ImGui::Spacing();
            ImGui::Text("Tien To Lop (VD: TCLC_KHDL, TDH, T_DT)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addTienToN", addNganhTienTo, sizeof(addNganhTienTo));

            if (!addNganhError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", addNganhError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Them Nganh", ImVec2(120, 30))) {
                string ma = Utils::trim(addNganhMa);
                string ten = Utils::trim(addNganhTen);
                string tt = Utils::trim(addNganhTienTo);
                if (ma.empty() || ten.empty()) {
                    addNganhError = "Ma nganh va ten nganh khong duoc de trong!";
                } else if (ql.timViTriDanhMucNganh(ma) >= 0) {
                    addNganhError = "Ma nganh da ton tai!";
                } else {
                    DanhMucNganh dmn(ma, ten, addNganhKhoa, tt);
                    if (ql.themDanhMucNganh(dmn)) {
                        st.pagNganh.resetToFirstPage();
                        showAddNganhModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Them nganh dao tao thanh cong!";
                    } else {
                        addNganhError = "Khong the them nganh vao CSDL!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##addN", ImVec2(100, 30))) {
                showAddNganhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: SỬA NGÀNH ====================
        if (showEditNganhModal) {
            ImGui::OpenPopup("Cap Nhat Nganh Dao Tao");
        }
        if (ImGui::BeginPopupModal("Cap Nhat Nganh Dao Tao", &showEditNganhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CAP NHAT NGANH DAO TAO (MA: %s)", editNganhMa);
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Nganh (PK):");
            ImGui::BeginDisabled();
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editMaN", editNganhMa, sizeof(editNganhMa));
            ImGui::EndDisabled();

            ImGui::Spacing();
            ImGui::Text("Ten Nganh Dao Tao*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editTenN", editNganhTen, sizeof(editNganhTen));

            ImGui::Spacing();
            ImGui::Text("Khoa Truc Thuoc (FK)*:");
            ImGui::SetNextItemWidth(320);
            if (ImGui::BeginCombo("##editKhoaN", editNganhKhoa.c_str())) {
                for (size_t k = 0; k < ql.getDanhSachKhoa().size(); ++k) {
                    const Khoa& kh = ql.getDanhSachKhoa()[k];
                    bool isSel = (editNganhKhoa == kh.maKhoa);
                    if (ImGui::Selectable(kh.maKhoa.c_str(), isSel)) editNganhKhoa = kh.maKhoa;
                }
                ImGui::EndCombo();
            }

            ImGui::Spacing();
            ImGui::Text("Tien To Lop*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##editTienToN", editNganhTienTo, sizeof(editNganhTienTo));

            if (!editNganhError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", editNganhError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Luu Thay Doi##editN", ImVec2(130, 30))) {
                string ten = Utils::trim(editNganhTen);
                string tt = Utils::trim(editNganhTienTo);
                if (ten.empty()) {
                    editNganhError = "Ten nganh khong duoc de trong!";
                } else {
                    DanhMucNganh dmn(editNganhMa, ten, editNganhKhoa, tt);
                    if (ql.capNhatDanhMucNganh(dmn)) {
                        st.pagNganh.resetToFirstPage();
                        showEditNganhModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Cap nhat nganh thanh cong!";
                    } else {
                        editNganhError = "Khong the cap nhat nganh vao CSDL!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##editN", ImVec2(100, 30))) {
                showEditNganhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: XEM NGÀNH ====================
        if (showViewNganhModal) {
            ImGui::OpenPopup("Chi Tiet Nganh Dao Tao");
        }
        if (ImGui::BeginPopupModal("Chi Tiet Nganh Dao Tao", &showViewNganhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THONG TIN NGANH DAO TAO DUT");
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::BulletText("Ma Nganh (PK) : %s", viewNganhData.maNganh.c_str());
            ImGui::BulletText("Ten Nganh     : %s", viewNganhData.tenNganh.c_str());
            ImGui::BulletText("Khoa          : %s (%s)", viewNganhData.maKhoa.c_str(), ql.layTenKhoa(viewNganhData.maKhoa).c_str());
            ImGui::BulletText("Tien To Lop   : %s", viewNganhData.tienToLop.c_str());
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            if (ImGui::Button("Dong##viewN", ImVec2(100, 30))) {
                showViewNganhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: THÊM NTK ====================
        if (showAddNTKModal) {
            ImGui::OpenPopup("Them Chi Tieu Nganh Theo Khoa");
        }
        if (ImGui::BeginPopupModal("Them Chi Tieu Nganh Theo Khoa", &showAddNTKModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THEM CHI TIEU NGANH CHO KHOA %d", addNTKNam);
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Chon Nganh Dao Tao*:");
            ImGui::SetNextItemWidth(320);
            string ntkPreview = addNTKMa.empty() ? "(Chon nganh)" : ql.layTenNganh(addNTKMa);
            if (ImGui::BeginCombo("##addNTKMaCombo", ntkPreview.c_str())) {
                for (size_t i = 0; i < ql.getDanhSachDanhMucNganh().size(); ++i) {
                    const DanhMucNganh& dmn = ql.getDanhSachDanhMucNganh()[i];
                    string label = dmn.tenNganh + "##" + dmn.maNganh;
                    bool isSel = (addNTKMa == dmn.maNganh);
                    if (ImGui::Selectable(label.c_str(), isSel)) addNTKMa = dmn.maNganh;
                }
                ImGui::EndCombo();
            }

            ImGui::Spacing();
            ImGui::Text("Chi Tieu Tuyen Sinh (sinh vien)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputInt("##addNTKCT", &addNTKChiTieu);
            if (addNTKChiTieu < 1) addNTKChiTieu = 1;

            ImGui::Spacing();
            ImGui::Text("So Lop Sinh Hoat Quy Hoach (lop)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputInt("##addNTKSL", &addNTKSoLop);
            if (addNTKSoLop < 1) addNTKSoLop = 1;
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "  -> Du kien: ~%d sinh vien/lop", addNTKChiTieu / addNTKSoLop);

            ImGui::Spacing();
            ImGui::Text("Diem San Toi Thieu (thang 30)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputFloat("##addNTKDS", &addNTKDiemSan, 0.25f, 1.0f, "%.2f");
            if (addNTKDiemSan < 0.0f) addNTKDiemSan = 0.0f;
            if (addNTKDiemSan > 30.0f) addNTKDiemSan = 30.0f;

            if (!addNTKError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", addNTKError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Them Chi Tieu", ImVec2(130, 30))) {
                if (addNTKMa.empty()) {
                    addNTKError = "Vui long chon nganh dao tao!";
                } else if (ql.timViTriNganhTheoKhoaHoc(addNTKNam, addNTKMa) >= 0) {
                    addNTKError = "Nganh nay da co chi tieu trong khoa " + to_string(addNTKNam) + "!";
                } else {
                    NganhTheoKhoaHoc ntk(addNTKNam, addNTKMa, addNTKChiTieu, addNTKSoLop, 0.0, addNTKDiemSan);
                    if (ql.themNganhTheoKhoaHoc(ntk)) {
                        st.pagDiemChuan.resetToFirstPage();
                        st.pagDiemChuan.resetToFirstPage();
                        showAddNTKModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Them chi tieu nganh thanh cong!";
                    } else {
                        addNTKError = "Khong the them chi tieu vao CSDL!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##addNTK", ImVec2(100, 30))) {
                showAddNTKModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: SỬA NTK ====================
        if (showEditNTKModal) {
            ImGui::OpenPopup("Cap Nhat Chi Tieu & Diem San");
        }
        if (ImGui::BeginPopupModal("Cap Nhat Chi Tieu & Diem San", &showEditNTKModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "CAP NHAT NGANH %s - KHOA %d", editNTKMa.c_str(), editNTKNam);
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ten Nganh: %s", ql.layTenNganh(editNTKMa).c_str());
            ImGui::Spacing();

            ImGui::Text("Chi Tieu Tuyen Sinh (sinh vien)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputInt("##editNTKCT", &editNTKChiTieu);
            if (editNTKChiTieu < 1) editNTKChiTieu = 1;

            ImGui::Spacing();
            ImGui::Text("So Lop Sinh Hoat Quy Hoach (lop)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputInt("##editNTKSL", &editNTKSoLop);
            if (editNTKSoLop < 1) editNTKSoLop = 1;
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "  -> Du kien: ~%d sinh vien/lop", editNTKChiTieu / editNTKSoLop);

            ImGui::Spacing();
            ImGui::Text("Diem San Toi Thieu (thang 30)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputFloat("##editNTKDS", &editNTKDiemSan, 0.25f, 1.0f, "%.2f");
            if (editNTKDiemSan < 0.0f) editNTKDiemSan = 0.0f;
            if (editNTKDiemSan > 30.0f) editNTKDiemSan = 30.0f;

            if (!editNTKError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", editNTKError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Luu Thay Doi##editNTK", ImVec2(130, 30))) {
                if (ql.capNhatChiTieuSoLopVaDiemSan(editNTKNam, editNTKMa, editNTKChiTieu, editNTKSoLop, editNTKDiemSan)) {
                    st.pagDiemChuan.resetToFirstPage();
                    st.pagDiemChuan.resetToFirstPage();
                    showEditNTKModal = false;
                    ImGui::CloseCurrentPopup();
                    showToast = true;
                    toastMsg = "Cap nhat chi tieu, so lop & diem san thanh cong! Da dong bo lai lop sinh hoat.";
                } else {
                    editNTKError = "Khong the cap nhat vao CSDL!";
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##editNTK", ImVec2(100, 30))) {
                showEditNTKModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: XEM NTK ====================
        if (showViewNTKModal) {
            ImGui::OpenPopup("Chi Tiet Chi Tieu & Diem Chuan");
        }
        if (ImGui::BeginPopupModal("Chi Tiet Chi Tieu & Diem Chuan", &showViewNTKModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THONG TIN CHI TIEU & DIEM CHUAN NGANH");
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::BulletText("Khoa / Nam Tuyen Sinh: %d (K%d)", viewNTKData.namTuyenSinh, viewNTKData.namTuyenSinh % 100);
            ImGui::BulletText("Ma Nganh             : %s", viewNTKData.maNganh.c_str());
            ImGui::BulletText("Ten Nganh            : %s", ql.layTenNganh(viewNTKData.maNganh).c_str());
            ImGui::BulletText("Khoa Dao Tao         : %s", ql.layTenKhoa(ql.layMaKhoaCuaNganh(viewNTKData.maNganh)).c_str());
            ImGui::BulletText("Chi Tieu Tuyen Sinh  : %d chi tieu", viewNTKData.chiTieu);
            ImGui::BulletText("So Lop Quy Hoach     : %d lop (~%d sv/lop)", viewNTKData.soLop, viewNTKData.chiTieu / (viewNTKData.soLop > 0 ? viewNTKData.soLop : 1));
            ImGui::BulletText("Diem San Toi Thieu   : %.2f diem", viewNTKData.diemSanToiThieu);
            if (viewNTKData.diemChuanChot > 0.0) {
                ImGui::BulletText("Diem Chuan Chot      : %.2f diem", viewNTKData.diemChuanChot);
            } else {
                ImGui::BulletText("Diem Chuan Chot      : Chua chot");
            }
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            if (ImGui::Button("Dong##viewNTK", ImVec2(100, 30))) {
                showViewNTKModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: THÊM TỈNH THÀNH ====================
        if (showAddTinhThanhModal) {
            ImGui::OpenPopup("Them Tinh / Thanh Pho Moi");
        }
        if (ImGui::BeginPopupModal("Them Tinh / Thanh Pho Moi", &showAddTinhThanhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THEM TINH / THANH PHO MOI");
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Tinh / Thanh (PK - VD: 48, 01)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addMaTT", addTinhThanhMa, sizeof(addTinhThanhMa));

            ImGui::Spacing();
            ImGui::Text("Ten Tinh / Thanh Pho*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addTenTT", addTinhThanhTen, sizeof(addTinhThanhTen));

            ImGui::Spacing();
            ImGui::Text("Phan Loai (VD: Thanh pho Trung uong, Tinh)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addLoaiTT", addTinhThanhLoai, sizeof(addTinhThanhLoai));

            if (!addTinhThanhError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", addTinhThanhError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Them Tinh Thanh", ImVec2(140, 30))) {
                string ma = Utils::trim(addTinhThanhMa);
                string ten = Utils::trim(addTinhThanhTen);
                string loai = Utils::trim(addTinhThanhLoai);
                if (ma.empty() || ten.empty()) {
                    addTinhThanhError = "Ma tinh va ten tinh khong duoc de trong!";
                } else if (ql.timViTriTinhThanh(ma) >= 0) {
                    addTinhThanhError = "Ma tinh thanh da ton tai!";
                } else {
                    TinhThanh tt(ma, ten, loai);
                    if (ql.themTinhThanh(tt)) {
                        st.pagTinhThanh.resetToFirstPage();
                        showAddTinhThanhModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Them tinh thanh thanh cong!";
                    } else {
                        addTinhThanhError = "Khong the them tinh thanh vao CSDL!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##addTT", ImVec2(100, 30))) {
                showAddTinhThanhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: XEM TỈNH THÀNH ====================
        if (showViewTinhThanhModal) {
            ImGui::OpenPopup("Chi Tiet Tinh / Thanh Pho");
        }
        if (ImGui::BeginPopupModal("Chi Tiet Tinh / Thanh Pho", &showViewTinhThanhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THONG TIN TINH / THANH PHO");
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::BulletText("Ma Tinh (PK)    : %s", viewTinhThanhData.maTinh.c_str());
            ImGui::BulletText("Ten Tinh / TP   : %s", viewTinhThanhData.tenTinh.c_str());
            ImGui::BulletText("Phan Loai       : %s", viewTinhThanhData.loai.c_str());
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            if (ImGui::Button("Dong##viewTT", ImVec2(100, 30))) {
                showViewTinhThanhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: THÊM GIỚI TÍNH ====================
        if (showAddGioiTinhModal) {
            ImGui::OpenPopup("Them Gioi Tinh Moi");
        }
        if (ImGui::BeginPopupModal("Them Gioi Tinh Moi", &showAddGioiTinhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THEM GIOI TINH MOI");
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Text("Ma Gioi Tinh (PK - VD: NAM, NU, KHAC)*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addMaGT", addGioiTinhMa, sizeof(addGioiTinhMa));

            ImGui::Spacing();
            ImGui::Text("Ten Hien Thi*:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addTenGT", addGioiTinhTen, sizeof(addGioiTinhTen));

            ImGui::Spacing();
            ImGui::Text("Ghi Chu Mo Ta:");
            ImGui::SetNextItemWidth(320);
            ImGui::InputText("##addDescGT", addGioiTinhDesc, sizeof(addGioiTinhDesc));

            if (!addGioiTinhError.empty()) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "[!] %s", addGioiTinhError.c_str());
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Them Gioi Tinh", ImVec2(130, 30))) {
                string ma = Utils::trim(addGioiTinhMa);
                string ten = Utils::trim(addGioiTinhTen);
                string desc = Utils::trim(addGioiTinhDesc);
                if (ma.empty() || ten.empty()) {
                    addGioiTinhError = "Ma va ten gioi tinh khong duoc de trong!";
                } else if (ql.timViTriGioiTinh(ma) >= 0) {
                    addGioiTinhError = "Ma gioi tinh da ton tai!";
                } else {
                    GioiTinh gt(ma, ten, desc);
                    if (ql.themGioiTinh(gt)) {
                        st.pagGioiTinh.resetToFirstPage();
                        showAddGioiTinhModal = false;
                        ImGui::CloseCurrentPopup();
                        showToast = true;
                        toastMsg = "Them gioi tinh thanh cong!";
                    } else {
                        addGioiTinhError = "Khong the them gioi tinh vao CSDL!";
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Huy Bo##addGT", ImVec2(100, 30))) {
                showAddGioiTinhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ==================== MODAL: XEM GIỚI TÍNH ====================
        if (showViewGioiTinhModal) {
            ImGui::OpenPopup("Chi Tiet Gioi Tinh");
        }
        if (ImGui::BeginPopupModal("Chi Tiet Gioi Tinh", &showViewGioiTinhModal, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "THONG TIN GIOI TINH");
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::BulletText("Ma Gioi Tinh (PK): %s", viewGioiTinhData.maGioiTinh.c_str());
            ImGui::BulletText("Ten Hien Thi     : %s", viewGioiTinhData.tenGioiTinh.c_str());
            ImGui::BulletText("Mo Ta            : %s", viewGioiTinhData.moTa.c_str());
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            if (ImGui::Button("Dong##viewGT", ImVec2(100, 30))) {
                showViewGioiTinhModal = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
}
