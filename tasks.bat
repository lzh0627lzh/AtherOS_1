@echo off
chcp 65001 >nul
echo 开始编译

for /r %%f in (*.cpp) do (
    echo.
    echo [编译] %%f
    g++ "%%f" -o "%%~dpnf.exe" -std=c++17
    if %errorlevel% equ 0 (
        echo 编译成功: %%~nf.exe
    ) else (
        echo 编译失败: %%f
    )
)

echo.
echo ===== 全部编译流程结束 =====
pause
