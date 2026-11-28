@echo off
chcp 65001 > nul
cls
echo ==============================================================================
echo          CHUONG TRINH BIEN DICH VA CHAY - DO AN PBL2 (DE TAI 24)
echo     [ Kien truc 10 Bang 3NF + Thin Controller / Fat Service + Dear ImGui / Console ]
echo ==============================================================================
echo.

:: Kiem tra duong dan MySQL include trong Laragon
set "MYSQL_INC=C:\laragon\bin\mysql\mysql-8.4.3-winx64\include"
if not exist "%MYSQL_INC%\mysql.h" (
    if exist "C:\laragon\bin\mysql\mysql-8.0\include\mysql.h" set "MYSQL_INC=C:\laragon\bin\mysql\mysql-8.0\include"
    if exist "C:\Program Files\MySQL\MySQL Server 8.0\include\mysql.h" set "MYSQL_INC=C:\Program Files\MySQL\MySQL Server 8.0\include"
)

:: Kiem tra trinh bien dich g++ trong PATH
where g++ >nul 2>nul
if %ERRORLEVEL% equ 0 (
    set CXX=g++
    goto COMPILE
)

:: Kiem tra cac duong dan Dev-Cpp va MinGW pho bien
if exist "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" (
    set "CXX=C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe"
    goto COMPILE
)
if exist "C:\Program Files\Dev-Cpp\MinGW64\bin\g++.exe" (
    set "CXX=C:\Program Files\Dev-Cpp\MinGW64\bin\g++.exe"
    goto COMPILE
)
if exist "C:\Dev-Cpp\MinGW64\bin\g++.exe" (
    set "CXX=C:\Dev-Cpp\MinGW64\bin\g++.exe"
    goto COMPILE
)
if exist "C:\MinGW\bin\g++.exe" (
    set "CXX=C:\MinGW\bin\g++.exe"
    goto COMPILE
)
if exist "C:\msys64\mingw64\bin\g++.exe" (
    set "CXX=C:\msys64\mingw64\bin\g++.exe"
    goto COMPILE
)
if exist "C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" (
    set "CXX=C:\Program Files\CodeBlocks\MinGW\bin\g++.exe"
    goto COMPILE
)

echo [LOI] Khong tim thay trinh bien dich g++ tren may tinh!
echo.
pause
exit /b 1

:COMPILE
:: Trich xuat thu muc bin va them vao PATH de trinh bien dich tim thay cac DLL
for %%F in ("%CXX%") do set "COMPILER_BIN=%%~dpF"
set "PATH=%COMPILER_BIN%;%PATH%"

echo [*] Trinh bien dich : %CXX%
echo [*] Thu vien MySQL  : %MYSQL_INC%
echo [*] Dang bien dich toan bo ma nguon (Backend 10 Bang 3NF, MySQL C API, Frontend ImGui DX9 / Console)...
echo.

"%CXX%" -std=c++11 -O2 -I. -Ivendor/imgui -I"%MYSQL_INC%" ^
    backend\config\MySQLConnector.cpp ^
    backend\common\Utils.cpp ^
    backend\entity\Nguoi.cpp backend\entity\ThiSinh.cpp ^
    backend\service\TinhThanhService.cpp ^
    backend\service\GioiTinhService.cpp ^
    backend\service\KhoaService.cpp ^
    backend\service\DanhMucNganhService.cpp ^
    backend\service\NganhTheoKhoaHocService.cpp ^
    backend\service\CauHinhService.cpp ^
    backend\service\NguyenVongService.cpp ^
    backend\service\ThiSinhService.cpp ^
    backend\service\XetTuyenService.cpp ^
    backend\service\BaoCaoService.cpp ^
    backend\controller\QuanLyThiSinh.cpp ^
    frontend\ConsoleUI.cpp frontend\AppGUI.cpp ^
    frontend\components\dungchung\FormControls.cpp ^
    frontend\components\dungchung\CommonTable.cpp ^
    frontend\components\dungchung\SidebarComponent.cpp ^
    frontend\components\dungchung\ConfirmDeleteModal.cpp ^
    frontend\components\views\hoso\HoSoThiSinhView.cpp ^
    frontend\components\views\hoso\ThiSinhModals.cpp ^
    frontend\components\views\xettuyen\AdmissionHeader.cpp ^
    frontend\components\views\xettuyen\DiemChuanView.cpp ^
    frontend\components\views\xettuyen\TanSinhVienView.cpp ^
    frontend\components\views\xettuyen\ThuKhoaPhoDiemView.cpp ^
    frontend\components\views\danhmuc\KhoaView.cpp ^
    frontend\components\views\danhmuc\DanhMucNganhView.cpp ^
    frontend\components\views\danhmuc\TinhThanhView.cpp ^
    frontend\components\views\danhmuc\GioiTinhView.cpp ^
    frontend\components\views\danhmuc\CauHinhView.cpp ^
    frontend\components\views\danhmuc\DanhMucModals.cpp ^
    vendor\imgui\imgui.cpp vendor\imgui\imgui_draw.cpp vendor\imgui\imgui_tables.cpp ^
    vendor\imgui\imgui_widgets.cpp vendor\imgui\imgui_impl_win32.cpp vendor\imgui\imgui_impl_dx9.cpp ^
    main.cpp ^
    -L. -lmysql -ld3d9 -lgdi32 -ldwmapi -o QuanLyThiSinh_PBL2.exe

if %ERRORLEVEL% equ 0 (
    echo.
    echo ==============================================================================
    echo [THANH CONG] Da bien dich xong file chuong trinh: QuanLyThiSinh_PBL2.exe
    echo ==============================================================================
    echo.
    if "%~1"=="--no-run" exit /b 0
    if "%~1"=="--build-only" exit /b 0
    if "%~1"=="build" exit /b 0

    echo [1] Chay che do Giao dien Do hoa (Dear ImGui DirectX 9)
    echo [2] Chay che do Console UTF-8 dieu huong bang phim mui ten
    echo.
    set /p choice="Nhap lua chon cua ban (1 hoac 2, mac dinh 1): "
    if "%choice%"=="2" (
        QuanLyThiSinh_PBL2.exe --console
    ) else (
        start QuanLyThiSinh_PBL2.exe
    )
) else (
    echo.
    echo [LOI] Qua trinh bien dich that bai! Vui long kiem tra lai ma nguon.
    echo.
    if "%~1"=="--no-run" exit /b 1
    if "%~1"=="--build-only" exit /b 1
    if "%~1"=="build" exit /b 1
    pause
)
