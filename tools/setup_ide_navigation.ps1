# ==============================================================================
# Script tu dong cau hinh dieu huong code (Ctrl + Chuot trai / Go to Definition)
# cho Antigravity IDE / VS Code voi extension clangd tren moi may Windows.
# Cach dung: Mo Terminal tai thu muc pbl2_MySQL va chay:
#   powershell -ExecutionPolicy Bypass -File .\tools\setup_ide_navigation.ps1
# ==============================================================================

$ErrorActionPreference = "Stop"

$projectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$projectRootSlash = $projectRoot -replace '\\', '/'

# 1. Tu dong tim thu muc MinGW64 (Dev-Cpp hoac trong PATH)
$mingwCandidates = @(
    "C:\Program Files (x86)\Dev-Cpp\MinGW64",
    "C:\Program Files\Dev-Cpp\MinGW64",
    "C:\Dev-Cpp\MinGW64",
    "D:\Dev-Cpp\MinGW64"
)

$mingwRoot = $null
foreach ($c in $mingwCandidates) {
    if (Test-Path (Join-Path $c "bin\g++.exe")) {
        $mingwRoot = $c
        break
    }
}
if (-not $mingwRoot) {
    $gppCmd = Get-Command g++.exe -ErrorAction SilentlyContinue
    if ($gppCmd) {
        $mingwRoot = Split-Path -Parent (Split-Path -Parent $gppCmd.Source)
    }
}
if (-not $mingwRoot) {
    Write-Error "Khong tim thay MinGW64 (g++.exe). Hay cai Dev-Cpp hoac them MinGW64\bin vao PATH."
    exit 1
}
$mingwRootSlash = $mingwRoot -replace '\\', '/'

# Tim phien ban GCC trong lib\gcc\x86_64-w64-mingw32\*
$gccBase = Join-Path $mingwRoot "lib\gcc\x86_64-w64-mingw32"
$gccVerDir = Get-ChildItem -Path $gccBase -Directory -ErrorAction SilentlyContinue | Select-Object -First 1
if (-not $gccVerDir) {
    Write-Error "Khong tim thay thu muc phien ban GCC trong $gccBase"
    exit 1
}
$gccVer = $gccVerDir.Name

# 2. Tu dong tim thu muc include cua MySQL trong Laragon
$mysqlInclude = $null
$laragonMySqlDirs = Get-ChildItem -Path "C:\laragon\bin\mysql" -Directory -ErrorAction SilentlyContinue | Sort-Object Name -Descending
foreach ($d in $laragonMySqlDirs) {
    $inc = Join-Path $d.FullName "include"
    if (Test-Path (Join-Path $inc "mysql.h")) {
        $mysqlInclude = $inc
        break
    }
}
if (-not $mysqlInclude) {
    Write-Warning "Khong tim thay C:\laragon\bin\mysql\*\include\mysql.h. Se bo qua -I MySQL."
}
$mysqlIncludeSlash = if ($mysqlInclude) { $mysqlInclude -replace '\\', '/' } else { "" }

# 3. Sinh file compile_commands.json cho toan bo file .cpp trong du an
$cppFiles = @()
if (Test-Path (Join-Path $projectRoot "main.cpp")) {
    $cppFiles += Get-Item (Join-Path $projectRoot "main.cpp")
}
foreach ($sub in @("backend", "frontend", "vendor\imgui")) {
    $subPath = Join-Path $projectRoot $sub
    if (Test-Path $subPath) {
        $cppFiles += Get-ChildItem -Path $subPath -Recurse -Filter "*.cpp" -File
    }
}

$entries = @()
$gppSlash = "$mingwRootSlash/bin/g++.exe"
$mysqlFlag = if ($mysqlIncludeSlash) { " -I`"$mysqlIncludeSlash`"" } else { "" }

foreach ($f in $cppFiles) {
    $fullSlash = $f.FullName -replace '\\', '/'
    $relSlash = $fullSlash.Substring($projectRootSlash.Length + 1)
    $entries += [ordered]@{
        directory = $projectRootSlash
        file      = $fullSlash
        command   = "`"$gppSlash`" -std=c++11 -I. -Ivendor/imgui$mysqlFlag -c $relSlash"
    }
}

$utf8NoBom = New-Object System.Text.UTF8Encoding $false
$compileDbPath = Join-Path $projectRoot "compile_commands.json"
$jsonText = $entries | ConvertTo-Json -Depth 3
[System.IO.File]::WriteAllText($compileDbPath, $jsonText, $utf8NoBom)

# 4. Sinh file .clangd (tranh loi gia header GCC/MinGW64 voi Clang)
$clangdContent = @"
CompileFlags:
  Add:
    - "--target=x86_64-w64-mingw32"
    - "-std=c++11"
    - "-D__FLOAT_H"
    - "-isystem$mingwRootSlash/lib/gcc/x86_64-w64-mingw32/$gccVer/include/c++"
    - "-isystem$mingwRootSlash/lib/gcc/x86_64-w64-mingw32/$gccVer/include/c++/x86_64-w64-mingw32"
    - "-isystem$mingwRootSlash/lib/gcc/x86_64-w64-mingw32/$gccVer/include/c++/backward"
    - "-idirafter$mingwRootSlash/x86_64-w64-mingw32/include"
Diagnostics:
  Suppress:
    - builtin_definition
"@

$clangdPath = Join-Path $projectRoot ".clangd"
[System.IO.File]::WriteAllText($clangdPath, $clangdContent, $utf8NoBom)

Write-Host "[OK] Da tao compile_commands.json ($($entries.Count) file .cpp) va .clangd!" -ForegroundColor Green
Write-Host "  - MinGW64 : $mingwRoot (GCC $gccVer)"
if ($mysqlInclude) { Write-Host "  - MySQL   : $mysqlInclude" }
Write-Host ""
Write-Host "Buoc tiep theo trong IDE:" -ForegroundColor Cyan
Write-Host "  1. Cai extension 'clangd' (llvm-vs-code-extensions.vscode-clangd) neu chua cai."
Write-Host "  2. Nhan Ctrl + Shift + P -> go 'clangd: Restart language server' -> Enter."
