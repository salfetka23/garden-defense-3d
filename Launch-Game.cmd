@echo off
setlocal
cd /d "%~dp0"
if exist "%~dp0Release\Windows\plantvssombie.exe" (
 start "" "%~dp0Release\Windows\plantvssombie.exe" -windowed -ResX=1600 -ResY=900
 exit /b 0
)
if exist "C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" (
 start "" "C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "%~dp0plantvssombie.uproject" /Game/Garden/Maps/Garden -game -windowed -ResX=1600 -ResY=900
 exit /b 0
)
echo Game build was not found. Read README_RU.md.
pause
