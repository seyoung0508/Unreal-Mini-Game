# 03. 주요 소스 코드 설명서

- 이 과제의 코드는 모두 `Source/Unreal_mini_game/SummonArena/` 에 있다 (152 파일, 약 1.1만 줄).
- 같은 폴더의 `Variant_*`, `Unreal_mini_game*.cpp` 는 UE 3인칭 템플릿 기본 코드로 **수정하지 않았다**.
- 클래스 접두사 `SA` = Summon Arena. 언리얼 규칙: `U`=UObject, `A`=Actor, `I`=Interface, `F`=구조체/일반 클래스, `E`=enum.
- include 는 모두 `#include "SummonArena/폴더/파일.h"` 형식 (Build.cs 에서 `PublicIncludePaths.Add(ModuleDirectory)`).

## 0. 프로젝트 설정 파일
| 파일 | 내용 |
|---|---|
| `Unreal_mini_game.uproject` | 모듈 1개, StateTree(템플릿 코드용) 유지, 미사용 런타임 플러그인 5개 비활성화 |
| `Source/Unreal_mini_game/Unreal_mini_game.Build.cs` | 추가 의존 모듈: `SlateCore`, `Json`, `JsonUtilities`, `DeveloperSettings` (+템플릿의 `EnhancedInput`, `AIModule`, `UMG`, `Slate`) |
| `Config/DefaultEngine.ini` | 시작 맵 `/Engine/Maps/Entry`, 게임모드 `SASummonArenaGameMode`, 레이트레이싱/스킨캐시 셰이더 끔 |
| `Config/DefaultGame.ini` | Shipping·압축·IoStore 패키징, 템플릿 에셋 쿡 제외, BasicShapes 강제 쿡, JSON 스테이징, 게임 수치 |
| `Content/Data/*.json` | Monsters(12) · Enemies(5) · Skills(17) · Items(4) · Appearances(6) · Strings(한글 UI 문자열 표) |
| `Content/Fonts/` | Pretendard-Regular.ttf (한글 폰트, SIL OFL) + 라이선스 |
| `Core/SAFonts`, `Core/SAText` | 한글 폰트 로드 / 키 기반 문자열 표 (`{0}` 자리표시자) |
| `UI/Widgets/SAWorldTextWidget`, `FX/SAWorldTextComponent` | 월드 위 한글 텍스트(이름표·데미지 숫자) |

## 1. Core — 공용 기반
| 파일 | 설명 |
|---|---|
| `Core/SATypes.h/.cpp` | enum(등급, 속성, 역할, 팀, 도형, 색 규칙, 이펙트 프리셋), 데이터 구조체(능력치, 몬스터/스킬/아이템/외형 정의, 보유 몬스터, 천장, 프로필, 가챠 결과), `SAStyle`(등급·속성 색) |
| `Core/SAInterfaces.h` | 전투 인터페이스 13개 (`ISACombatant` ~ `ISASpawnPointProvider`) + HUD 뷰모델 `FSATeamSlotView` |
| `Core/SATypeRegistry.h` | **OCP 핵심.** 파생 클래스 자동 수집 → 타입 키 → 공유 CDO |
| `Core/SAAssets.h/.cpp` | `/Engine/BasicShapes` 메시·머티리얼 로드(약참조 캐시), 색 적용, 시각용 컴포넌트 생성 |
| `Core/SASettings.h/.cpp` | `UDeveloperSettings`: 데이터 경로, 시작 젬, 스타터, 레벨 성장, 가챠 수치, 전투 수치, 지휘관 능력치 |

```cpp
// Core/SATypeRegistry.h — 새 전략 클래스를 만들기만 하면 자동 등록된다
template <typename TBase>
void TSATypeRegistry<TBase>::Build()
{
    TArray<UClass*> Classes;
    GetDerivedClasses(TBase::StaticClass(), Classes, /*bRecursive*/ true);
    for (UClass* Class : Classes)
    {
        if (Class->HasAnyClassFlags(CLASS_Abstract)) continue;
        const TBase* DefaultObject = Class->GetDefaultObject<TBase>();
        const FName Key = DefaultObject->GetTypeKey();          // 예: "Damage"
        Entries.Add(Key, DefaultObject);                         // 상태 없는 CDO 를 공유
    }
}
```

## 2. Data — 데이터 계층
| 파일 | 설명 |
|---|---|
| `Data/SAJsonLoader.h` | 파일 읽기 + `FJsonObjectConverter::JsonObjectStringToUStruct` (JSON → USTRUCT 자동 매핑, enum 은 문자열 이름) |
| `Data/SA{Monster,Enemy,Skill,Item,Appearance}Catalog` | 추상 카탈로그(조회만) + JSON 구현(로드) |
| `Data/SABuiltInData` | JSON 이 없거나 깨졌을 때의 최소 내장 데이터 (게임이 항상 실행되도록) |
| `Data/SADataValidator` | ID 중복·누락, 능력치 범위, 스킬/외형 참조, 등급별 가챠 풀, 스타터, **타입 키가 실제 C++ 클래스에 있는지** |
| `Data/SADataSubsystem` | 5개 파일을 세트로 로드(하나라도 실패하면 세트 전체를 내장 데이터로), 검증 로그 |

## 3. Profile — 플레이어 데이터와 세이브
| 파일 | 설명 |
|---|---|
| `Profile/SACurrencyWallet` | 젬 (음수 불가, 오버플로 방지) |
| `Profile/SAMonsterRoster` | 보유 목록, 중복 = Lv+1 (최대 10), 로드 시 잘못된 값 정리 |
| `Profile/SATeamFormation` | 최대 3칸, `Toggle`, 보유하지 않은 몬스터 제거, 빈 칸 자동 채우기 |
| `Profile/SAPityTracker` | 천장 스택 보관 (규칙은 롤러) |
| `Profile/SAProfileStorage` | `ISAProfileStorage` + SaveGame 슬롯 구현 + 메모리 구현(테스트) |
| `Profile/SASaveGame.h` | `USASaveGame { FSAProfileData Data; }` |
| `Profile/SAProfileMapper` | `FSAProfileData` ⇄ 런타임 객체 변환, 신규 프로필 생성 |
| `Profile/SAProfileSubsystem` | 조립 + 저장/로드 + `ISAProfileReader`/`ISAFormationEditor` 구현 |

저장 데이터 (`Saved/SaveGames/SummonArena.sav`)
```cpp
struct FSAProfileData
{
    int32 SchemaVersion;              // 저장 형식 버전
    int32 Gems;                       // 보유 젬
    int32 Stage;                      // 현재 스테이지
    TArray<FSAOwnedMonster> Roster;   // 획득 몬스터 (Id, Level, Copies)
    TArray<FName> Formation;          // 3마리 편성 (순서 = 스킬 키)
    FSAPityState Pity;                // 천장 스택 (PullsSinceSSR, TotalPulls)
};
```

## 4. Gacha — 가챠
| 파일 | 설명 |
|---|---|
| `Gacha/SAGachaRateTable` | 추상 확률표 + 설정값 기반 구현 (잘못된 값 보정) |
| `Gacha/SAGachaRoller` | 등급 추첨, 50회 천장, 10연 SR+ 보장 (순수 로직, 난수 주입) |
| `Gacha/SAGachaPoolSelector` | 등급 내 몬스터 균등 선택 (풀이 비면 하위 등급) |
| `Gacha/SAGachaTransaction` | 원자적 실행 순서 |
| `Gacha/SAGachaSubsystem` | 조립, 성공 시 저장·알림, `ISAGachaInfo` |

```cpp
// Gacha/SAGachaRoller.cpp — 천장과 10연 보장
InOutPity.PullsSinceSSR++;
Roll.bHardPity = InOutPity.PullsSinceSSR >= HardPity;            // 50번째 = SSR 확정
const bool bNeedGuarantee = bLastOfBatch && !bBatchHasGuaranteedRarity;  // 10개 묶음 마지막
if (Roll.bHardPity)  Roll.Rarity = ESARarity::SSR;
else
{
    const ESARarity Natural = RollSingle(Rng, ESARarity::R);
    Roll.Rarity = bNeedGuarantee && Natural < GuaranteedRarity ? GuaranteedRarity : Natural;
}
if (Roll.Rarity == ESARarity::SSR) InOutPity.PullsSinceSSR = 0;  // 스택 리셋
```

```cpp
// Gacha/SAGachaTransaction.cpp — 계산 단계에서는 아무것도 바꾸지 않고, 성공이 확정된 뒤 일괄 커밋
FSAPityState WorkingPity = Pity->GetState();                      // 복사본
const TArray<FSARarityRoll> Rolls = Roller->RollBatch(Count, WorkingPity, Rng);
for (const FSARarityRoll& Roll : Rolls)
    if (!Selector->PickMonster(Roll.Rarity, Rng, Result.Id, Result.Rarity)) return ESAGachaError::PoolEmpty;
// ---- 커밋 ----
Wallet->TrySpend(Cost);
Pity->SetState(WorkingPity);
for (FSAGachaResult& Result : Pending) { Roster->AddMonster(Result.Id); ... }
```

## 5. Combat — 전투 규칙
| 파일 | 설명 |
|---|---|
| `Combat/SACombatTypes.h` | `FSADamageRequest`(공격) / `FSADefenseInfo`(방어) / `FSADamageResult` / FX·텍스트 요청 |
| `Combat/SAHealthComponent` | 체력, `OnHealthChanged`, `OnDeath`(1회) |
| `Combat/SAStatsComponent` | 기본 능력치 × 시간제한 배율(버프/디버프) |
| `Combat/SADamageFormula` | 추상 공식 + 상성·방어·치명타 공식, `SAElementChart` |
| `Combat/SADamagePipeline` | 피격/회복 처리 순서 (공식 → 체력 → 숫자 팝업 → 색 플래시), 유닛·지휘관 공유 |
| `Combat/SABasicAttackStrategies` | 타겟 선택(Nearest, LowestHealth) / 공격 방식(Melee, Ranged) |
| `Combat/SAProjectile` | 유도 투사체: 구체 + 라이트, 오버랩 시 팀 확인 후 피해 |

```cpp
// Combat/SADamageFormula.cpp
Result.ElementMultiplier = SAElementChart::GetMultiplier(Request.Element, Defense.Element);
const float Mitigation = 100.f / (100.f + FMath::Max(0.f, Defense.Defense));
float Amount = FMath::Max(0.f, Request.BaseDamage) * Result.ElementMultiplier * Mitigation;
if (bUseVariance) Amount *= Stream.FRandRange(0.95f, 1.05f);
Result.bCritical = Request.CritChance > 0.f && Stream.FRand() < Request.CritChance;
if (Result.bCritical) Amount *= CriticalMultiplier;   // 1.5
Result.Amount = FMath::Max(1.f, FMath::RoundToFloat(Amount));
```

## 6. Skills — 스킬/아이템 실행
| 파일 | 설명 |
|---|---|
| `Skills/SASkillTypes.h` | `FSASkillContext`(시전자 정보 + 필요한 인터페이스만), `FSATargetSelection` |
| `Skills/SATargetingRules` | NearestEnemyArea / AllAllies / RandomEnemies / Self |
| `Skills/SASkillEffects` | Damage / Heal / StatModifier / Projectile / AddCost / AddGems |
| `Skills/SASkillExecutor` | 타겟팅 1회 → 효과 N개 적용 → 이펙트 (스킬과 아이템 공용) |
| `Skills/SAStrategyRegistrySubsystem` | 레지스트리 4종 구축 + JSON 타입 키 검증 |

```json
// Content/Data/Skills.json — 코드 없이 조합으로 스킬 정의
{ "Id": "skill_riptide", "Name": "Riptide", "Cost": 4,
  "Targeting": { "Type": "NearestEnemyArea", "Params": { "Radius": 380 } },
  "Effects": [ { "Type": "Damage",       "Params": { "AttackRatio": 2.2 } },
               { "Type": "StatModifier", "Params": { "DefenseMul": 0.8, "Duration": 5 } } ],
  "FxPreset": "Shockwave" }
```

## 7. Units — 유닛
| 파일 | 설명 |
|---|---|
| `Units/SAUnit` | 몬스터(아군/적 공용) "조립체": 컴포넌트 + 주입된 전략, 인터페이스 4개 구현 |
| `Units/SAUnitBrainComponent` | AI FSM (0.6초 재타겟, 사거리 밖 이동, 안이면 공격 간격마다 공격) |
| `Units/SACommander` | 플레이어: 스프링암 탑다운 카메라, WASD, 자동 조준 사격, 1/2/3 → `ISABattleCommands` |
| `Units/SAAppearanceBuilder` | 외형 데이터 → 메시 컴포넌트 동적 생성 (색 규칙, 등급/보스 조건, 캡슐 크기) |
| `Units/SAHitFlashComponent` | **머티리얼 이펙트**: 동적 머티리얼 색 순간 변경 + 몸 펄스 |
| `Units/SAWorldHealthBarComponent` | 큐브 2개로 만든 머리 위 체력바 (카메라를 향함) |

## 8. Input — 에셋 없는 Enhanced Input
```cpp
// Input/SARuntimeInputFactory.cpp
Input.Move = NewObject<UInputAction>(Outer, TEXT("IA_SAMove"));
Input.Move->ValueType = EInputActionValueType::Axis2D;
FEnhancedActionKeyMapping& W = Context->MapKey(Input.Move, EKeys::W);
W.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(Context));   // X 입력 → Y 축 (앞)
FEnhancedActionKeyMapping& S = Context->MapKey(Input.Move, EKeys::S);
S.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(Context));
S.Modifiers.Add(NewObject<UInputModifierNegate>(Context));        // 뒤
```

## 9. Items / Battle
| 파일 | 설명 |
|---|---|
| `Items/SAItemPickup` | 회전·부유 큐브 + 라벨 + 빛, `ISAItemCollector` 만 획득, 15초 수명(3초 전 깜빡임) |
| `Items/SADropTable` | 35% 확률 × 가중치 선택 |
| `Battle/SABattleTypes.h` | `FSABattleDependencies`(주입 묶음), `FSABattleSetup` |
| `Battle/SABattleSession` | 전투 1판 조율 (Mediator), `ISABattleCommands`/`ISABattleStatus` |
| `Battle/SAUnitFactory` | 정의 + 레지스트리 + 서비스 → 유닛/지휘관 스폰·초기화 |
| `Battle/SACombatantRegistry` | 생존 전투원 조회 (`ISACombatantQuery`) |
| `Battle/SABattleCostPool` | 코스트 회복·소모 |
| `Battle/SAWaveDirector` / `SAWaveComposer` | 웨이브 타이밍 / 웨이브 구성(보스 포함) |
| `Battle/SABattleRuleEvaluator` | 승패 판정 (스냅샷 → Ongoing/Victory/Defeat) |
| `Battle/SABattleRewards` | 보너스 젬 누적 + 최종 보상 |

```cpp
// Battle/SABattleSession.cpp — 스킬: 실패하면 코스트를 쓰지 않는다 (LSP 계약 활용)
if (!Executor.Execute(Skill.Targeting, Skill.Effects, Skill.FxPreset, Color, Context))
{
    return false;
}
CostPool->TrySpendCost(Skill.Cost);
```

## 10. FX / World
| 파일 | 설명 |
|---|---|
| `FX/SAProceduralFxSubsystem` | 프리셋 → 도형 이펙트 + 파티클 조합 (`ISAFxService`, `ISAFloatingTextService`) |
| `FX/SAFxActor` | 도형 ease-out 크기 보간 + 색 페이드 + 라이트 페이드 |
| `FX/SAParticleBurstActor` | **인스턴스드 스태틱 메시 파티클** (속도·중력·공기저항·회전 적분, 1 드로우콜) |
| `FX/SAFloatingTextActor` | 데미지 팝업 / 배너 |
| `World/SAArenaBuilder` | 맵 에셋 없이 아레나 생성 + `ISASpawnPointProvider` |
| `World/SALobbyStage` | 제단, 로비 카메라, 편성 진열, **소환 빛기둥 연출** |
| `World/SADisplayMonster` | 표시 전용 몬스터 (전투 로직 없음) |

```cpp
// FX/SAParticleBurstActor.cpp — Niagara 없이 파티클
Particle.Velocity.Z += Spec.Gravity * DeltaSeconds;
Particle.Velocity *= FMath::Max(0.f, 1.f - 1.5f * DeltaSeconds);   // 공기 저항
Particle.Position += Particle.Velocity * DeltaSeconds;
Particles->UpdateInstanceTransform(Index, FTransform(Particle.Rotation, Particle.Position, FVector(Size)), false, bLast, true);
```

## 11. UI / Game
| 파일 | 설명 |
|---|---|
| `UI/SAUIInterfaces.h` | `ISAGameFlow`, `ISAProfileReader`, `ISAFormationEditor`, `ISAGachaInfo` |
| `UI/SAScreenContext.h` | 화면 의존성 묶음 (인터페이스 + 추상 카탈로그) |
| `UI/SAWidgetBase` | **위젯 블루프린트 없이** WidgetTree 를 C++ 로 조립 (Template Method) |
| `UI/SAScreenRouter` | 화면 1개 교체 + 입력 모드 (UIOnly / GameAndUI / None) |
| `UI/Screens/*` | Lobby, GachaResult, Formation, BattleHUD, Result |
| `UI/Widgets/*` | CallbackButton(람다 버튼), MonsterCardWidget(가챠·편성 공용 카드) |
| `Game/SASummonArenaGameMode` | 조립 루트 + 흐름 상태 머신 (`ISAGameFlow`) |

```cpp
// UI/SAWidgetBase.cpp — 위젯 블루프린트 대신 코드로 트리 생성
TSharedRef<SWidget> USAWidgetBase::RebuildWidget()
{
    EnsureBuilt();                       // WidgetTree->RootWidget = BuildRoot();
    return Super::RebuildWidget();
}
UWidget* USAWidgetBase::BuildRoot()
{
    UCanvasPanel* Canvas = Make<UCanvasPanel>(TEXT("RootCanvas"));
    BuildCanvas(Canvas);                 // 파생 화면이 레이아웃만 정의
    return Canvas;
}
```

## 12. Tests — 자동화 테스트 20개
실행: 에디터 → Tools → Session Frontend → Automation → 필터 `SummonArena` → Start Tests

| 파일 | 테스트 |
|---|---|
| `Tests/SAGachaTests.cpp` (5) | 확률 분포(20만 회), 50회 천장, 천장 스택 이월, 10연 보장(10/20/15/1회), 트랜잭션 원자성 |
| `Tests/SAProfileTests.cpp` (4) | 지갑, 중복 레벨업·데이터 정리, 편성 3칸, 저장/로드 왕복 |
| `Tests/SADataTests.cpp` (3) | 실제 JSON 파싱(12/5종, enum·중첩·TMap), 내장 데이터 검증, 검증기 오류 탐지 |
| `Tests/SABattleTests.cpp` (8) | 상성표, 데미지 공식, 레지스트리 자동 등록, JSON 타입 키 전부 연결, 코스트, 승패 규칙, 웨이브·보스, 드롭·보상 |

## 13. 확장 예시 (발표 시연용)
**새 효과 "Stun" 추가 — 기존 파일 수정 없음**
```cpp
UCLASS()
class USASkillEffect_Stun : public USASkillEffect
{
    GENERATED_BODY()
public:
    virtual FName GetTypeKey() const override { return TEXT("Stun"); }
    virtual bool Apply(const FSASkillContext& Context, const FSASkillEffectSpec& Spec, const FSATargetSelection& Selection) const override;
};
```
```json
"Effects": [ { "Type": "Stun", "Params": { "Duration": 2 } } ]
```
→ 레지스트리가 자동으로 찾고, 검증기가 키 연결을 확인한다.
