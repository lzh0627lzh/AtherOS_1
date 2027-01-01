# AtherOS
A command-line simulator written in C++ for Windows.

> 这是一个自研控制台模拟系统，支持命令解析、密码管理等功能。

## Environment
- OS: Windows 10 / Windows 11
- Compiler: MSYS2 GCC / MinGW GCC
- C++ Standard: C++17
- Dependency: nlohmann/json

## Build

```bash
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
```

## Version
AtherOS 1

1.1.2(2701.1120)

2027/1/1

## Notice
This is a simulation project, NOT a real operating system kernel.

## Author
lzh0627lzh