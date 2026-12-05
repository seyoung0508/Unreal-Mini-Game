# 01. 게임 기획서 — Summon Arena

## 1. 게임 개요

| 항목 | 내용 |
|---|---|
| 제목 | Summon Arena (서먼 아레나) |
| 장르 | 가챠 수집형 + 3D 실시간 웨이브 전투 (자동 전투 + 플레이어 직접 조작) |
| 레퍼런스 | 블루 아카이브 (코스트 기반 EX 스킬, 등급 색 소환 연출), 승리의 여신: 니케 (편성·웨이브) |
| 엔진 / 언어 | Unreal Engine 5.8 / C++ (UMG, Enhanced Input, SaveGame) |
| 플랫폼 | Windows 64bit |
| 플레이 시간 | 1스테이지 약 1~2분, 스테이지 무한 진행 |
| 제약 | 패키지 500MB 이하, 사운드 제외, 영문 프로젝트/파일명, SOLID 준수 |

### 컨셉
> **"뽑고 → 편성하고 → 지휘한다."**
> 가챠로 얻은 몬스터들이 스스로 싸우고, 플레이어는 지휘관으로서 위치 선정·사격·아이템 획득·스킬 타이밍으로 전황을 바꾼다.

### 아트 방향 (용량 0 아트)
몬스터는 **엔진 기본 도형(구·큐브·실린더·원뿔)** 을 조합하고 동적 머티리얼로 색을 입힌다. 지휘관은 UE 템플릿의 무료 마네킹(SKM_Manny_Simple + ABP_Unarmed 걷기/달리기 애니메이션)을 사용한다.

> 확장: `Appearances.json` 의 각 파트에 `"MeshAsset": "/Game/폴더/SM_이름.SM_이름"` 을 적으면 기본 도형 대신 무료 에셋(StaticMesh)을 사용한다. 경로가 틀리거나 에셋이 없으면 자동으로 기본 도형으로 대체된다. 패키징하려면 그 폴더를 `DirectoriesToAlwaysCook` 에 추가한다.
몬스터 외형은 데이터(`Appearances.json`)로 정의되어 역할·속성·등급에 따라 자동으로 달라진다.

| 데이터 | 외형 규칙 |
|---|---|
| Role | Striker = 45° 회전 큐브, Tank = 큰 큐브 + 방패, Shooter = 실린더 + 포신, Healer = 구 + 후광 |
| Element | 몸 색: Fire 빨강 / Water 파랑 / Nature 초록 / Light 노랑 / Dark 보라 |
| Rarity | SSR 금색 왕관(원뿔), SR 금색 안테나 |
| 팀 | 적은 어두운 색 + 빨간 눈, 보스는 붉은 뿔 + 크기 1.7배 |

## 2. 핵심 게임 루프

```mermaid
flowchart LR
    L[로비] -->|젬 소모| G[가챠 소환]
    G --> P[빛기둥 연출] --> R[결과 카드]
    R --> L
    L --> F[편성 3마리] --> L
    L -->|출격| B[웨이브 전투]
    B -->|승리: 젬 + 다음 스테이지| E[결과 화면]
    B -->|패배: 위로 젬| E
    E --> L
```

```
[젬] --가챠--> [몬스터/레벨업] --편성--> [전투력] --클리어--> [젬 보상 + 스테이지 상승] --> [젬] ...
```

- 시작 시 **3,600 젬(10연 3회분)** + R 몬스터 2마리(Pebble Golem, Bubble Slime) 지급 → 첫 판부터 바로 전투 가능
- 패배해도 위로 젬(50 + 보너스)이 들어와 다시 뽑을 수 있다

## 3. 가챠 시스템

| 규칙 | 값 | 설정 위치 |
|---|---|---|
| 1회 비용 | 120 젬 (10연 1,200 젬) | `USASettings.GachaRates.CostPerPull` |
| 확률 | SSR 3% / SR 18.5% / R 78.5% | `GachaRates.SSRRate / SRRate` |
| 10연 보장 | 10개 묶음 안에 SR 이상이 없으면 10번째를 SR 로 승급 | `GuaranteeBatchSize = 10` |
| 천장 | 마지막 SSR 이후 **50번째** 뽑기는 SSR 확정, SSR 획득 시 스택 0 | `HardPity = 50` |
| 중복 | 이미 보유 → Lv +1 (최대 10), 레벨당 HP/ATK/DEF +8% | `MaxMonsterLevel`, `StatGrowthPerLevel` |
| 원자성 | 젬 부족/풀 오류 시 젬·천장·보유 목록 모두 변경 없음 | `USAGachaTransaction` |
| 연출 | 결과 중 **최고 등급 색**의 빛기둥 (R 하늘색 / SR 금색 / SSR 보라) → 10연이면 제단 둘레 10개 폭발 → 최고 등급 몬스터 등장 | `ASALobbyStage` |

### 가챠 기대값 (검산)
| 항목 | 값 |
|---|---|
| 천장 전(49회 이내) SSR 을 얻을 확률 | 1 − 0.97^49 ≈ **77.5%** |
| SSR 1장까지 기대 뽑기 수 (천장 포함) | Σ 0.97^k (k=0..49) ≈ **26.1회 ≈ 3,128 젬** |
| 시작 젬으로 SSR 을 얻을 확률 (30회) | 1 − 0.97^30 ≈ **59.9%** |

## 4. 전투 시스템

### 4.1 진행
| 항목 | 규칙 |
|---|---|
| 웨이브 수 | 3 (5스테이지부터 4) |
| 웨이브 적 수 | clamp(2 + 웨이브번호(0부터) + 스테이지/2, 2, 8) |
| 적 레벨 | 스테이지 + 웨이브번호 |
| 보스 | 마지막 웨이브에 가장 HP 가 높은 적을 HP ×4, ATK ×1.6, 크기 ×1.7, Lv+1 로 강화 |
| 승리 | 모든 웨이브의 적 전멸 |
| 패배 | 지휘관 사망 **또는** 아군 몬스터 전멸 |
| 보상 | 승리: 300 + 100 × 스테이지 + 보너스 젬 / 패배: 50 + 보너스 젬 |

| 스테이지 | 웨이브별 적 수 (+보스) | 적 레벨 | 보스 레벨 | 승리 보상 |
|---:|---|---|---:|---:|
| 1 | 2 / 3 / 4 +1 | 1 / 2 / 3 | 4 | 400 |
| 2 | 3 / 4 / 5 +1 | 2 / 3 / 4 | 5 | 500 |
| 3 | 3 / 4 / 5 +1 | 3 / 4 / 5 | 6 | 600 |
| 4 | 4 / 5 / 6 +1 | 4 / 5 / 6 | 7 | 700 |
| 5 | 4 / 5 / 6 / 7 +1 | 5 / 6 / 7 / 8 | 9 | 800 |
| 6 | 5 / 6 / 7 / 8 +1 | 6 / 7 / 8 / 9 | 10 | 900 |

### 4.2 데미지 공식
```
최종 피해 = 기본 피해 × 상성 배율 × 100 / (100 + 방어력) × 난수(0.95 ~ 1.05) × (치명타 시 1.5)
          (반올림, 최소 1)
기본 피해 = 공격자 ATK (기본 공격) 또는 ATK × AttackRatio (스킬)
```

| 공격 \ 방어 | Fire | Water | Nature | Light | Dark |
|---|:-:|:-:|:-:|:-:|:-:|
| **Fire** | 1.0 | 0.75 | **1.5** | 1.0 | 1.0 |
| **Water** | **1.5** | 1.0 | 0.75 | 1.0 | 1.0 |
| **Nature** | 0.75 | **1.5** | 1.0 | 1.0 | 1.0 |
| **Light** | 1.0 | 1.0 | 1.0 | 1.0 | **1.5** |
| **Dark** | 1.0 | 1.0 | 1.0 | **1.5** | 1.0 |

계산 예 (난수·치명타 제외)
| 공격자 | 대상 | 계산 | 피해 |
|---|---|---|---:|
| Aurora Drake (Light, ATK 190) | Brute Lv1 (Fire, DEF 45) | 190 × 1.0 × 100/145 | 131 |
| Aurora Drake (Light, ATK 190) | Wisp Lv1 (Dark, DEF 15) | 190 × 1.5 × 100/115 | 248 |
| Goo Lv1 (Water, ATK 70) | Pebble Golem (Nature, DEF 60) | 70 × 0.75 × 100/160 | 33 |

데미지 숫자 색: 흰색(보통) / 노랑(상성 유리) / 회색(상성 불리) / 주황빨강 + "!"(치명타)

### 4.3 EX 코스트 (블루 아카이브 방식)
| 항목 | 값 |
|---|---|
| 최대 코스트 | 10 |
| 자연 회복 | 초당 0.55 (약 1.8초에 1) |
| 시작 코스트 | 3 |
| 적 처치 보너스 | +0.5 |
| 코스트 아이템 | +3 |
| 발동 실패 | 대상이 없으면 스킬이 실행되지 않고 **코스트도 소모하지 않음** |

### 4.4 지휘관 (플레이어)
| 조작 | 기능 |
|---|---|
| WASD | 이동 (비스듬한 탑다운 고정 카메라) |
| Space / 좌클릭 | 사격 (0.3초 간격, 1600 거리 내 가장 가까운 적 자동 조준 유도탄) |
| 1 / 2 / 3 | 편성 슬롯 1·2·3 몬스터의 EX 스킬 (HUD 카드 클릭도 가능) |
| 아이템 위로 이동 | 획득 (지휘관만 가능) |

지휘관 능력치: HP 900, ATK 75, DEF 35, 속성 Light, 치명 15%, 이동속도 600. **지휘관이 쓰러지면 패배.**

### 4.5 몬스터 AI
- 상태 머신: Idle → Chasing(사거리 밖이면 접근) → Attacking(사거리 안이면 공격 간격마다 공격)
- 0.6초마다 타겟 재선정: `Nearest`(가장 가까운 적) / `LowestHealth`(체력 비율 최저, 마무리형)
- 공격 방식: `Melee`(즉시 피해) / `Ranged`(유도 투사체)

## 5. 밸런싱 테이블

### 아군 몬스터 12종 (Lv.1 기준)

| 등급 | 이름 | 속성 | 역할 | HP | ATK | DEF | 이동 | 사거리 | 공격간격 | 치명 | 기본공격 / 타겟 | EX 스킬 (코스트) |
|---|---|---|---|---:|---:|---:|---:|---:|---:|---:|---|---|
| SSR | Aurora Drake | Light | Shooter | 2600 | 190 | 45 | 380 | 750 | 1.1s | 20% | Ranged / Nearest | Prism Rain (5) |
| SSR | Inferno Titan | Fire | Tank | 4200 | 150 | 80 | 320 | 190 | 1.4s | 10% | Melee / Nearest | Magma Slam (5) |
| SSR | Abyss Queen | Dark | Healer | 2400 | 150 | 40 | 360 | 650 | 1.2s | 15% | Ranged / LowestHealth | Night Bloom (4) |
| SR | Tide Knight | Water | Striker | 2400 | 150 | 50 | 420 | 170 | 1s | 15% | Melee / Nearest | Riptide (4) |
| SR | Thorn Archer | Nature | Shooter | 1900 | 145 | 35 | 380 | 720 | 1.1s | 20% | Ranged / LowestHealth | Bramble Volley (4) |
| SR | Ember Fox | Fire | Striker | 2100 | 140 | 40 | 460 | 160 | 0.9s | 18% | Melee / LowestHealth | War Cry (3) |
| SR | Moon Priest | Light | Healer | 2000 | 120 | 40 | 360 | 620 | 1.3s | 10% | Ranged / Nearest | Moonlight (4) |
| R | Pebble Golem | Nature | Tank | 2200 | 90 | 60 | 320 | 170 | 1.3s | 5% | Melee / Nearest | Rock Toss (3) |
| R | Bubble Slime | Water | Healer | 1700 | 85 | 35 | 340 | 600 | 1.3s | 5% | Ranged / Nearest | Splash Heal (3) |
| R | Spark Imp | Fire | Shooter | 1500 | 105 | 25 | 380 | 680 | 1.1s | 10% | Ranged / Nearest | Spark Shot (3) |
| R | Shade Bat | Dark | Striker | 1600 | 110 | 30 | 480 | 160 | 0.9s | 12% | Melee / LowestHealth | Frenzy (3) |
| R | Sun Sprout | Light | Striker | 1800 | 100 | 40 | 400 | 170 | 1.1s | 8% | Melee / Nearest | Sunburst (3) |

### 적 5종 (Lv.1 기준, 레벨 = 스테이지 + 웨이브 번호)

| 이름 | 속성 | 역할 | HP | ATK | DEF | 사거리 | 공격간격 | 기본공격 / 타겟 |
|---|---|---|---:|---:|---:|---:|---:|---|
| Goo | Water | Healer | 900 | 70 | 25 | 160 | 1.4s | Melee / Nearest |
| Brute | Fire | Tank | 1400 | 80 | 45 | 180 | 1.6s | Melee / Nearest |
| Wisp | Dark | Shooter | 700 | 75 | 15 | 600 | 1.5s | Ranged / LowestHealth |
| Thornling | Nature | Striker | 850 | 85 | 20 | 160 | 1.1s | Melee / Nearest |
| Glare | Light | Shooter | 750 | 80 | 20 | 620 | 1.4s | Ranged / Nearest |

### EX 스킬 (아군 12종)

| 스킬 | 사용 몬스터 | 코스트 | 대상 규칙 → 효과 |
|---|---|---:|---|
| Prism Rain | Aurora Drake | 5 | RandomEnemies (Count 6) → Projectile(AttackRatio 1.2, Speed 1700) |
| Magma Slam | Inferno Titan | 5 | NearestEnemyArea (Radius 520) → Damage(AttackRatio 3) |
| Night Bloom | Abyss Queen | 4 | AllAllies → Heal(AttackRatio 2.6) |
| Riptide | Tide Knight | 4 | NearestEnemyArea (Radius 380) → Damage(AttackRatio 2.2) + StatModifier(DefenseMul 0.8, Duration 5) |
| Bramble Volley | Thorn Archer | 4 | RandomEnemies (Count 5) → Projectile(AttackRatio 0.9, Speed 1600) |
| War Cry | Ember Fox | 3 | AllAllies → StatModifier(AttackMul 1.4, Duration 8) |
| Moonlight | Moon Priest | 4 | AllAllies → Heal(AttackRatio 2) |
| Rock Toss | Pebble Golem | 3 | NearestEnemyArea (Radius 320) → Damage(AttackRatio 1.6) |
| Splash Heal | Bubble Slime | 3 | AllAllies → Heal(AttackRatio 1.4) |
| Spark Shot | Spark Imp | 3 | RandomEnemies (Count 3) → Projectile(AttackRatio 0.8, Speed 1600) |
| Frenzy | Shade Bat | 3 | AllAllies → StatModifier(AttackMul 1.3, Duration 6) |
| Sunburst | Sun Sprout | 3 | NearestEnemyArea (Radius 300) → Damage(AttackRatio 1.5) |

### 드롭 아이템 4종

| 아이템 | 드롭 가중치 | 대상 규칙 → 효과 |
|---|---:|---|
| HEAL +20% | 30 (30%) | AllAllies → Heal(MaxHealthRatio 0.2) |
| COST +3 | 30 (30%) | Self → AddCost(Amount 3) |
| ATK UP | 20 (20%) | AllAllies → StatModifier(AttackMul 1.3, Duration 10) |
| GEM +40 | 20 (20%) | Self → AddGems(Amount 40) |

### 레벨 성장
| 레벨 | 1 | 2 | 3 | 5 | 10 (최대) |
|---|---:|---:|---:|---:|---:|
| HP/ATK/DEF 배율 | ×1.00 | ×1.08 | ×1.16 | ×1.32 | ×1.72 |

### 경제 설계 의도
| 항목 | 값 | 의도 |
|---|---|---|
| 시작 젬 | 3,600 | 10연 3회 → 약 60% 확률로 첫 SSR, SR 은 최소 3장 보장 |
| 스테이지 1 승리 | 400 (+보너스) | 단차 3회분 → 클리어할 때마다 뽑을 수 있는 감각 |
| 스테이지 5 승리 | 800 (+보너스) | 후반일수록 10연까지 필요한 판 수 감소 |
| 패배 위로금 | 50 (+보너스) | 막혀도 조금씩 전력 보강 가능 |

## 6. 화면 구성 (게임 내 텍스트는 한글: Pretendard 폰트 + `Content/Data/Strings.json` 문자열 표)

| 화면 | 구성 |
|---|---|
| 로비 | 젬, 다음 스테이지, 천장 스택, 도감, 현재 편성 / SUMMON x1·x10, TEAM FORMATION, START STAGE, RESET SAVE(2번 클릭), QUIT / 확률 공지 |
| 소환 연출 | UI 숨김 → 최고 등급 색 빛기둥 + 충격파 + 제단 조명 → 둘레 폭발 → 최고 등급 몬스터 등장 |
| 소환 결과 | 등급색 테두리 카드 (등급, 속성 아이콘, 이름, Lv, NEW! / Lv.UP / GUARANTEED) |
| 편성 | 상단 3칸 스쿼드 슬롯 (키 1/2/3), 하단 보유 몬스터 카드 (클릭으로 넣기/빼기, 자동 저장) |
| 전투 HUD | 스테이지/웨이브/남은 적/보너스 젬, 지휘관 체력바, 스킬 카드 3장(아이콘·아군 체력·스킬·코스트), 세그먼트 코스트 게이지 |
| 월드 UI | 머리 위 체력바(아군 초록·적 빨강·지휘관 하늘색), 이름표, 데미지/회복 팝업, 스킬명, WAVE 배너 |
| 결과 | STAGE CLEAR! / STAGE FAILED, 보상 젬, 총 젬, 로비 복귀 |

## 7. 이펙트 (에셋 없이 코드 생성)
| 이펙트 | 구현 | 사용처 |
|---|---|---|
| 소환 빛기둥 | 실린더가 굵게→가늘고 길게 + 강한 포인트 라이트 + 상승 파티클 | 가챠, 아군/보스 등장, 승패 |
| 충격파 | 납작한 실린더가 반경까지 확장 + 바닥 파티클 | 범위 스킬, 스킬 시전 |
| 파티클 버스트 | **인스턴스드 스태틱 메시**로 작은 도형 N개를 속도·중력·회전 적분 | 피격, 폭발, 사망, 드롭 |
| 회복 / 버프 | 초록 구 상승 + 큐브 파티클 / 금색 원뿔 상승 | 힐 스킬·아이템 / 버프 |
| 머티리얼 플래시 | 동적 머티리얼 색을 흰색(피격)·초록(회복)·금색(버프)으로 순간 변경 + 몸 펄스 | 모든 유닛 |
| 떠오르는 텍스트 | 화면 공간 위젯 텍스트(한글) 팝 → 상승 → 페이드 | 데미지, 회복, 스킬명, 배너 |

## 8. 범위 제외
- 사운드 (과제 지침)
- 네트워크/멀티플레이, 실결제
