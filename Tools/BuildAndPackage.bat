@echo off
chcp 65001 > nul
setlocal
rem ==============================================================
rem  Shipping 패키징 (Win64) + 용량 확인
rem  사용법: Tools\BuildAndPackage.bat ["엔진 설치 경로"]
rem  예   : Tools\BuildAndPackage.bat "D:\Epic Games\UE_5.8"
rem ==============================================================
set UE_ROOT=C:\Program Files\Epic Games\UE_5.8
if not "%~1"=="" set UE_ROOT=%~1

set PROJECT=%~dp0..\Unreal_mini_game.uproject
set OUT=%~dp0..\Build
set UAT=%UE_ROOT%\Engine\Build\BatchFiles\RunUAT.bat

if not exist "%UAT%" (
  echo [FAIL] RunUAT.bat 을 찾을 수 없습니다: "%UAT%"
  echo        엔진 경로를 인자로 넘기거나 이 파일의 UE_ROOT 를 수정하세요.
  pause
  exit /b 1
)

echo 패키징 시작 ... (처음에는 셰이더 컴파일로 오래 걸립니다)
call "%UAT%" BuildCookRun -project="%PROJECT%" -noP4 -utf8output ^
  -platform=Win64 -clientconfig=Shipping ^
  -build -cook -stage -pak -iostore -compressed -package -prereqs -nodebuginfo ^
  -archive -archivedirectory="%OUT%"

if errorlevel 1 (
  echo [FAIL] 패키징 실패. 위 로그의 첫 번째 Error 를 확인하세요.
  pause
  exit /b 1
)

echo.
echo [OK] 패키징 완료: %OUT%\Windows
powershell -NoProfile -Command "$s=(Get-ChildItem '%OUT%\Windows' -Recurse -File | Measure-Object Length -Sum).Sum/1MB; $m=[math]::Round($s,1); if($m -le 500){Write-Host ('[OK] 패키지 용량 ' + $m + ' MB (<= 500 MB)') -ForegroundColor Green}else{Write-Host ('[FAIL] 패키지 용량 ' + $m + ' MB (> 500 MB) - Docs\04 문제 해결 참고') -ForegroundColor Red}"
echo 다음 단계: Tools\MakeSubmission.bat
pause
exit /b 0
