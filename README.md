# Summon Arena (서먼 아레나)

> 기말고사 과제: 게임 시스템 설계 (게플3A)
> Unreal Engine 5.8 · C++ · **기본 도형 + 템플릿 마네킹 + 한글 폰트(Pretendard, OFL)** · 가챠 소환 + 3D 아레나 웨이브 전투

블루 아카이브 / 승리의 여신: 니케처럼 **가챠로 몬스터를 소환**하고, 3마리를 편성해 **3D 아레나에서 웨이브 전투**를 하는 게임입니다.
플레이어는 "지휘관"을 직접 움직여 사격하고, 코스트를 모아 아군 몬스터의 **EX 스킬(1·2·3 키)** 을 발동합니다.

| 과제 요구사항 | 구현 |
|---|---|
| 플레이어 | 지휘관: WASD 이동, Space/좌클릭 자동 조준 사격, 1·2·3 EX 스킬, 아이템 획득 |
| 적 | 5종 + 마지막 웨이브 보스, 스테이지마다 수·레벨 증가 |
| 아이템 | 회복 / 코스트 +3 / 공격력 버프 / 보너스 젬 (적 처치 시 35% 드롭) |
| 전투 시스템 | 속성 상성, 방어·치명타 공식, 자동 AI(FSM), 근접/원거리, EX 스킬, 버프·디버프 |
| 가챠 | SSR 3% / SR 18.5% / R 78.5%, 10연 SR+ 보장, 50회 천장, 중복 = 레벨업 |
| UI | 로비, 소환 결과 카드, 편성, 전투 HUD, 결과 화면, 머리 위 체력바, 데미지 팝업 |
| 이펙트 | 소환 빛기둥, 충격파, 파티클 버스트, 회복/버프, 피격 머티리얼 플래시 (전부 코드 생성) |
| 사운드 | 과제 지침에 따라 제외 |
| 저장 | SaveGame: 젬, 보유 몬스터, 편성, 스테이지, 천장 스택 |
| 설계 | SOLID 원칙, 인터페이스 18개, 전략 패턴 + 리플렉션 레지스트리 |
| 테스트 | 자동화 테스트 20개 (가챠 확률·천장·10연 보장, 데미지 공식, 데이터 검증 등) |

## 문서
| 문서 | 내용 |
|---|---|
| [Docs/01_GameDesign.md](Docs/01_GameDesign.md) | 게임 기획서 (개요, 핵심 루프, 가챠·전투 밸런싱 테이블) |
| [Docs/02_Architecture_SOLID.md](Docs/02_Architecture_SOLID.md) | 시스템 아키텍처 및 SOLID 적용 명세서 (클래스 다이어그램) |
| [Docs/03_SourceGuide.md](Docs/03_SourceGuide.md) | 주요 소스 코드 설명서 |
| [Docs/04_Packaging_SizeOptimization.md](Docs/04_Packaging_SizeOptimization.md) | 패키징 / 500MB 용량 최적화 / 제출 절차 |
| [Docs/05_OralExam.md](Docs/05_OralExam.md) | 3분 발표 대본 + 예상 질문 20선 |

## 빠른 실행
1. `Unreal_mini_game.uproject` 우클릭 → **Generate Visual Studio project files**
2. `Unreal_mini_game.sln` → `Development Editor | Win64` 빌드
3. 에디터에서 **Play** → 로비 화면

## 제출
```
Tools\BuildAndPackage.bat
Tools\MakeSubmission.bat
```
→ `이름_기말_게임시스템설계_게플3A.zip` 생성 후 **새 폴더에 압축 해제 → 파일/용량/경로 검증 → 패키지 실행** 까지 자동 수행 (자세한 내용은 Docs/04).

## 폴더 구조
```
Unreal_mini_game.uproject        프로젝트 (모듈 Unreal_mini_game)
Config/                          엔진/게임/입력 설정 (패키징 용량 설정 포함)
Content/Data/*.json              게임 데이터 5종 + Strings.json(한글 문자열)
Content/Fonts/                   Pretendard 한글 폰트 (SIL OFL 1.1)
Content/(템플릿 폴더들)           UE 템플릿 기본 에셋 - 게임에서 사용 안 함, 쿡 제외
Source/Unreal_mini_game/
  SummonArena/                   ← 이 과제의 모든 코드 (152 파일, 약 1.1만 줄)
  Variant_*/, *.cpp              UE 3인칭 템플릿 기본 코드 (수정 없음)
Docs/                            제출 문서
Tools/                           패키징 / 제출 zip 생성·검증 스크립트
```
