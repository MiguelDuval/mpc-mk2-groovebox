@echo off
setlocal
pushd "%~dp0.." || exit /b 1
call gradle --console=plain :app:testDebugUnitTest :app:assembleDebug
if errorlevel 1 goto failed
set "APK=android\app\build\outputs\apk\debug\app-debug.apk"
if not exist "%APK%" goto failed
powershell -NoProfile -Command "$a=Get-Item -LiteralPath 'android/app/build/outputs/apk/debug/app-debug.apk'; $a | Format-List FullName,Length; Get-FileHash -LiteralPath $a.FullName -Algorithm SHA256 | Format-List"
if errorlevel 1 goto failed
git rev-parse HEAD
if errorlevel 1 goto failed
git status --short
if "%~1"=="" goto done
if /I not "%~1"=="install" goto usage
if "%~2"=="" goto usage
adb -s "%~2" install -r "%APK%"
if errorlevel 1 goto failed
:done
popd
exit /b 0
:usage
echo Usage: tools\build-local.cmd [install DEVICE_SERIAL]
:failed
popd
exit /b 1
