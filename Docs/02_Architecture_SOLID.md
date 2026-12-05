# 02. 시스템 아키텍처 및 SOLID 원칙 적용 명세서

## 1. 설계 목표
| 목표 | 방법 |
|---|---|
| 500MB 이하 | 외부 에셋 최소화: 맵·UI·입력·이펙트·몬스터 외형은 C++ 코드와 엔진 기본 도형으로 생성. 지휘관만 템플릿 무료 마네킹(+Unarmed 애니메이션), 한글 폰트 Pretendard(OFL) 1개 |
| SOLID | 기능당 작은 클래스, 작은 인터페이스, 추상 클래스 + 전략 패턴, 조립 루트에서만 구체 클래스 연결 |
| 데이터 주도 확장 | 몬스터/스킬/아이템/외형/적을 JSON 으로 정의, 타입 문자열은 리플렉션 레지스트리가 C++ 클래스로 연결 |
| 테스트 가능성 | 가챠·데미지·편성·지갑·웨이브 규칙은 월드 없이 자동화 테스트 (20개) |

## 2. 계층 구조

```mermaid
flowchart TB
    subgraph P[Presentation 표현]
        UI[UI Screens<br/>Lobby · GachaResult · Formation · BattleHUD · Result]
        SR[USAScreenRouter]
        LS[ASALobbyStage / ASADisplayMonster]
        FX[USAProceduralFxSubsystem<br/>ISAFxService · ISAFloatingTextService]
    end
    subgraph F[Flow 흐름]
        GM[ASASummonArenaGameMode<br/>ISAGameFlow · Composition Root]
    end
    subgraph G[Gameplay 전투]
        BS[ASABattleSession<br/>ISABattleCommands · ISABattleStatus]
        U[ASAUnit · ASACommander]
        C[Health · Stats · Brain · HitFlash 컴포넌트]
        ST[전략: TargetSelector · AttackBehavior · TargetingRule · SkillEffect · WaveComposer · DamageFormula]
    end
    subgraph D[Domain 규칙]
        GA[Gacha: RateTable · Roller · PoolSelector · Transaction]
        PR[Profile: Wallet · Roster · Formation · PityTracker · Storage]
    end
    subgraph DA[Data]
        CAT[Catalogs ← JSON 5종 · Validator · StrategyRegistry]
    end
    UI -- ISAGameFlow --> GM
    UI -- ISAProfileReader / ISAFormationEditor / ISAGachaInfo --> PR
    UI -- ISABattleStatus / ISABattleCommands --> BS
    GM --> SR & LS & BS & GA & PR
    BS --> U --> C
    U --> ST
    ST -- ISACombatantQuery / ISASkillCostPool / ISARewardSink --> BS
    U & ST & LS -- ISAFxService --> FX
    GA --> CAT
    BS --> CAT
```

**의존 규칙**
1. 위 계층은 아래 계층을 사용하지만, **아래 계층은 위 계층을 모른다.** (예: `USAGachaRoller` 는 UI·월드·액터를 include 하지 않음)
2. 계층 사이 호출은 **인터페이스 또는 추상 클래스**로만 한다.
3. 구체 클래스끼리의 연결은 **조립 루트 3곳**(GameMode, 각 서브시스템의 Initialize, UnitFactory)에서만 한다.

## 3. 모듈(폴더) 구성

| 폴더 | 책임 | 주요 클래스 |
|---|---|---|
| Core | 공용 타입, 전투 인터페이스, 에셋 헬퍼, 타입 레지스트리, 설정 | `SATypes`, `SAInterfaces`, `SAAssets`, `TSATypeRegistry`, `USASettings` |
| Data | JSON 로드, 카탈로그, 검증 | `USA*Catalog`(추상) / `USAJson*Catalog`, `FSAJsonLoader`, `FSADataValidator`, `USADataSubsystem` |
| Profile | 플레이어 진행 데이터, 저장 | `USACurrencyWallet`, `USAMonsterRoster`, `USATeamFormation`, `USAPityTracker`, `ISAProfileStorage`, `FSAProfileMapper`, `USAProfileSubsystem` |
| Gacha | 확률·천장 규칙, 트랜잭션 | `USAGachaRateTable`, `USAGachaRoller`, `USAGachaPoolSelector`, `USAGachaTransaction`, `USAGachaSubsystem` |
| Combat | 체력·능력치·공식·기본 공격 전략·투사체 | `USAHealthComponent`, `USAStatsComponent`, `USADamageFormula`, `FSADamagePipeline`, `USATargetSelector`, `USAAttackBehavior`, `ASAProjectile` |
| Skills | 스킬/아이템 실행 | `USATargetingRule`, `USASkillEffect`, `FSASkillExecutor`, `USAStrategyRegistrySubsystem` |
| Units | 유닛 조립체 | `ASAUnit`, `ASACommander`, `USAUnitBrainComponent`, `FSAAppearanceBuilder`, `USAHitFlashComponent`, `USAWorldHealthBarComponent` |
| Items | 드롭 | `USADropTable`, `ASAItemPickup` |
| Battle | 전투 1판 조율 | `ASABattleSession`, `USACombatantRegistry`, `USABattleCostPool`, `USAWaveDirector`, `USAWaveComposer`, `USABattleRuleEvaluator`, `USABattleRewards`, `USAUnitFactory` |
| FX | 절차적 이펙트 | `USAProceduralFxSubsystem`, `ASAFxActor`, `ASAParticleBurstActor`, `ASAFloatingTextActor` |
| World | 맵/로비 | `ASAArenaBuilder`, `ASALobbyStage`, `ASADisplayMonster` |
| Input | 런타임 입력 생성 | `FSARuntimeInputFactory` |
| UI | 화면 | `USAWidgetBase`, `USAScreenRouter`, `Screens/*`, `Widgets/*`, `SAUIInterfaces` |
| Game | 흐름 | `ASASummonArenaGameMode` |

## 4. 서브시스템 (게임 인스턴스 수명)

| 서브시스템 | 역할 | 의존 (InitializeDependency) |
|---|---|---|
| `USADataSubsystem` | JSON 5종 로드 → 추상 카탈로그 공개, 1차 검증 | 없음 |
| `USAStrategyRegistrySubsystem` | 전략 클래스 자동 수집, JSON 타입 키 2차 검증 | Data |
| `USAProfileSubsystem` | 지갑·보유·편성·천장 조립, 저장/로드, `ISAProfileReader`·`ISAFormationEditor` | 없음 |
| `USAGachaSubsystem` | 확률표·롤러·선택기·트랜잭션 조립, `ISAGachaInfo` | Data, Profile |
| `USAProceduralFxSubsystem` (월드) | `ISAFxService`, `ISAFloatingTextService` | 없음 |

## 5. 인터페이스 명세 (18개)

| 인터페이스 | 메서드 | 구현 | 사용 |
|---|---|---|---|
| `ISACombatant` | GetTeam, IsAlive, GetHealthPercent | Unit, Commander | AI, 타겟팅, 투사체 |
| `ISADamageable` | ReceiveDamage | Unit, Commander | 공격, Damage 효과, 투사체 |
| `ISAHealable` | ReceiveHeal, GetMaxHealth | Unit, Commander | Heal 효과 |
| `ISAModifiable` | AddStatModifier | Unit, Commander | StatModifier 효과 |
| `ISAItemCollector` | CanCollectItems | **Commander 만** | 아이템 픽업 |
| `ISACombatantQuery` | GetLivingCombatants | CombatantRegistry | AI, 타겟팅 규칙, 자동 조준 |
| `ISASkillCostPool` | Get/TrySpend/AddCost | BattleCostPool | AddCost 효과, 세션 |
| `ISARewardSink` | AddBonusGems | BattleRewards | AddGems 효과 |
| `ISABattleCommands` | TryActivateTeamSkill | BattleSession | 지휘관 1/2/3, HUD 카드 |
| `ISABattleStatus` | Stage/Wave/Enemies/Cost/HP/Slots 읽기 | BattleSession | 전투 HUD |
| `ISAFxService` | PlayFx | ProceduralFxSubsystem | 유닛, 효과, 세션, 로비 |
| `ISAFloatingTextService` | ShowText | ProceduralFxSubsystem | 데미지 팝업, 배너 |
| `ISASpawnPointProvider` | Commander/Ally/Enemy/Boss Spawn | ArenaBuilder | 세션 |
| `ISAProfileStorage` | Has/Save/Load/Delete | SaveGameStorage, MemoryStorage | ProfileSubsystem |
| `ISAGameFlow` | RequestPull/OpenFormation/StartBattle/ReturnToLobby/Reset/Quit | GameMode | 모든 화면 |
| `ISAProfileReader` | GetGems/Stage/Pity/Owned/Formation | ProfileSubsystem | 로비, 편성, 결과 |
| `ISAFormationEditor` | ToggleFormationMember, GetMaxFormationSize | ProfileSubsystem | 편성 화면 |
| `ISAGachaInfo` | GetPullCost, GetRarityRate, GetHardPity | GachaSubsystem | 로비 |

## 6. 클래스 다이어그램

### 6.1 전투 (Mermaid)
```mermaid
classDiagram
    direction LR
    class ISACombatant{<<interface>>}
    class ISADamageable{<<interface>>}
    class ISAHealable{<<interface>>}
    class ISAModifiable{<<interface>>}
    class ISAItemCollector{<<interface>>}
    class ISABattleCommands{<<interface>>}
    class ISABattleStatus{<<interface>>}
    class ISACombatantQuery{<<interface>>}
    class ISASkillCostPool{<<interface>>}
    class ISARewardSink{<<interface>>}

    ACharacter <|-- ASAUnit
    ACharacter <|-- ASACommander
    ISACombatant <|.. ASAUnit
    ISADamageable <|.. ASAUnit
    ISAHealable <|.. ASAUnit
    ISAModifiable <|.. ASAUnit
    ISACombatant <|.. ASACommander
    ISADamageable <|.. ASACommander
    ISAItemCollector <|.. ASACommander

    ASAUnit *-- USAHealthComponent
    ASAUnit *-- USAStatsComponent
    ASAUnit *-- USAUnitBrainComponent
    ASAUnit *-- USAHitFlashComponent
    USAUnitBrainComponent o-- USATargetSelector
    USAUnitBrainComponent o-- USAAttackBehavior
    USATargetSelector <|-- USATargetSelector_Nearest
    USATargetSelector <|-- USATargetSelector_LowestHealth
    USAAttackBehavior <|-- USAAttackBehavior_Melee
    USAAttackBehavior <|-- USAAttackBehavior_Ranged

    ISABattleCommands <|.. ASABattleSession
    ISABattleStatus <|.. ASABattleSession
    ASABattleSession o-- USADamageFormula
    ASABattleSession o-- USAWaveComposer
    ASABattleSession o-- USABattleRuleEvaluator
    ASABattleSession o-- USACombatantRegistry
    ASABattleSession o-- USABattleCostPool
    ASABattleSession o-- USABattleRewards
    ASABattleSession o-- USAUnitFactory
    ASABattleSession o-- FSASkillExecutor
    ISACombatantQuery <|.. USACombatantRegistry
    ISASkillCostPool <|.. USABattleCostPool
    ISARewardSink <|.. USABattleRewards
    USADamageFormula <|-- USAElementalDamageFormula
    USAWaveComposer <|-- USAScalingWaveComposer

    FSASkillExecutor o-- USATargetingRule
    FSASkillExecutor o-- USASkillEffect
    USATargetingRule <|-- USATargeting_NearestEnemyArea
    USATargetingRule <|-- USATargeting_AllAllies
    USATargetingRule <|-- USATargeting_RandomEnemies
    USATargetingRule <|-- USATargeting_Self
    USASkillEffect <|-- USASkillEffect_Damage
    USASkillEffect <|-- USASkillEffect_Heal
    USASkillEffect <|-- USASkillEffect_StatModifier
    USASkillEffect <|-- USASkillEffect_Projectile
    USASkillEffect <|-- USASkillEffect_AddCost
    USASkillEffect <|-- USASkillEffect_AddGems
```

### 6.2 가챠 / 프로필 / UI (텍스트 다이어그램)
```
USAGachaSubsystem ──(implements)──▶ ISAGachaInfo
 ├─ USAGachaRateTable (abstract) ◀── USAConfigGachaRates      : 확률·천장·비용
 ├─ USAGachaRoller                                            : 등급 추첨 규칙 (천장, 10연 보장)
 ├─ USAGachaPoolSelector (abstract) ◀── USAUniformPoolSelector : 등급 내 몬스터 선택
 └─ USAGachaTransaction                                       : 검사 → 계산 → 커밋 (원자적)
       uses ▶ USACurrencyWallet, USAMonsterRoster, USAPityTracker

USAProfileSubsystem ──(implements)──▶ ISAProfileReader, ISAFormationEditor
 ├─ USACurrencyWallet  ├─ USAMonsterRoster  ├─ USATeamFormation  ├─ USAPityTracker
 ├─ FSAProfileMapper                                          : FSAProfileData ⇄ 런타임 객체
 └─ ISAProfileStorage ◀── USASaveGameStorage (USASaveGame) / USAMemoryProfileStorage(테스트)

ASASummonArenaGameMode ──(implements)──▶ ISAGameFlow
 ├─ USAScreenRouter ──creates──▶ USAWidgetBase (abstract)
 │                                ├─ USALobbyScreen ├─ USAGachaResultScreen ├─ USAFormationScreen
 │                                ├─ USABattleHUDScreen ├─ USAResultScreen └─ USAMonsterCardWidget
 ├─ ASALobbyStage ──spawns──▶ ASADisplayMonster
 ├─ ASAArenaBuilder ──(implements)──▶ ISASpawnPointProvider
 └─ ASABattleSession

USADataSubsystem
 └─ USAMonsterCatalog / USAEnemyCatalog / USASkillCatalog / USAAppearanceCatalog / USAItemCatalog (abstract)
      ◀── USAJson*Catalog ── FSAJsonLoader (I/O) ── FSADataValidator (무결성)
```

### 6.3 게임 흐름 상태 머신
```mermaid
stateDiagram-v2
    [*] --> Boot
    Boot --> Lobby: BootstrapWorld (아레나·세션·로비 스폰, 의존성 주입)
    Lobby --> Summoning: RequestPull (젬 충분)
    Summoning --> GachaResult: 빛기둥 연출 완료
    GachaResult --> Lobby: OK
    Lobby --> Formation: RequestOpenFormation
    Formation --> Lobby: DONE
    Lobby --> Battle: RequestStartBattle
    Battle --> BattleResult: OnBattleFinished (2초 후 결과 화면)
    BattleResult --> Lobby: RETURN TO LOBBY
```
상태에 맞지 않는 요청(예: 전투 중 가챠)은 GameMode 가 거절 → UI 는 상태를 몰라도 안전.

### 6.4 주요 시퀀스: EX 스킬 발동
```mermaid
sequenceDiagram
    participant Key as 키 1 / HUD 카드
    participant Cmd as ASACommander
    participant BS as ASABattleSession (ISABattleCommands)
    participant Ex as FSASkillExecutor
    participant TR as USATargetingRule (CDO)
    participant SE as USASkillEffect (CDO)
    participant T as 대상 (ISADamageable/ISAHealable/ISAModifiable)
    Key->>Cmd: Skill1
    Cmd->>BS: TryActivateTeamSkill(0)
    BS->>BS: 코스트 확인
    BS->>Ex: Execute(Targeting, Effects, Context)
    Ex->>TR: Select(Context) — 레지스트리에서 "NearestEnemyArea" 로 찾음
    TR-->>Ex: 대상 목록 (없으면 false → 코스트 미소모)
    loop 효과 N개
        Ex->>SE: Apply(Context, Spec, Selection)
        SE->>T: ReceiveDamage / ReceiveHeal / AddStatModifier
    end
    Ex-->>BS: 성공
    BS->>BS: 코스트 차감, 스킬명 팝업
```

## 7. SOLID 적용 명세

### S — 단일 책임 원칙 (Single Responsibility)
> "클래스를 바꾸는 이유는 하나뿐이어야 한다."

| 기능 | 하나의 일만 하는 클래스로 분리 |
|---|---|
| 가챠 | 확률값(`RateTable`) / 등급 추첨(`Roller`) / 몬스터 선택(`PoolSelector`) / 실행 순서·원자성(`Transaction`) / 조립(`GachaSubsystem`) |
| 프로필 | 젬(`Wallet`) / 보유(`Roster`) / 편성(`TeamFormation`) / 천장(`PityTracker`) / 변환(`ProfileMapper`) / 저장 매체(`ProfileStorage`) |
| 데이터 | 파일 I/O(`FSAJsonLoader`) / 조회(`Catalog`) / 무결성(`DataValidator`) |
| 전투 1판 | 조율만(`BattleSession`) ← 스폰(`UnitFactory`), 웨이브 타이밍(`WaveDirector`), 웨이브 구성(`WaveComposer`), 코스트(`BattleCostPool`), 보상(`BattleRewards`), 승패(`RuleEvaluator`), 드롭(`DropTable`), 생존자 조회(`CombatantRegistry`) |
| 유닛 | 체력(`HealthComponent`), 능력치·버프(`StatsComponent`), AI(`BrainComponent`), 외형(`AppearanceBuilder`), 색 플래시(`HitFlashComponent`), 머리 위 바(`WorldHealthBarComponent`), 피격 순서(`DamagePipeline`) |
| 아이템 | 표시·획득 감지만(`ItemPickup`) / 드롭 확률(`DropTable`) / 효과 실행은 스킬 실행기 재사용 |
| UI | 화면 교체·입력 모드(`ScreenRouter`) / 흐름 결정(`GameMode`) / 로비 연출(`LobbyStage`) / 표시(`Screens`) |

→ 흔히 "BattleManager" 하나에 몰리는 책임(스폰·웨이브·코스트·승패·드롭·보상)을 8개 클래스로 분해하고, 세션은 순서 조율만 하도록 만든 것이 대표 사례.

### O — 개방-폐쇄 원칙 (Open/Closed)
> "확장에는 열려 있고, 수정에는 닫혀 있다."

**핵심 장치: `TSATypeRegistry<T>`**
```cpp
GetDerivedClasses(TBase::StaticClass(), Classes, true);   // 모든 파생 클래스 자동 수집
const FName Key = Class->GetDefaultObject<TBase>()->GetTypeKey();  // 각 클래스가 자기 키 선언
Entries.Add(Key, DefaultObject);                           // "Damage" -> USASkillEffect_Damage CDO
```
| 확장하고 싶은 것 | 작업 | 기존 코드 수정 |
|---|---|---|
| 몬스터/적 추가 | `Monsters.json` / `Enemies.json` 에 블록 추가 | **0줄** (재컴파일 불필요) |
| 기존 효과 조합 스킬 | `Skills.json` 에 "대상 규칙 + 효과 N개" 조합 | **0줄** |
| 새 효과 (예: 기절) | `USASkillEffect_Stun` 클래스 1개 (`GetTypeKey` = "Stun") | **0줄** (레지스트리 자동 등록) |
| 새 대상 규칙 / 공격 방식 / 타겟 선택 | 파생 클래스 1개 | **0줄** |
| 새 아이템 | `Items.json` (스킬 효과 재사용) | **0줄** |
| 새 외형 | `Appearances.json` 프리셋 | **0줄** |
| 데미지 공식·웨이브 규칙·승패 규칙 교체 | 파생 클래스 + `SetDefaultSubobjectClass` | **0줄** |
| 확률업 배너 | `USAGachaPoolSelector` 파생 | 조립 루트 1줄 |

### L — 리스코프 치환 원칙 (Liskov Substitution)
> "자식 클래스는 부모 클래스 자리에 넣어도 프로그램이 올바르게 동작해야 한다."

각 추상 클래스에 **계약**을 정의하고 모든 파생 클래스가 지킨다.

| 추상 | 계약 | 지키는 이유 |
|---|---|---|
| `USASkillEffect` | 적용한 것이 없으면 false 반환, 상태를 남기지 않음 | 세션이 "실패 = 코스트 미소모" 로 판단 |
| `USATargetingRule` | 살아 있는 대상만 반환, 없으면 빈 배열 | 효과가 죽은 대상을 처리하지 않음 |
| `USATargetSelector` | 후보 중 하나 또는 nullptr | 브레인이 후보 밖 액터를 공격하지 않음 |
| `USAGachaRateTable` | 3등급 합 = 1, HardPity ≥ 1, Cost ≥ 0 (`Configure` 가 보정) | 롤러가 어떤 확률표든 그대로 사용 |
| `USAGachaPoolSelector` | 등급 풀이 비면 낮은 등급으로 내려가 찾고, 없으면 false | 트랜잭션이 실패를 안전하게 처리 |
| `USADamageFormula` | 입력 불변, 결과 ≥ 1 | 유닛이 공식 종류를 몰라도 됨 |
| `ISADamageable` | 죽은 대상은 아무 효과 없음 | 투사체·스킬이 대상 상태를 검사하지 않아도 됨 |
| `ISAProfileStorage` | Load 실패 시 false, 데이터 미변경 | 서브시스템이 SaveGame/메모리 저장소를 구분하지 않음 |

검증 사례: 테스트에서 `USAConfigGachaRates` 를 **SSR/SR 0%** 로 바꿔 끼워도 롤러가 정상 동작 → "확률과 무관하게 50번째는 SSR" 을 결정적으로 검증 (`SummonArena.Gacha.HardPityAt50`). 유닛과 지휘관은 모두 `ISADamageable` 로 취급되어 투사체·스킬이 둘을 구분하지 않는다.

### I — 인터페이스 분리 원칙 (Interface Segregation)
> "클라이언트는 자신이 사용하지 않는 메서드에 의존하지 않아야 한다."

| 분리 사례 | 효과 |
|---|---|
| 피해(`ISADamageable`) / 회복(`ISAHealable`) / 버프(`ISAModifiable`) / 팀·생존(`ISACombatant`) 분리 | 회복 불가 오브젝트가 ReceiveHeal 을 억지로 구현하지 않아도 됨 |
| `ISAItemCollector` 를 지휘관만 구현 | 몬스터는 아이템을 주울 수 없다는 규칙을 타입으로 표현 |
| BattleSession 이 `ISABattleCommands` + `ISABattleStatus` 로 분리 노출 | HUD 는 **읽기 전용** → 적 스폰·승패 조작이 구조적으로 불가능 / 지휘관은 명령 1개만 앎 |
| 스킬 컨텍스트에 `ISACombatantQuery`·`ISASkillCostPool`·`ISARewardSink` 를 따로 전달 | 각 효과는 필요한 것만 사용 (AddCost 효과는 코스트만) |
| 프로필을 `ISAProfileReader`(읽기) / `ISAFormationEditor`(편성 변경)로 분리 | 로비·결과 화면은 프로필을 **바꿀 수 없음**, 편성 화면만 편성 변경 가능 |
| `ISAFxService` / `ISAFloatingTextService` 분리 | 숫자만 띄우는 곳은 이펙트 시스템을 몰라도 됨 |

### D — 의존성 역전 원칙 (Dependency Inversion)
> "상위 모듈은 하위 모듈의 구체 구현이 아니라 추상에 의존해야 한다."

| 상위 모듈 | 의존하는 추상 | 주입 경로 |
|---|---|---|
| `USAGachaRoller` | `USAGachaRateTable`, `FRandomStream` | GachaSubsystem → Initialize |
| `USAGachaTransaction` | Wallet/Roster/Pity/Roller/Selector/Rates | `FSAGachaDependencies` |
| `USAProfileSubsystem` | `ISAProfileStorage` | Initialize (교체: `SetStorage`) |
| `ASABattleSession` | 카탈로그 추상 5종, `ISAFxService`, `ISASpawnPointProvider`, 레지스트리 | `FSABattleDependencies` (GameMode 가 채움) |
| `ASAUnit` / `ASACommander` | `USADamageFormula`, `ISACombatantQuery`, `ISAFxService`, 전략 CDO | `FSAUnitSetup` (UnitFactory 가 채움) |
| 모든 화면 | `ISAGameFlow`, `ISAProfileReader`, `ISAFormationEditor`, `ISAGachaInfo` | `FSAScreenContext` (ScreenRouter 가 주입) |
| 전투 HUD | `ISABattleStatus`, `ISABattleCommands` | `BindBattle` |
| 모든 수치 | `USASettings` (Project Settings / DefaultGame.ini) | 조립 루트만 읽어 값으로 전달 |

→ 구체 클래스(`USAProfileSubsystem`, `ASABattleSession` 등)를 아는 곳은 **조립 루트(GameMode, 서브시스템 Initialize, UnitFactory)** 뿐이다.
→ 이 덕분에 테스트에서 메모리 저장소, 0% 확률표, 고정 시드 공식을 끼워 넣을 수 있다.

## 8. 사용한 디자인 패턴
| 패턴 | 위치 |
|---|---|
| Strategy | TargetSelector, AttackBehavior, TargetingRule, SkillEffect, DamageFormula, WaveComposer, RateTable, PoolSelector |
| Registry + Reflection Factory | `TSATypeRegistry` (GetDerivedClasses + CDO 공유) |
| Composite (데이터 조합) | 스킬 = 대상 규칙 + 효과 N개, 외형 = 부품 N개 |
| Mediator | `ASABattleSession`, `ASASummonArenaGameMode` |
| State Machine | GameMode 흐름, `USAUnitBrainComponent` |
| Facade / Service | `ISAFxService`, `ISAFloatingTextService` |
| Observer | `OnHealthChanged`, `OnDeath`, `OnBattleFinished`, `OnGemsChanged`, `OnProfileChanged`, `OnGachaPulled` |
| Template Method | `USAWidgetBase::BuildRoot → BuildCanvas / Refresh` |
| Factory | `USAUnitFactory`, `FSARuntimeInputFactory`, `FSAAppearanceBuilder` |
| Component | Health / Stats / Brain / HitFlash / HealthBar 를 액터에 조합 (상속 대신 구성) |
| Unit of Work (원자적 트랜잭션) | `USAGachaTransaction` (복사본 계산 → 성공 시 일괄 커밋) |

## 9. 메모리 / 수명 관리
- UObject 멤버는 모두 `UPROPERTY() TObjectPtr` → GC 추적
- 수명이 다른 객체(카탈로그, 타겟, 픽업, 컨트롤러, 에셋 캐시)는 `TWeakObjectPtr`
- 전략 객체는 **상태 없는 CDO 를 공유** → 유닛마다 NewObject 하지 않음 (GC 부담 0)
- 타이머 람다는 `FTimerDelegate::CreateWeakLambda` → 파괴 후 호출돼도 안전
- 전투 종료 시 `ASABattleSession::Cleanup` 이 유닛·지휘관·픽업을 일괄 파괴, 사망 유닛은 숨김 상태로 유지(슬롯 KO 표시용)
