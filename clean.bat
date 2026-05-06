@echo off
chcp 65001 >nul 2>&1

echo ========================================
echo   STM32F103C8T6 Clean
echo ========================================
echo.

set "BUILD_DIR=build\STM32F103C8"

if exist "%BUILD_DIR%\" (
    echo [Clean] Removing intermediate files...

    if exist "%BUILD_DIR%\.obj\" rmdir /s /q "%BUILD_DIR%\.obj\" 2>nul
    if exist "%BUILD_DIR%\*.axf" del /q "%BUILD_DIR%\*.axf" 2>nul
    if exist "%BUILD_DIR%\*.hex" del /q "%BUILD_DIR%\*.hex" 2>nul
    if exist "%BUILD_DIR%\*.bin" del /q "%BUILD_DIR%\*.bin" 2>nul
    if exist "%BUILD_DIR%\*.map" del /q "%BUILD_DIR%\*.map" 2>nul
    if exist "%BUILD_DIR%\*.htm" del /q "%BUILD_DIR%\*.htm" 2>nul
    if exist "%BUILD_DIR%\*.lnp" del /q "%BUILD_DIR%\*.lnp" 2>nul
    if exist "%BUILD_DIR%\*.s19" del /q "%BUILD_DIR%\*.s19" 2>nul
    if exist "%BUILD_DIR%\*.objlist" del /q "%BUILD_DIR%\*.objlist" 2>nul
    if exist "%BUILD_DIR%\*.log" del /q "%BUILD_DIR%\*.log" 2>nul
    if exist "%BUILD_DIR%\*.jlink" del /q "%BUILD_DIR%\*.jlink" 2>nul
    if exist "%BUILD_DIR%\*.old" del /q "%BUILD_DIR%\*.old" 2>nul
    if exist "%BUILD_DIR%\*.view" del /q "%BUILD_DIR%\*.view" 2>nul
    if exist "%BUILD_DIR%\.cache\" rmdir /s /q "%BUILD_DIR%\.cache\" 2>nul
    if exist "%BUILD_DIR%\compile_commands.json" del /q "%BUILD_DIR%\compile_commands.json" 2>nul
    if exist "%BUILD_DIR%\ref.json" del /q "%BUILD_DIR%\ref.json" 2>nul

    echo.
    echo Preserved: builder.params, EIDE-Project.sct
)

echo.
echo ========================================
echo   Clean Complete!
echo ========================================
