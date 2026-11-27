#include "frontend/components/dungchung/ConfirmDeleteModal.h"
#include "frontend/AppUIState.h"
#include "imgui.h"
#include <string>

using namespace std;

void RenderConfirmDeleteModal(QuanLyThiSinh& ql, AppUIState& st) {
    if (st.showConfirmDeleteModal) {
        ImGui::OpenPopup("Xac Nhan Xoa Du Lieu");
    }
    if (ImGui::BeginPopupModal("Xac Nhan Xoa Du Lieu", &st.showConfirmDeleteModal, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "[!] CANH BAO: XAC NHAN XOA DU LIEU");
        ImGui::Separator();
        ImGui::Spacing();
        ImGui::Text("Ban co chac chan muon xoa ban ghi nay khong?");
        ImGui::Spacing();
        if (!st.deleteTargetTitle.empty()) {
            ImGui::BulletText("Doi tuong: %s", st.deleteTargetTitle.c_str());
        }
        if (!st.deleteTargetDesc.empty()) {
            ImGui::BulletText("Chi tiet : %s", st.deleteTargetDesc.c_str());
        }
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.95f, 0.75f, 0.30f, 1.0f), "Thao tac nay khong the hoan tac!");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.20f, 0.20f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.90f, 0.28f, 0.28f, 1.0f));
        if (ImGui::Button("XAC NHAN XOA##cfmDel", ImVec2(140, 30))) {
            bool ok = false;
            string okMsg = "Da xoa ban ghi thanh cong!";
            string failMsg = "Khong the xoa ban ghi do dang co du lieu rang buoc!";

            switch (st.deleteTargetType) {
                case DEL_KHOA:
                    ok = ql.xoaKhoa(st.deleteTargetKey);
                    okMsg = "Da xoa khoa " + st.deleteTargetKey + " thanh cong!";
                    failMsg = "Khong the xoa khoa " + st.deleteTargetKey + " vi dang co nganh dao tao truc thuoc!";
                    break;
                case DEL_NGANH:
                    ok = ql.xoaDanhMucNganh(st.deleteTargetKey);
                    okMsg = "Da xoa nganh " + st.deleteTargetKey + " va chi tieu lien quan thanh cong!";
                    failMsg = "Khong the xoa nganh " + st.deleteTargetKey + " vi dang co nguyen vong hoac thi sinh dang ky!";
                    break;
                case DEL_NTK:
                    ok = ql.xoaNganhTheoKhoaHoc(st.deleteTargetNam, st.deleteTargetKey);
                    okMsg = "Da xoa chi tieu nganh " + st.deleteTargetKey + " (Khoa " + to_string(st.deleteTargetNam) + ")!";
                    failMsg = "Khong the xoa chi tieu nganh nay!";
                    break;
                case DEL_TINHTHANH:
                    ok = ql.xoaTinhThanh(st.deleteTargetKey);
                    okMsg = "Da xoa tinh/thanh pho " + st.deleteTargetKey + " thanh cong!";
                    failMsg = "Khong the xoa tinh/thanh pho " + st.deleteTargetKey + " vi dang co thi sinh thuoc tinh nay!";
                    break;
                case DEL_GIOITINH:
                    ok = ql.xoaGioiTinh(st.deleteTargetKey);
                    okMsg = "Da xoa gioi tinh " + st.deleteTargetKey + " thanh cong!";
                    failMsg = "Khong the xoa gioi tinh " + st.deleteTargetKey + " vi dang co thi sinh su dung!";
                    break;
                case DEL_THISINH:
                    ok = ql.xoaThiSinh(st.deleteTargetKey);
                    okMsg = "Da xoa ho so thi sinh " + st.deleteTargetKey + " thanh cong!";
                    failMsg = "Khong the xoa ho so thi sinh " + st.deleteTargetKey + "!";
                    break;
                default:
                    break;
            }

            st.notify(ok ? okMsg : failMsg);
            st.showConfirmDeleteModal = false;
            st.deleteTargetType = DEL_NONE;
            ImGui::CloseCurrentPopup();
        }
        ImGui::PopStyleColor(2);

        ImGui::SameLine();
        if (ImGui::Button("Huy Bo##cfmDel", ImVec2(100, 30))) {
            st.showConfirmDeleteModal = false;
            st.deleteTargetType = DEL_NONE;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}
