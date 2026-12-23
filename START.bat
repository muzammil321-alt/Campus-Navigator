@echo off
REM Campus Navigator - opens the premium GUI (no install, no server needed)
cd /d %~dp0
start "" "gui\index.html"
echo Campus Navigator GUI opened in your browser.
echo For the C++ console version, see README.md (g++ command).
pause
