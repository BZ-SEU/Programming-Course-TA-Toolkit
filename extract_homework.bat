@echo off
chcp 65001 >nul
echo === 学生作业一键解压工具 ===
echo.

if "%1"=="" (
    echo 使用方法: extract_homework.bat ^<作业代号^>
    echo 示例: extract_homework.bat Proj01
    echo.
    pause
    exit /b 1
)

echo 正在解压作业: %1
echo.

python homework_extract.py %1

if %errorlevel% equ 0 (
    echo.
    echo 解压完成！
) else (
    echo.
    echo 解压失败！
)

echo.
pause