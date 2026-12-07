@echo off
setlocal
cd /d "%~dp0"
start "" "%~dp0Release\Windows\plantvssombie.exe" -dx12 -GardenRTX -GardenDLSSQuality -GardenQuality=2 -windowed -ResX=2560 -ResY=1440
