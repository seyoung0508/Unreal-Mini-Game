# 04. 패키징 · 500MB 용량 최적화 · 제출 가이드

## 1. 용량을 줄이는 4단계 전략

| 단계 | 기법 | 효과 |
|---|---|---|
| ① 에셋을 만들지 않는다 | 메시·텍스처·애니메이션·사운드·맵·위젯 블루프린트·입력 에셋 **0개**. 외형/맵/UI/입력/이펙트 전부 C++ 코드 + 엔진 기본 도형 | 게임 고유 콘텐츠 ≈ **JSON 5개(약 30KB)** |
| ② 쓰지 않는 것은 쿡하지 않는다 | 템플릿 에셋 폴더 7개 `DirectoriesToNeverCook`, 맵은 엔진 빈 맵 1개만 `MapsToCook` | 템플릿 마네킹(126MB) 등이 패키지에 들어가지 않음 |
| ③ 셰이더를 줄인다 | 하드웨어 레이트레이싱 끔, 스킨캐시 셰이더 끔, 셰이더 코드 공유 | 패키지에서 가장 큰 덩어리(셰이더) 감소 |
| ④ 압축 패키징 | Shipping, Pak + IoStore + 압축, 디버그 심볼/크래시 리포터 제외, 에디터 콘텐츠 제외 | 실행 파일·pak 크기 최소화 |

남는 용량은 대부분 **엔진 런타임(실행 파일)과 엔진 기본 셰이더**이며, 게임 코드/데이터 자체는 수 MB 이하다.

## 2. 적용된 설정 (이미 레포에 반영됨)

### 2.1 `Config/DefaultGame.ini` — `[/Script/UnrealEd.ProjectPackagingSettings]`
| 설정 | 값 | 설명 |
|---|---|---|
| `BuildConfiguration` | `PPBC_Shipping` | 디버그 코드·콘솔 제거, 최적화 빌드 |
| `UsePakFile` / `bUseIoStore` / `bCompressed` | True | 압축 컨테이너 |
| `bShareMaterialShaderCode` / `bSharedMaterialNativeLibraries` | True | 머티리얼 간 셰이더 중복 제거 |
| `bSkipEditorContent` | True | 에디터 전용 엔진 콘텐츠 제외 |
| `IncludeDebugFiles` | False | .pdb 제외 |
| `IncludeCrashReporter` | False | 크래시 리포터 제외 |
| `IncludePrerequisites` | True | 실습실 PC 에 VC++ 런타임이 없을 때를 대비 (용량이 빠듯하면 False) |
| `+MapsToCook` | `/Engine/Maps/Entry` | 맵 1개만 쿡 |
| `+DirectoriesToAlwaysCook` | `/Engine/BasicShapes`, `/Engine/EngineFonts`, `/Game/Characters/Mannequins/Meshes`, `/Game/Characters/Mannequins/Anims/Unarmed` | 코드가 문자열 경로로 여는 도형/머티리얼/폰트/지휘관 마네킹·애니메이션 (참조 추적이 안 되므로 강제 포함) |
| `+DirectoriesToAlwaysStageAsUFS` | `Data` | `Content/Data/*.json` (게임 데이터 + 한글 문자열 표 `Strings.json`) 을 pak 에 포함 |
| `+DirectoriesToAlwaysStageAsNonUFS` | `Fonts` | 한글 폰트 `Pretendard-Regular.ttf` (약 3MB, SIL OFL) 를 파일 그대로 배포 — 런타임에 파일 경로로 로드 |
| `+DirectoriesToNeverCook` | `/Game/Characters`, `/Game/LevelPrototyping`, `/Game/ThirdPerson`, `/Game/Input`, `/Game/Variant_Combat`, `/Game/Variant_Platforming`, `/Game/Variant_SideScrolling` | 템플릿 에셋 쿡 금지 |

### 2.2 `Config/DefaultEngine.ini`
| 설정 | 값 | 설명 |
|---|---|---|
| `GameDefaultMap` / `EditorStartupMap` | `/Engine/Maps/Entry` | 맵 에셋 없이 시작 |
| `GlobalDefaultGameMode` | `/Script/Unreal_mini_game.SASummonArenaGameMode` | 월드를 코드로 생성 |
| `r.RayTracing` | False | 레이트레이싱 셰이더 제외 (Lumen 은 소프트웨어 방식으로 동작) |
| `r.RayTracing.RayTracingProxies.ProjectEnabled` | False | 위와 동일 |
| `r.SkinCache.CompileShaders` | False | 스켈레탈 메시를 쓰지 않음 |

### 2.3 `Unreal_mini_game.uproject` — 플러그인 비활성화
| 플러그인 | 상태 | 이유 |
|---|---|---|
| `Paper2D` | 끔 | 2D 스프라이트 미사용 |
| `ChaosVehiclesPlugin` | 끔 | 차량 물리 미사용 |
| `AudioCapture` | 끔 | 사운드 제외 |
| `MediaPlate`, `ImgMedia` | 끔 | 동영상 재생 미사용 |
| `StateTree`, `GameplayStateTree` | **유지** | 템플릿 C++ 코드(Variant_Combat/SideScrolling)가 컴파일에 사용 |
| `EnhancedInput` | 유지 (엔진 기본) | 지휘관 입력 |

> 추가로 줄이고 싶다면(선택): Edit → Plugins 에서 `Niagara` 등 기본 활성 플러그인을 끄고 **에디터가 정상 실행되는지 확인 후** 패키징한다. 다른 플러그인이 의존하면 에디터가 켜지지 않을 수 있으므로 하나씩 테스트할 것.
> D3D11 대체 셰이더(`+D3D11TargetedShaderFormats=PCD3D_SM5`)를 지우면 셰이더가 더 줄지만, DX12 미지원 PC 에서 실행되지 않으므로 **유지를 권장**한다.

## 3. 패키징 방법

### 방법 A — 스크립트 (권장)
```
Tools\BuildAndPackage.bat
```
- 엔진 경로가 다르면 실행 시 첫 인자로 넘기거나 파일 상단 `UE_ROOT` 수정
- 결과: `Build\Windows\` (실행 파일 `Unreal_mini_game.exe`)
- 끝나면 패키지 용량을 MB 로 출력하고 500MB 초과 시 경고

### 방법 B — 에디터
Platforms → Windows → Binary Configuration **Shipping** → Package Project → 출력 폴더 `Build`

### 패키징 후 확인
- [ ] `Build\Windows\Unreal_mini_game.exe` 실행 → 로비 화면
- [ ] 소환/편성/전투/결과/재시작 후 진행도 유지
- [ ] 패키지 폴더 용량 ≤ 500MB (스크립트가 자동 측정)
- [ ] 로그에 `Using built-in fallback data` 가 없음 (있으면 JSON 스테이징 누락)

## 4. 제출 zip 만들기 + 압축 해제 실행 테스트 (과제 필수)
```
Tools\MakeSubmission.bat
```
또는 옵션을 직접 지정:
```
powershell -ExecutionPolicy Bypass -File Tools\MakeSubmission.ps1 -StudentName 홍길동 -PackagedBuildDir Build\Windows -RunAfterExtract
```

| 옵션 | 설명 |
|---|---|
| `-StudentName` | zip 이름: `홍길동_기말_게임시스템설계_게플3A.zip` |
| `-PackagedBuildDir` | 패키징 결과 폴더를 zip 의 `PackagedGame/` 으로 함께 넣음 |
| `-RunAfterExtract` | 압축을 푼 **새 폴더의** exe 를 실행 |
| `-EngineDir` | 압축을 푼 프로젝트를 UnrealBuildTool 로 다시 빌드해 검증 |
| `-ExcludeTemplateContent` | 템플릿 에셋 폴더를 zip 에서 제외 (zip 이 커질 때만, 게임 동작에는 영향 없음) |

스크립트가 하는 일
1. `Binaries/ Intermediate/ Saved/ DerivedDataCache/ .vs/ .git/ Build/ *.sln` 제외 스테이징
2. zip 생성
3. **임시 폴더에 새로 압축 해제**
4. 필수 파일(uproject, Source, Config, Data 5종, Docs, Tools) 존재 확인
5. 프로젝트 내부 경로/파일명이 **모두 영문(ASCII)** 인지 확인
6. JSON 5개 파싱 확인
7. zip 용량, 패키지 용량 ≤ 500MB 확인
8. (옵션) 재빌드 / exe 실행

## 5. 제출 체크리스트
- [ ] 프로젝트명·폴더명·파일명 **영문** (`Unreal_mini_game`, `SummonArena`) — zip 파일명만 한글
- [ ] `Tools\BuildAndPackage.bat` 성공, 패키지 ≤ 500MB
- [ ] `Tools\MakeSubmission.bat` → 모든 항목 `[OK]`
- [ ] 압축 해제된 폴더의 exe 로 직접 플레이 확인
- [ ] 12월 07일까지 `ivoryelf@koreait.kr` 로 메일 제출
- [ ] 디스코드 일반 게시판에 "제출했습니다" 글 작성
- [ ] 시험날 출석 + 구두 발표 (`Docs/05_OralExam.md`)

## 6. 문제 해결
| 증상 | 해결 |
|---|---|
| 패키지 실행 시 검은 화면 | `DefaultEngine.ini` 의 `GameDefaultMap`·`GlobalDefaultGameMode` 확인, 로그에서 `World bootstrapped.` 확인 |
| 몬스터가 회색/안 보임 | `/Engine/BasicShapes` 쿡 누락 → `DirectoriesToAlwaysCook` 확인 |
| 몬스터가 4종만 나옴 | JSON 미포함 → `DirectoriesToAlwaysStageAsUFS=(Path="Data")` 확인 |
| 500MB 초과 | ① 레이트레이싱 꺼졌는지 ② 템플릿 폴더 NeverCook 적용 확인 ③ `IncludePrerequisites=False` ④ 2.3 의 추가 플러그인 끄기 |
| 플러그인 끈 뒤 에디터 실행 실패 | 마지막으로 끈 플러그인을 uproject 에서 다시 `true` 로 |
| 진행도 초기화 | 로비 RESET SAVE 2번, 또는 `Saved/SaveGames/SummonArena.sav` 삭제 |
