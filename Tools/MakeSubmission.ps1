<#
.SYNOPSIS
  Summon Arena 제출용 zip 생성 + "압축 해제 후 실행 테스트" 자동 검증
  (과제 주의사항: 보내기 전 반드시 압축 후 풀어서 실행 테스트 해볼 것)

.EXAMPLE
  powershell -ExecutionPolicy Bypass -File Tools\MakeSubmission.ps1 -StudentName 홍길동
  powershell -ExecutionPolicy Bypass -File Tools\MakeSubmission.ps1 -StudentName 홍길동 -PackagedBuildDir Build\Windows -RunAfterExtract
  powershell -ExecutionPolicy Bypass -File Tools\MakeSubmission.ps1 -StudentName 홍길동 -EngineDir "C:\Program Files\Epic Games\UE_5.8"
#>
param(
    [Parameter(Mandatory = $true)][string]$StudentName,
    [string]$PackagedBuildDir = "",
    [string]$OutputDir = "",
    [string]$EngineDir = "",
    [switch]$RunAfterExtract,
    [switch]$ExcludeTemplateContent
)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem

$ProjectRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$ProjectName = 'Unreal_mini_game'
if ([string]::IsNullOrEmpty($OutputDir)) { $OutputDir = Split-Path $ProjectRoot -Parent }
$ZipName = "${StudentName}_기말_게임시스템설계_게플3A.zip"
$ZipPath = Join-Path $OutputDir $ZipName
$Stamp   = Get-Date -Format 'yyyyMMdd_HHmmss'
$Staging = Join-Path $env:TEMP "SummonArena_Stage_$Stamp"
$Verify  = Join-Path $env:TEMP "SummonArena_Verify_$Stamp"
$LimitMB = 500

$script:Failed = $false
function Step($Message) { Write-Host "`n==> $Message" -ForegroundColor Cyan }
function Ok($Message)   { Write-Host "  [OK]   $Message" -ForegroundColor Green }
function Warn($Message) { Write-Host "  [WARN] $Message" -ForegroundColor Yellow }
function Fail($Message) { Write-Host "  [FAIL] $Message" -ForegroundColor Red; $script:Failed = $true }
function Get-FolderMB($Path) {
    $Sum = (Get-ChildItem $Path -Recurse -File -ErrorAction SilentlyContinue | Measure-Object -Property Length -Sum).Sum
    if (-not $Sum) { return 0 }
    return [math]::Round($Sum / 1MB, 1)
}

# ------------------------------------------------------------------ 1. 스테이징
Step "1. 스테이징 (빌드 산출물/캐시 제외)"
$StageProject = Join-Path $Staging 'SummonArena'
New-Item -ItemType Directory -Force -Path $StageProject | Out-Null
$ExcludeDirs = @('Binaries', 'Intermediate', 'Saved', 'DerivedDataCache', '.vs', '.vscode', '.idea', '.git', 'Build', 'Developers')
if ($ExcludeTemplateContent) {
    $ExcludeDirs += @('Characters', 'LevelPrototyping', 'ThirdPerson', 'Variant_Combat', 'Variant_Platforming', 'Variant_SideScrolling', '__ExternalActors__', '__ExternalObjects__')
    Warn "템플릿 에셋 폴더를 zip 에서 제외합니다 (게임 동작에는 영향 없음)"
}
robocopy $ProjectRoot $StageProject /E /NFL /NDL /NJH /NJS /NP /XD $ExcludeDirs /XF *.sln *.slnx *.suo *.VC.db *.VC.opendb | Out-Null
if ($LASTEXITCODE -ge 8) { throw "robocopy failed ($LASTEXITCODE)" }
Ok "프로젝트 -> $StageProject ($(Get-FolderMB $StageProject) MB)"

$PackagedMB = -1
if ($PackagedBuildDir -ne "") {
    $Candidate = Join-Path $ProjectRoot $PackagedBuildDir
    if (-not (Test-Path $Candidate)) { $Candidate = $PackagedBuildDir }
    if (-not (Test-Path $Candidate)) { throw "패키지 폴더를 찾을 수 없습니다: $PackagedBuildDir (먼저 Tools\BuildAndPackage.bat 실행)" }
    $PackagedMB = Get-FolderMB $Candidate
    robocopy (Resolve-Path $Candidate).Path (Join-Path $Staging 'PackagedGame') /E /NFL /NDL /NJH /NJS /NP | Out-Null
    if ($LASTEXITCODE -ge 8) { throw "robocopy (packaged) failed ($LASTEXITCODE)" }
    Ok "패키지 -> PackagedGame/ ($PackagedMB MB)"
}

# ------------------------------------------------------------------ 2. 압축
Step "2. 압축: $ZipPath"
if (Test-Path $ZipPath) { Remove-Item $ZipPath -Force }
[System.IO.Compression.ZipFile]::CreateFromDirectory($Staging, $ZipPath, [System.IO.Compression.CompressionLevel]::Optimal, $false)
$ZipMB = [math]::Round((Get-Item $ZipPath).Length / 1MB, 1)
Ok "zip 생성 ($ZipMB MB)"

# ------------------------------------------------------------------ 3. 새 폴더에 압축 해제
Step "3. 새 폴더에 압축 해제: $Verify"
[System.IO.Compression.ZipFile]::ExtractToDirectory($ZipPath, $Verify)
Ok "압축 해제 완료"

# ------------------------------------------------------------------ 4. 검증
Step "4. 검증"
$VP = Join-Path $Verify 'SummonArena'
$Required = @(
    "$ProjectName.uproject",
    'Config\DefaultEngine.ini', 'Config\DefaultGame.ini', 'Config\DefaultInput.ini',
    'Content\Data\Monsters.json', 'Content\Data\Enemies.json', 'Content\Data\Skills.json',
    'Content\Data\Items.json', 'Content\Data\Appearances.json', 'Content\Data\Strings.json',
    'Content\Fonts\Pretendard-Regular.ttf', 'Content\Characters\Mannequins\Meshes\SKM_Manny_Simple.uasset',
    "Source\$ProjectName.Target.cs", "Source\${ProjectName}Editor.Target.cs",
    "Source\$ProjectName\$ProjectName.Build.cs",
    "Source\$ProjectName\SummonArena\Game\SASummonArenaGameMode.cpp",
    'README.md',
    'Docs\01_GameDesign.md', 'Docs\02_Architecture_SOLID.md', 'Docs\03_SourceGuide.md',
    'Docs\04_Packaging_SizeOptimization.md', 'Docs\05_OralExam.md',
    'Tools\MakeSubmission.ps1', 'Tools\BuildAndPackage.bat'
)
foreach ($Rel in $Required) {
    if (Test-Path (Join-Path $VP $Rel)) { Ok $Rel } else { Fail "누락: $Rel" }
}

# 과제 주의사항: 프로젝트명 한글 금지 -> 프로젝트 내부 경로/파일명 전부 ASCII 확인
$NonAscii = Get-ChildItem $VP -Recurse | Where-Object { $_.FullName.Substring($VP.Length) -match '[^\u0000-\u007F]' }
if ($NonAscii) { $NonAscii | Select-Object -First 10 | ForEach-Object { Fail "비영문 경로: $($_.FullName)" } }
else { Ok "프로젝트 폴더/파일명 모두 영문" }

foreach ($Json in @('Monsters', 'Enemies', 'Skills', 'Items', 'Appearances', 'Strings')) {
    try {
        Get-Content (Join-Path $VP "Content\Data\$Json.json") -Raw -Encoding UTF8 | ConvertFrom-Json | Out-Null
        Ok "$Json.json 파싱 성공"
    } catch { Fail "$Json.json 파싱 실패: $_" }
}

foreach ($Dir in @('Binaries', 'Intermediate', 'Saved', 'DerivedDataCache', '.git')) {
    if (Test-Path (Join-Path $VP $Dir)) { Fail "불필요 폴더 포함: $Dir" }
}

if ($PackagedMB -ge 0) {
    if ($PackagedMB -le $LimitMB) { Ok "패키지 용량 $PackagedMB MB <= $LimitMB MB" } else { Fail "패키지 용량 초과: $PackagedMB MB (Docs\04 의 문제 해결 참고)" }
} else {
    Warn "패키지를 포함하지 않았습니다. 패키지 용량 검사는 -PackagedBuildDir Build\Windows 로 실행하세요."
}
if ($ZipMB -le $LimitMB) { Ok "zip 용량 $ZipMB MB <= $LimitMB MB" } else { Fail "zip 용량 초과: $ZipMB MB (-ExcludeTemplateContent 사용 고려)" }

# ------------------------------------------------------------------ 5. (옵션) 압축 해제본 재빌드
if ($EngineDir -ne "") {
    Step "5. 압축 해제본 빌드 검증 (UnrealBuildTool)"
    $BuildBat = Join-Path $EngineDir 'Engine\Build\BatchFiles\Build.bat'
    if (-not (Test-Path $BuildBat)) { Fail "Build.bat 없음: $BuildBat" }
    else {
        & $BuildBat "${ProjectName}Editor" Win64 Development "-Project=$(Join-Path $VP "$ProjectName.uproject")" -WaitMutex -NoHotReload
        if ($LASTEXITCODE -eq 0) { Ok "에디터 빌드 성공" } else { Fail "에디터 빌드 실패 ($LASTEXITCODE)" }
    }
}

# ------------------------------------------------------------------ 6. (옵션) 압축 해제한 패키지 실행
if ($RunAfterExtract) {
    Step "6. 압축 해제한 폴더의 게임 실행"
    $Exe = Get-ChildItem (Join-Path $Verify 'PackagedGame') -Recurse -Filter "$ProjectName*.exe" -ErrorAction SilentlyContinue |
        Sort-Object { $_.FullName.Length } | Select-Object -First 1
    if ($Exe) {
        Start-Process $Exe.FullName
        Ok "실행: $($Exe.FullName)"
        Write-Host "       -> 로비 화면 / 소환 / 편성 / 전투 / 결과까지 직접 확인하세요." -ForegroundColor Yellow
    } else { Fail "PackagedGame 안에서 $ProjectName.exe 를 찾지 못함 (-PackagedBuildDir 지정 필요)" }
}

Remove-Item $Staging -Recurse -Force -ErrorAction SilentlyContinue
Write-Host ""
if ($script:Failed) {
    Write-Host "검증 실패 항목이 있습니다. 위의 [FAIL] 을 확인하세요." -ForegroundColor Red
    exit 1
}
Write-Host "모든 검증 통과!" -ForegroundColor Green
Write-Host "  제출 파일 : $ZipPath ($ZipMB MB)" -ForegroundColor Green
Write-Host "  해제 폴더 : $Verify" -ForegroundColor Green
Write-Host "  제출      : ivoryelf@koreait.kr (12월 07일까지) + 디스코드 일반 게시판에 제출 글" -ForegroundColor Yellow
exit 0
