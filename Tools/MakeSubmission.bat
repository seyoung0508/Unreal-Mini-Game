@echo off
chcp 65001 > nul
setlocal
rem ==============================================================
rem  제출 zip 생성 + 압축 해제 검증 + (패키지가 있으면) 실행 테스트
rem ==============================================================
set /p NAME=이름 (zip 파일명에 사용): 
if "%NAME%"=="" (
  echo 이름을 입력해야 합니다.
  pause
  exit /b 1
)

set EXTRA=
if exist "%~dp0..\Build\Windows" (
  echo 패키지 폴더 발견: Build\Windows  -^> zip 에 포함하고 압축 해제 후 실행합니다.
  set EXTRA=-PackagedBuildDir "Build\Windows" -RunAfterExtract
) else (
  echo 패키지 폴더가 없습니다. 소스만 압축합니다. ^(먼저 Tools\BuildAndPackage.bat 실행 권장^)
)

powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0MakeSubmission.ps1" -StudentName "%NAME%" %EXTRA%
set RESULT=%ERRORLEVEL%
echo.
if %RESULT% NEQ 0 (echo [FAIL] 검증 실패 - 위 로그를 확인하세요.) else (echo [OK] 제출 준비 완료)
pause
exit /b %RESULT%
