#include "frontend/AppGUI.h"
#include "backend/config/Constants.h"
#include "frontend/AppUIState.h"
#include "frontend/components/dungchung/SidebarComponent.h"
#include "frontend/components/dungchung/ConfirmDeleteModal.h"
#include "frontend/components/views/hoso/HoSoThiSinhView.h"
#include "frontend/components/views/hoso/ThiSinhModals.h"
#include "frontend/components/views/xettuyen/AdmissionHeader.h"
#include "frontend/components/views/xettuyen/DiemChuanView.h"
#include "frontend/components/views/xettuyen/TanSinhVienView.h"
#include "frontend/components/views/xettuyen/ThuKhoaPhoDiemView.h"
#include "frontend/components/views/danhmuc/KhoaView.h"
#include "frontend/components/views/danhmuc/DanhMucNganhView.h"
#include "frontend/components/views/danhmuc/TinhThanhView.h"
#include "frontend/components/views/danhmuc/GioiTinhView.h"
#include "frontend/components/views/danhmuc/CauHinhView.h"
#include "frontend/components/views/danhmuc/DanhMucModals.h"

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx9.h"

#include <d3d9.h>
#include <tchar.h>
#include <windows.h>

using namespace std;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

static LPDIRECT3D9              g_pD3D = nullptr;
static LPDIRECT3DDEVICE9        g_pd3dDevice = nullptr;
static bool                     g_DeviceLost = false;
static UINT                     g_ResizeWidth = 0, g_ResizeHeight = 0;
static D3DPRESENT_PARAMETERS    g_d3dpp = {};

static bool CreateDeviceD3D(HWND hWnd);
static void CleanupDeviceD3D();
static void ResetDevice();
static LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

static void SetupModernDarkTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 0.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 4.0f;
    style.PopupRounding = 6.0f;
    style.ScrollbarRounding = 6.0f;
    style.GrabRounding = 4.0f;
    style.TabRounding = 5.0f;
    style.WindowPadding = ImVec2(12, 12);
    style.FramePadding = ImVec2(8, 5);
    style.ItemSpacing = ImVec2(8, 6);

    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]           = ImVec4(0.09f, 0.11f, 0.14f, 1.00f);
    colors[ImGuiCol_ChildBg]            = ImVec4(0.11f, 0.14f, 0.18f, 1.00f);
    colors[ImGuiCol_PopupBg]            = ImVec4(0.12f, 0.15f, 0.20f, 0.98f);
    colors[ImGuiCol_Border]             = ImVec4(0.22f, 0.27f, 0.35f, 0.65f);
    colors[ImGuiCol_FrameBg]            = ImVec4(0.16f, 0.20f, 0.26f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]     = ImVec4(0.22f, 0.28f, 0.36f, 1.00f);
    colors[ImGuiCol_FrameBgActive]      = ImVec4(0.26f, 0.34f, 0.44f, 1.00f);
    colors[ImGuiCol_TitleBg]            = ImVec4(0.07f, 0.09f, 0.12f, 1.00f);
    colors[ImGuiCol_TitleBgActive]      = ImVec4(0.11f, 0.18f, 0.28f, 1.00f);
    colors[ImGuiCol_Button]             = ImVec4(0.18f, 0.42f, 0.72f, 1.00f);
    colors[ImGuiCol_ButtonHovered]      = ImVec4(0.24f, 0.52f, 0.85f, 1.00f);
    colors[ImGuiCol_ButtonActive]       = ImVec4(0.14f, 0.36f, 0.64f, 1.00f);
    colors[ImGuiCol_Header]             = ImVec4(0.20f, 0.40f, 0.68f, 0.72f);
    colors[ImGuiCol_HeaderHovered]      = ImVec4(0.26f, 0.44f, 0.70f, 0.65f);
    colors[ImGuiCol_HeaderActive]       = ImVec4(0.22f, 0.46f, 0.76f, 0.90f);
    colors[ImGuiCol_TableHeaderBg]      = ImVec4(0.15f, 0.20f, 0.28f, 1.00f);
    colors[ImGuiCol_TableBorderStrong]  = ImVec4(0.24f, 0.30f, 0.38f, 1.00f);
    colors[ImGuiCol_TableBorderLight]   = ImVec4(0.18f, 0.22f, 0.28f, 0.75f);
    colors[ImGuiCol_TableRowBg]         = ImVec4(0.11f, 0.14f, 0.18f, 1.00f);
    colors[ImGuiCol_TableRowBgAlt]      = ImVec4(0.13f, 0.16f, 0.21f, 1.00f);
    colors[ImGuiCol_Tab]                = ImVec4(0.14f, 0.18f, 0.24f, 1.00f);
    colors[ImGuiCol_TabHovered]         = ImVec4(0.22f, 0.44f, 0.72f, 1.00f);
    colors[ImGuiCol_TabActive]          = ImVec4(0.18f, 0.42f, 0.72f, 1.00f);
}

int AppGUI::run(QuanLyThiSinh& ql) {
    WNDCLASSEXW wc = { sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"PBL2_ImGui_DX9", nullptr };
    ::RegisterClassExW(&wc);

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int winW = (screenW > 1360) ? 1280 : (screenW - 60);
    int winH = (screenH > 820) ? 760 : (screenH - 60);
    int posX = (screenW - winW) / 2;
    int posY = (screenH - winH) / 2;

    HWND hwnd = ::CreateWindowW(wc.lpszClassName,
        L"HE THONG QUAN LY THI SINH TUYEN SINH DAI HOC - PBL2 (DE TAI 24)",
        WS_OVERLAPPEDWINDOW, posX, posY, winW, winH,
        nullptr, nullptr, wc.hInstance, nullptr);

    if (!CreateDeviceD3D(hwnd)) {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    SetupModernDarkTheme();

    ImFont* font = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\segoeui.ttf", 18.0f, nullptr, io.Fonts->GetGlyphRangesVietnamese());
    if (!font) font = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 17.0f, nullptr, io.Fonts->GetGlyphRangesVietnamese());
    if (!font) io.Fonts->AddFontDefault();

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX9_Init(g_pd3dDevice);

    AppUIState st;
    st.initFromBackend(ql);

    bool done = false;
    while (!done) {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT) done = true;
        }
        if (done) break;

        if (g_DeviceLost) {
            HRESULT hr = g_pd3dDevice->TestCooperativeLevel();
            if (hr == D3DERR_DEVICELOST) { ::Sleep(10); continue; }
            if (hr == D3DERR_DEVICENOTRESET) ResetDevice();
            g_DeviceLost = false;
        }

        if (g_ResizeWidth != 0 && g_ResizeHeight != 0) {
            g_d3dpp.BackBufferWidth = g_ResizeWidth;
            g_d3dpp.BackBufferHeight = g_ResizeHeight;
            g_ResizeWidth = g_ResizeHeight = 0;
            ResetDevice();
        }

        ImGui_ImplDX9_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGuiWindowFlags winFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                                    ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::Begin("MainPanel", nullptr, winFlags);

        // 1. HEADER BAR
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.12f, 0.16f, 0.24f, 1.0f));
        ImGui::BeginChild("HeaderBar", ImVec2(0, SidebarUI::HEADER_HEIGHT), true);
        {
            ImGui::TextColored(ImVec4(0.35f, 0.75f, 1.0f, 1.0f), "%s", ql.getTenTruong().c_str());
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.35f, 1.0f), "PBL2 (DE TAI 24): HE THONG QUAN LY THI SINH TUYEN SINH DAI HOC");
            if (ql.isMySQLConnected()) {
                ImGui::SameLine(ImGui::GetWindowWidth() - 460);
                ImGui::TextColored(ImVec4(0.2f, 0.95f, 0.4f, 1.0f), "[ * MySQL 8.4: Connected ]");
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.70f, 0.80f, 0.90f, 1.0f), "[ 3NF 10 Bang ]");
            } else {
                ImGui::SameLine(ImGui::GetWindowWidth() - 480);
                ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.35f, 1.0f), "[ o MySQL: Offline ]");
                ImGui::SameLine();
                if (ImGui::SmallButton("Ket noi lai##Hdr")) {
                    if (ql.ketNoiMySQL()) ql.dongBoTuMySQL();
                }
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0.70f, 0.80f, 0.90f, 1.0f), "[ Cache File ]");
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleColor();
        ImGui::Spacing();

        // 2. SIDEBAR + CONTENT AREA
        RenderSidebar(st.activePage, st.sidebarCollapsed);
        ImGui::SameLine();

        ImGui::BeginChild("ContentArea", ImVec2(0, 0), false);
        {
            switch (st.activePage) {
                case PAGE_HOSO_THISINH:
                    RenderHoSoThiSinhView(ql, st);
                    break;
                case PAGE_XETTUYEN_DIEMCHUAN:
                    RenderAdmissionHeader(ql, st);
                    RenderDiemChuanView(ql, st);
                    break;
                case PAGE_XETTUYEN_TANSV:
                    RenderAdmissionHeader(ql, st);
                    RenderTanSinhVienView(ql, st);
                    break;
                case PAGE_XETTUYEN_THUKHOA:
                    RenderAdmissionHeader(ql, st);
                    RenderThuKhoaPhoDiemView(ql, st);
                    break;
                case PAGE_DM_KHOA:
                    RenderKhoaView(ql, st);
                    break;
                case PAGE_DM_NGANH:
                    RenderDanhMucNganhView(ql, st);
                    break;
                case PAGE_DM_TINHTHANH:
                    RenderTinhThanhView(ql, st);
                    break;
                case PAGE_DM_GIOITINH:
                    RenderGioiTinhView(ql, st);
                    break;
                case PAGE_DM_CAUHINH:
                    RenderCauHinhView(ql, st);
                    break;
            }
        }
        ImGui::EndChild();

        // 3. MODALS
        RenderThiSinhModals(ql, st);
        RenderDanhMucModals(ql, st);
        RenderConfirmDeleteModal(ql, st);

        // 4. TOAST NOTIFICATION
        if (st.showToast) {
            ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - 380, 20));
            ImGui::SetNextWindowSize(ImVec2(360, 50));
            ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.10f, 0.35f, 0.22f, 0.95f));
            ImGui::Begin("ToastNotify", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::TextWrapped("%s", st.toastMsg.c_str());
            ImGui::End();
            ImGui::PopStyleColor();

            st.toastTimer += io.DeltaTime;
            if (st.toastTimer > 3.0f) {
                st.showToast = false;
                st.toastTimer = 0.0f;
            }
        }

        ImGui::End();
        ImGui::EndFrame();

        g_pd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
        g_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        g_pd3dDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        D3DCOLOR clear_col_dx = D3DCOLOR_RGBA(24, 28, 36, 255);
        g_pd3dDevice->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, clear_col_dx, 1.0f, 0);
        if (g_pd3dDevice->BeginScene() >= 0) {
            ImGui::Render();
            ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
            g_pd3dDevice->EndScene();
        }
        HRESULT result = g_pd3dDevice->Present(nullptr, nullptr, nullptr, nullptr);
        if (result == D3DERR_DEVICELOST) g_DeviceLost = true;
    }

    ImGui_ImplDX9_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 0;
}

static bool CreateDeviceD3D(HWND hWnd) {
    if ((g_pD3D = Direct3DCreate9(D3D_SDK_VERSION)) == nullptr) return false;
    ZeroMemory(&g_d3dpp, sizeof(g_d3dpp));
    g_d3dpp.Windowed = TRUE;
    g_d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    g_d3dpp.BackBufferFormat = D3DFMT_UNKNOWN;
    g_d3dpp.EnableAutoDepthStencil = TRUE;
    g_d3dpp.AutoDepthStencilFormat = D3DFMT_D16;
    g_d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    if (g_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd,
                             D3DCREATE_HARDWARE_VERTEXPROCESSING, &g_d3dpp, &g_pd3dDevice) < 0)
        return false;
    return true;
}

static void CleanupDeviceD3D() {
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
    if (g_pD3D) { g_pD3D->Release(); g_pD3D = nullptr; }
}

static void ResetDevice() {
    ImGui_ImplDX9_InvalidateDeviceObjects();
    HRESULT hr = g_pd3dDevice->Reset(&g_d3dpp);
    if (hr == D3DERR_INVALIDCALL) IM_ASSERT(0);
    ImGui_ImplDX9_CreateDeviceObjects();
}

static LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam)) return true;
    switch (msg) {
        case WM_SIZE:
            if (wParam == SIZE_MINIMIZED) return 0;
            g_ResizeWidth = (UINT)LOWORD(lParam);
            g_ResizeHeight = (UINT)HIWORD(lParam);
            return 0;
        case WM_SYSCOMMAND:
            if ((wParam & 0xfff0) == SC_KEYMENU) return 0;
            break;
        case WM_DESTROY:
            ::PostQuitMessage(0);
            return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}
