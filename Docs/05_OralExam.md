# 05. 구두 테스트 대비 자료

## 1. 3분 핵심 발표 대본

> 괄호 안은 시연 동작과 대략의 시간입니다. 실제로 말하는 속도에 맞춰 리허설하세요.

**[0:00 ~ 0:20] 소개**
"제 게임은 **Summon Arena** 입니다. 블루 아카이브나 니케처럼 가챠로 몬스터를 소환하고, 3마리를 편성해서 3D 아레나에서 웨이브 전투를 하는 게임입니다. 언리얼 5.8 C++ 로 만들었고, 사운드는 과제 지침대로 제외했습니다."

**[0:20 ~ 0:50] 용량 전략**
"과제 조건이 500MB 이하라서, 게임 고유의 메시·텍스처·맵·위젯 블루프린트·입력 에셋을 **하나도 만들지 않았습니다.** 몬스터는 엔진 기본 도형을 JSON 데이터대로 조합하고, 맵은 엔진의 빈 맵 위에 게임모드가 코드로 아레나를 생성합니다. UI 도 C++ 로 위젯 트리를 조립하고, 입력 액션도 런타임에 만듭니다. 게임 데이터는 JSON 5개, 약 30KB 입니다. 패키징에서는 템플릿 에셋을 쿡 금지 목록에 넣고, 레이트레이싱 셰이더를 끄고, Shipping·압축 패키징을 적용했습니다."

**[0:50 ~ 1:25] 시연 1: 로비 → 10연 소환 → 편성**
(로비에서 SUMMON x10 클릭)
"10연을 누르면 젬 1,200 이 빠지고, 결과 중 **가장 높은 등급의 색으로 빛기둥**이 올라옵니다. SSR 은 보라, SR 은 금색입니다. 확률은 SSR 3%, 10연에 SR 이상 1개 보장, 50회 천장이 있고, 중복은 레벨업됩니다. 뽑기는 젬 차감·천장·보유 목록이 한꺼번에 반영되는 원자적 트랜잭션이라 중간에 실패해도 데이터가 꼬이지 않습니다."
(편성 화면에서 3마리 배치)

**[1:25 ~ 2:05] 시연 2: 전투**
(START STAGE → 이동·사격 → 1번 스킬 → 아이템)
"몬스터는 상태 머신 AI 로 자동 전투하고, 저는 지휘관을 WASD 로 움직이며 자동 조준 사격을 합니다. 코스트가 차면 1·2·3 키로 EX 스킬을 씁니다. 데미지는 속성 상성, 방어력, 치명타가 적용되고 숫자 색으로 구분됩니다. 적을 잡으면 회복·코스트·공격력·젬 아이템이 떨어집니다. 이펙트도 파티클 에셋 없이 인스턴스드 메시로 직접 계산합니다."

**[2:05 ~ 2:50] 설계: SOLID**
"코드는 SOLID 를 기준으로 설계했습니다.
**단일 책임** — 가챠를 확률표, 등급 추첨, 몬스터 선택, 트랜잭션으로 나눴고, 전투도 세션은 조율만 하고 웨이브·코스트·승패·보상은 각각 다른 클래스가 맡습니다.
**개방-폐쇄** — 스킬은 '대상 규칙 + 효과'를 JSON 으로 조합하고, 새 효과 클래스를 만들면 리플렉션 레지스트리가 자동 등록해서 기존 코드는 한 줄도 고치지 않습니다.
**리스코프** — 모든 스킬 효과가 '대상이 없으면 false' 계약을 지켜서, 세션은 실패하면 코스트를 쓰지 않습니다.
**인터페이스 분리** — 전투 HUD 는 읽기 전용 인터페이스만 받아서 전투 상태를 바꿀 수 없습니다.
**의존성 역전** — UI 와 전투는 인터페이스와 추상 클래스에만 의존하고, 구체 클래스 연결은 게임모드 한 곳에서만 합니다."

**[2:50 ~ 3:00] 마무리**
"그래서 가챠 확률·천장·데미지 공식 같은 규칙을 월드 없이 자동화 테스트 20개로 검증했고, 제출 스크립트가 zip 을 만든 뒤 직접 풀어서 검증까지 합니다. 감사합니다."

### 리허설 체크
- [ ] 세이브 초기화 후 시작 (젬 3,600 상태에서 10연 시연)
- [ ] 10연 1회 → 편성 → 출격 → 스킬 1회 → 아이템 1회까지 90초 안에
- [ ] 질문 대비로 `Content/Data/Skills.json`, `Core/SATypeRegistry.h`, `Gacha/SAGachaRoller.cpp` 를 탭으로 열어 두기

---

## 2. 예상 질문 20선과 모범 답변

### A. SOLID 원칙 (1~10)

**Q1. SOLID 중 가장 중점을 둔 원칙과 대표 사례는?**
A. 개방-폐쇄 원칙입니다. `TSATypeRegistry` 가 시작할 때 `GetDerivedClasses` 로 `USASkillEffect` 같은 베이스의 파생 클래스를 모두 찾아서, 각 클래스가 `GetTypeKey()` 로 선언한 키("Damage" 등)에 등록합니다. 그래서 새 효과는 클래스 하나만 추가하면 되고, 팩토리·switch 문·등록 코드는 수정하지 않습니다. 몬스터·스킬 조합·아이템·외형은 JSON 만 고치면 되므로 재컴파일도 필요 없습니다.

**Q2. 단일 책임 원칙은 어떻게 지켰나요? 가챠를 예로 들어 주세요.**
A. 가챠를 다섯 개로 나눴습니다. 확률값은 `USAGachaRateTable`, 등급 추첨과 천장 규칙은 `USAGachaRoller`, 등급 안에서 몬스터 선택은 `USAGachaPoolSelector`, 젬 차감부터 보유 등록까지의 실행 순서는 `USAGachaTransaction`, 이들을 조립하는 건 `USAGachaSubsystem` 입니다. 예를 들어 확률이 바뀌면 확률표만, 픽업 배너를 추가하면 선택기만 바뀝니다.

**Q3. BattleSession 은 하는 일이 많아 보이는데 SRP 위반 아닌가요?**
A. 세션의 책임은 "전투 한 판의 순서 조율" 하나입니다. 스폰은 `USAUnitFactory`, 웨이브 타이밍은 `USAWaveDirector`, 웨이브 구성은 `USAWaveComposer`, 코스트는 `USABattleCostPool`, 승패 판정은 `USABattleRuleEvaluator`, 보상은 `USABattleRewards`, 드롭은 `USADropTable`, 생존자 조회는 `USACombatantRegistry` 가 맡습니다. 세션은 이들을 언제 호출할지만 결정하는 Mediator 입니다.

**Q4. 리스코프 치환 원칙을 지킨 구체적인 예는?**
A. 모든 `USASkillEffect` 는 "적용한 게 없으면 false 를 반환하고 상태를 남기지 않는다"는 계약을 지킵니다. 세션은 효과 종류를 모르고 결과만 보고, 실패하면 코스트를 소모하지 않습니다. 또 테스트에서 확률표를 SSR 0% 로 바꿔 끼워도 롤러가 그대로 동작해서 "50번째는 반드시 SSR" 을 결정적으로 검증했습니다. 유닛과 지휘관도 모두 `ISADamageable` 이라 투사체·스킬이 둘을 구분하지 않습니다.

**Q5. 리스코프를 어기면 어떤 버그가 생기나요?**
A. 예를 들어 어떤 효과가 대상이 없는데 true 를 반환하면, 플레이어는 아무 일도 없이 코스트만 잃습니다. 또 어떤 확률표가 세 등급 합을 1 이 아니게 반환하면 롤러가 잘못된 등급을 냅니다. 그래서 `USAConfigGachaRates::Configure` 가 값을 계약에 맞게 보정합니다.

**Q6. 인터페이스 분리 원칙은 어디에 적용했나요?**
A. 전투 세션은 하나지만 밖으로는 작은 인터페이스로만 노출합니다. HUD 는 읽기 전용 `ISABattleStatus`, 지휘관은 스킬 명령 하나만 있는 `ISABattleCommands` 를 받습니다. 그래서 HUD 가 실수로 적을 스폰하거나 승패를 바꾸는 건 구조적으로 불가능합니다. 대상 쪽도 피해·회복·버프·팀 정보를 `ISADamageable`, `ISAHealable`, `ISAModifiable`, `ISACombatant` 로 나눴고, 아이템 획득은 지휘관만 `ISAItemCollector` 를 구현합니다.

**Q7. 프로필도 인터페이스를 나눴다고 했는데 왜 그랬나요?**
A. 로비·결과 화면은 프로필을 읽기만 하면 되고, 편성 화면만 편성을 바꿔야 합니다. 그래서 `ISAProfileReader` 와 `ISAFormationEditor` 로 나눠서, 읽기 화면이 데이터를 바꿀 수 있는 경로 자체를 없앴습니다. 같은 서브시스템이 두 인터페이스를 모두 구현합니다.

**Q8. 의존성 역전 원칙은 어떻게 적용했나요?**
A. 상위 모듈이 구체 클래스가 아니라 추상에 의존합니다. 화면은 `ISAGameFlow`, `ISAProfileReader` 같은 인터페이스만 알고, 유닛은 `USADamageFormula` 추상과 `ISAFxService` 만 압니다. 구체 클래스끼리의 연결은 게임모드, 서브시스템 Initialize, UnitFactory 같은 조립 루트에서만 하고, `FSAScreenContext`·`FSABattleDependencies`·`FSAUnitSetup` 같은 구조체로 주입합니다.

**Q9. DIP 로 실제로 얻은 이득이 있나요?**
A. 테스트입니다. 가챠 롤러에 0% 확률표와 고정 시드 난수를 주입해서 천장과 10연 보장을 결정적으로 검증했고, 프로필 저장은 디스크 대신 `USAMemoryProfileStorage` 를 끼워 저장/로드 왕복을 테스트했습니다. 또 이펙트를 `ISAFxService` 로 호출하기 때문에 나중에 Niagara 구현으로 바꿔도 게임 코드는 바뀌지 않습니다.

**Q10. 전략 객체를 유닛마다 만들면 GC 부담이 크지 않나요?**
A. 전략 클래스는 상태 없이 const 메서드만 갖도록 설계해서, 레지스트리가 각 클래스의 CDO(기본 객체) 하나를 모든 유닛이 공유합니다. 유닛마다 NewObject 를 하지 않으므로 생성·GC 비용이 없습니다. 상태가 필요한 것(체력, 버프, 쿨다운)은 컴포넌트에 둡니다.

### B. 500MB 용량 절감 (11~16)

**Q11. 500MB 이하로 만든 핵심 기법을 요약하면?**
A. 네 가지입니다. ① 게임 에셋을 만들지 않고 전부 코드와 엔진 기본 도형으로 생성, ② 템플릿 에셋 폴더를 `DirectoriesToNeverCook` 에 넣고 맵은 엔진 빈 맵 하나만 쿡, ③ 레이트레이싱·스킨캐시 셰이더를 끄고 셰이더 코드 공유, ④ Shipping·Pak·IoStore·압축, 디버그 파일·크래시 리포터 제외, 미사용 플러그인 5개 비활성화입니다.

**Q12. 메시 없이 몬스터 외형은 어떻게 만들었나요?**
A. `/Engine/BasicShapes` 의 구·큐브·실린더·원뿔을 `UStaticMeshComponent` 로 여러 개 붙이고, `BasicShapeMaterial` 의 Color 파라미터를 동적 머티리얼로 바꿉니다. 어떤 도형을 어디에 붙일지는 `Appearances.json` 데이터이고, `FSAAppearanceBuilder` 가 역할→몸통 모양, 속성→색, 등급→왕관, 보스→뿔 규칙으로 조립합니다.

**Q13. 코드에서 경로로 불러오는 엔진 에셋은 패키지에 빠지지 않나요?**
A. 맞습니다. `LoadObject` 로 문자열 경로를 쓰면 쿡커가 참조를 추적하지 못합니다. 그래서 `DirectoriesToAlwaysCook` 에 `/Engine/BasicShapes`, `/Engine/EngineFonts`, 지휘관 마네킹 폴더를 넣었습니다. 한글 폰트 ttf 는 `DirectoriesToAlwaysStageAsNonUFS` 로 파일 그대로 배포합니다. JSON 은 에셋이 아니라서 `DirectoriesToAlwaysStageAsUFS` 로 pak 에 포함시켰고, 혹시 빠져도 내장 데이터로 실행되도록 폴백을 넣었습니다.

**Q14. 맵 파일이 없는데 어떻게 게임이 실행되나요?**
A. 시작 맵을 엔진에 기본으로 있는 빈 맵 `/Engine/Maps/Entry` 로 지정하고, 전역 게임모드 `ASASummonArenaGameMode` 가 BeginPlay 다음 틱에 아레나·로비·전투 세션을 스폰합니다. 바닥·벽·조명·하늘·안개까지 `ASAArenaBuilder` 가 컴포넌트로 만듭니다. 다음 틱에 하는 이유는 월드의 BeginPlay 처리가 끝난 뒤 스폰해야 스폰한 액터의 BeginPlay 가 바로 호출되기 때문입니다.

**Q15. 파티클 에셋 없이 이펙트는 어떻게 만들었나요?**
A. 두 가지입니다. `ASAFxActor` 는 도형 하나를 ease-out 으로 키우거나 줄이면서 색과 포인트 라이트를 페이드합니다(빛기둥, 충격파). `ASAParticleBurstActor` 는 인스턴스드 스태틱 메시로 작은 도형 N개를 한 번에 그리고, 각 입자의 속도·중력·공기저항·회전을 매 틱 직접 적분합니다. 피격 시 머티리얼 색을 순간 바꾸는 `USAHitFlashComponent` 도 있습니다. 모두 `ISAFxService` 뒤에 숨어 있습니다.

**Q16. 위젯 블루프린트 없이 UI 는 어떻게 만들었나요? 한글은요?**
A. `UUserWidget::RebuildWidget` 을 오버라이드해서 `WidgetTree->ConstructWidget` 으로 캔버스·텍스트·버튼을 코드로 조립합니다. 공통 헬퍼는 `USAWidgetBase` 에 있고 화면은 `BuildCanvas` 와 `Refresh` 만 구현합니다(템플릿 메서드). 버튼은 UFUNCTION 만 바인딩되므로 `USACallbackButton` 이 람다를 감쌉니다. 엔진 기본 폰트에는 한글 글리프가 없어서, 무료 오픈 폰트 Pretendard(SIL OFL) ttf 를 런타임에 `FCompositeFont` 로 로드해 `SAFonts::Make(크기)` 하나로 모든 텍스트에 적용했습니다. 문자열은 코드에 하드코딩하지 않고 `Strings.json` 의 키로 찾습니다(`SAText::Get/Format`). 그래서 다른 언어 파일로 바꾸기만 하면 번역이 됩니다. TextRender 는 한글을 못 그려서 머리 위 이름표·데미지 숫자는 화면 공간 `UWidgetComponent` 로 바꿨습니다.

### C. 시스템 구현 (17~20)

**Q17. 가챠 확률·천장·10연 보장은 어떻게 구현하고 검증했나요?**
A. `USAGachaRoller` 가 0~1 난수 하나로 SSR(3%) → SR(+18.5%) 누적 구간을 판정합니다. 매 뽑기마다 천장 스택을 올리고 50 이 되면 SSR 확정, SSR 이 나오면 0 으로 리셋합니다. 10개 묶음 마지막까지 SR 이상이 없으면 마지막을 SR 로 올립니다. 테스트로 20만 회 분포가 3% / 18.5% / 78.5% 에 맞는지, 0% 확률에서도 50번째가 SSR 인지, 10·20·15·1연에서 보장이 정확한지 확인했습니다.

**Q18. 뽑기 도중 실패하면 젬만 사라지지 않나요?**
A. `USAGachaTransaction` 이 두 단계로 처리합니다. 계산 단계에서는 천장 상태의 **복사본**으로 추첨하고 몬스터를 고르기만 합니다. 여기서 하나라도 실패하면 바로 반환해서 아무것도 바뀌지 않습니다. 모두 성공한 뒤에 젬 차감 → 천장 커밋 → 보유 등록을 한 번에 합니다. 젬이 부족한 경우 아무 상태도 바뀌지 않는다는 것도 테스트로 확인했습니다.

**Q19. 데미지 공식과 몬스터 AI 를 설명해 주세요.**
A. 피해 = 기본 피해 × 상성(1.5/0.75/1) × 100/(100+방어) × 0.95~1.05 × 치명타 1.5, 최소 1 입니다. 나눗셈형 방어라 방어가 높아도 0 이 되지 않습니다. AI 는 `USAUnitBrainComponent` 의 Idle/Chasing/Attacking 상태 머신으로, 0.6초마다 타겟 선택 전략으로 대상을 고르고 사거리 밖이면 이동, 안이면 공격 방식 전략으로 공격합니다. Behavior Tree·NavMesh 에셋 없이 평평한 아레나에서 직접 이동 입력을 넣습니다.

**Q20. 저장은 어떻게 하고, 무엇을 저장하나요?**
A. `FSAProfileData` 에 젬, 스테이지, 보유 몬스터(ID·레벨·중복 수), 편성 3칸, 천장 스택, 스키마 버전을 담습니다. 저장 매체는 `ISAProfileStorage` 인터페이스로 추상화했고 기본 구현이 SaveGame 슬롯입니다. 변환은 `FSAProfileMapper` 가 맡아서, 로드할 때 빈 ID·중복·레벨 범위 같은 잘못된 값을 정리합니다. 뽑기, 편성 변경, 전투 종료, 게임 종료 때 저장합니다.

---

## 3. "코드 보여 주세요" 대응표
| 요청 | 파일 | 위치 |
|---|---|---|
| OCP 레지스트리 | `Core/SATypeRegistry.h` | `Build()` |
| 스킬 데이터 조합 | `Content/Data/Skills.json` | `skill_riptide` |
| 가챠 천장 / 10연 | `Gacha/SAGachaRoller.cpp` | `RollBatch` |
| 원자적 트랜잭션 | `Gacha/SAGachaTransaction.cpp` | `Execute` |
| 데미지 공식 | `Combat/SADamageFormula.cpp` | `Calculate` |
| 인터페이스 분리 | `Core/SAInterfaces.h`, `UI/SAUIInterfaces.h` | 파일 전체 |
| 스킬 실패 시 코스트 미소모 | `Battle/SABattleSession.cpp` | `TryActivateTeamSkill` |
| 조립 루트 | `Game/SASummonArenaGameMode.cpp` | `BootstrapWorld` |
| UI 코드 생성 | `UI/SAWidgetBase.cpp` | `RebuildWidget`, `BuildRoot` |
| 코드 파티클 | `FX/SAParticleBurstActor.cpp` | `Tick` |
| 용량 설정 | `Config/DefaultGame.ini` | `[ProjectPackagingSettings]` |

## 4. 본인 상황에 맞게 채울 것
- 실제 패키지 용량: ______ MB / 제출 zip 용량: ______ MB (`MakeSubmission` 출력값)
- AI 활용 방식 (질문 받으면): 설계 방향과 요구사항은 본인이 정하고, AI 로 코드 초안과 문서를 만들었으며, 직접 빌드·실행·테스트하며 구조를 이해하고 수정했다 — **실제로 한 작업에 맞게 고쳐서 답할 것**
