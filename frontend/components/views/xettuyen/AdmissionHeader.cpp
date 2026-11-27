#include "frontend/components/views/xettuyen/AdmissionHeader.h"
#include "frontend/components/dungchung/CommonTable.h"
#include "frontend/components/dungchung/FormControls.h"
#include "backend/common/Utils.h"
#include "backend/config/Constants.h"
#include "imgui.h"
#include <cstdio>
#include <string>
using namespace std;

void RenderAdmissionHeader(QuanLyThiSinh& ql, AppUIState& st) {
    auto& sortCol = st.sortCol; auto& sortAsc = st.sortAsc; auto& currentPage = st.currentPage;
    auto& showToast = st.showToast; auto& toastMsg = st.toastMsg;

    int namHienHanh = ql.getNamTuyenSinhHienHanh();
    bool isCurrentYear = (st.filterXetTuyenNam == namHienHanh);

    ImGui::Spacing();

    // Thanh điều khiển Xét tuyển Tuyển sinh DUT (kèm bộ lọc Năm & cơ chế Read-only cho khóa cũ)
    ImGui::BeginChild("AdmissionControlHeader", ImVec2(0, 82), true);
    {
        if (st.filterXetTuyenNam == 0) {
            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "QUY TRINH XET TUYEN DA NGUYEN VONG & CHOT DIEM CHUAN DUT (TAT CA CAC KHOA):");
        } else {
            ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "QUY TRINH XET TUYEN DA NGUYEN VONG & CHOT DIEM CHUAN DUT (KHOA %d):", st.filterXetTuyenNam);
        }

        ImGui::Spacing();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("Nam tuyen sinh:");
        ImGui::SameLine();
        if (RenderYearPickerButton("XetTuyenYearPickerPopup", st.filterXetTuyenNam, namHienHanh, true)) {
            st.pagDiemChuan.currentPage = 1;
            st.pagTanSV.currentPage = 1;
            isCurrentYear = (st.filterXetTuyenNam == namHienHanh);
        }

        ImGui::SameLine(0, 18);
        if (isCurrentYear) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.60f, 0.35f, 1.0f));
            if (ImGui::Button("[ >> CHAY XET TUYEN & CHOT DIEM CHUAN DUT << ]", ImVec2(380, 28))) {
                ql.chayThuatToanXetTuyenVaChotDiemChuan(namHienHanh);
                sortCol = 10;   // Tự động sắp xếp theo cột Tổng điểm
                sortAsc = false; // Điểm cao nhất từ trên xuống dưới
                currentPage = 1;
                showToast = true;
                toastMsg = "Da xet tuyen, chot diem chuan va cap MSSV DUT thanh cong!";
            }
            ImGui::PopStyleColor();
        } else {
            ImGui::AlignTextToFramePadding();
            ImGui::TextColored(ImVec4(0.95f, 0.72f, 0.30f, 1.0f),
                "[!] Che do chi xem lich su (Nam hien hanh: %d - Khong the chinh sua hoac chay xet tuyen)", namHienHanh);
        }
    }
    ImGui::EndChild();
    ImGui::Spacing();
}
