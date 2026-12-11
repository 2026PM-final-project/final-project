# BOMBER / LAB — C++ Bomberman Final Project Demo

`final_project.pdf`의 기본 규칙 ①~⑳과 advanced 항목을 구현한 Windows 1인용 데모입니다. 추가점수 기능 중 2인용은 이번 요청으로 삭제했습니다. C++17, Win32, OpenGL의 2D 텍스처 매핑을 사용합니다. 타일·캐릭터·음악은 코드에서 생성하고, 아이템은 제공된 `item_icons` PNG를 실행 파일에 내장합니다. 인터넷, 별도 이미지 파일 배치나 게임 엔진 설치 없이 실행할 수 있습니다.

UI/UX 브랜치는 `final_project_modification/1122(4)`를 기준으로 초록 타일·입체 블록·파란 구형 캐릭터를 반영했습니다. 상단은 왼쪽 HIGH SCORE, 가운데 MY SCORE, 오른쪽 STAGE로 구성합니다. 모든 화면은 클래식 2D UI를 사용합니다. 자세한 대응표는 [1122(4) 반영 내역](docs/UIUX_1122.md)에 있습니다.

[17:29 commit 수정 메모](docs/CHANGES_1729.md): 1인 전용·방향키 이동·부서진 블록 칸의 화염을 반영했습니다. 현재 수정 소스는 이 저장소의 로컬 `main` 브랜치 `src/`에 있으며 Git 추적 대상입니다. 루트의 **`Run Demo.cmd`**로 실행합니다.

![실제 데모 화면](docs/demo.png)

## 1. 바로 실행

GitHub에는 소스·문서·빌드 설정을 올립니다. 처음 내려받았다면 아래 GCC 또는 Visual Studio/CMake 방법으로 먼저 빌드하세요. `build/`의 실행 파일과 `dist/`의 배포 ZIP은 로컬에서 생성합니다. 빌드할 게임 대상은 **`BombermanDemo`**, 규칙 테스트 대상은 `bomber_tests`입니다.

1. **`Run Demo.cmd`를 더블클릭**합니다. 현재 소스보다 새 실행 파일을 골라 실행하고, 없으면 GCC 또는 Visual Studio로 빌드합니다. 브랜치를 바꾼 뒤 예전 실행 파일을 여는 문제를 방지합니다.
2. 홈 화면은 타이틀 로고와 미리보기 맵을 보여줍니다. **Space 또는 1**로 1인 게임을 시작합니다. 이동은 **방향키만** 사용합니다. STAGE 준비 화면은 1.2초 뒤 진행되며 Space/Enter로 바로 시작할 수도 있습니다.
3. 채점 항목을 빠르게 확인하려면 **F3**으로 기능별 연습 장면에 들어갑니다. F3을 누를 때마다 다음 장면으로 바뀝니다.
4. **F1** 도움말, **F2** BFS 경로, **F4** 일반 캠페인으로 복귀입니다.

실행 환경은 Windows 10/11 x64와 데스크톱 OpenGL 1.1 이상입니다. 제공 실행 파일은 GCC 런타임을 정적으로 링크합니다. OpenGL·GDI·waveOut은 Windows의 시스템 기능을 사용합니다. 실행 파일 폴더에는 랭킹과 캡처를 저장할 쓰기 권한이 필요합니다.

### 직접 빌드 및 테스트

이 컴퓨터의 MSYS2 UCRT64 GCC로 빌드할 수 있습니다.

```powershell
git clone https://github.com/2026PM-final-project/final-project.git
cd final-project
.\build.ps1
.\build\BombermanDemo.exe
```

`build.ps1`은 테스트 실행 파일을 먼저 빌드·실행하고, 전부 통과해야 게임을 빌드합니다. **실행 중인 게임은 닫은 뒤 다시 빌드**해야 합니다. 테스트만 실행하려면 `./build.ps1 -TestOnly`입니다.

Visual Studio의 C++ 데스크톱 개발 도구가 설치된 다른 PC에서는 CMake를 사용할 수 있습니다. GCC 15.2.0과 Visual Studio 솔루션(v143)의 Debug·Release 빌드를 확인했습니다.

```powershell
cmake -S . -B build-vs -G "Visual Studio 17 2022" -A x64
cmake --build build-vs --config Release
ctest --test-dir build-vs -C Release --output-on-failure
.\build-vs\Release\BombermanDemo.exe
```

게임 코어와 규칙 테스트는 Windows API에 의존하지 않습니다. 다른 OS에서도 CMake로 `bomber_tests`를 빌드할 수 있지만, 그래픽 게임 창은 Windows용입니다.

## 2. 조작법

| 기능 | 키 |
|---|---|
| 상하좌우 이동 | 방향키 ↑ ↓ ← → |
| 폭탄 설치 | Space |
| 일반 → 관통 → 원격 폭탄 순환 | Q |
| 자신의 원격 폭탄 기폭 | E |

| 공통 키 | 기능 |
|---|---|
| Space / 1 | 홈에서 1인 게임 시작 |
| Space / Enter | STAGE 준비 화면 즉시 시작, 스테이지 완료 후 다음 단계 |
| Space | 게임오버·최종 승리 후 새 게임. 랭킹이 열려 있으면 먼저 Enter로 닫기 |
| H / F1 | 도움말. 게임 시간 정지 |
| R | 저장된 랭킹 열기. 게임 시간 정지 |
| Enter | 랭킹 화면에서 이전 화면으로 돌아가기 |
| N / M | 배경 음악·효과음 켜기 / 끄기 |
| P | 일시정지 / 재개 |
| F2 | 추격 적의 8칸 BFS 탐색 영역·거리 0~8·노란 최단 경로 |
| F3 | 6개 기능별 연습 장면 순환 |
| F4 | 처음부터 새 캠페인. 능력·목숨·점수 초기화 |
| F5 | 실제 화면을 실행 파일 옆 `capture.bmp`로 저장 |
| Esc | 도움말 닫기. 게임에서는 홈으로 이동. 랭킹은 Enter로 닫기 |
| Alt+F4 / 창 닫기 | 프로그램 종료 |

다른 창으로 포커스가 이동하면 입력을 비우고 진행 중인 게임을 일시정지합니다. 1인 전용이며 WASD와 2인용 시작·이동·폭탄 조작은 제거했습니다. 목숨은 3개로 시작합니다. 기존 연속 이동과 짧은 입력의 한 칸 이동은 유지합니다.

**설치 직후 겹쳐 있는 자신의 폭탄에서는 빠져나올 수 있지만, 한 번 완전히 벗어나면 해당 폭탄 칸으로 재진입할 수 없습니다.** 일반·관통·원격 폭탄 모두 적용하며, 폭발해 사라지면 다시 이동할 수 있습니다. 폭발 후 화염 피해는 그대로 적용합니다.

**일반 캠페인의 화력은 기본 1칸이며, Fire 아이템을 획득할 때마다 사거리가 1칸씩 증가합니다.** 예를 들어 두 개를 주우면 기본 1칸에서 3칸이 됩니다. 부서지는 벽 아래 아이템은 폭탄으로 벽을 파괴할 때 팝업으로 나타납니다. 노출시킨 연쇄폭발의 화염에는 살아남고, 그 화염이 꺼진 뒤 획득할 수 있습니다. 다른 폭발의 화염에는 파괴됩니다. 일부 F3 연습 장면은 연쇄·관통 시연을 위해 더 큰 화력을 미리 설정합니다.

게임에는 서로 다른 난수 시드로 만든 **15개 맵 레이아웃**이 있습니다. 새 캠페인은 시드로 맵 순서를 섞어 골라오며, 한 캠페인의 세 Stage는 서로 다른 레이아웃을 사용합니다. 내부 Hard block, Soft block, 출구, 숨은 아이템 좌표도 맵별로 달라집니다. 시작 구역과 Fire/Bomb/Speed 아이템 각 2개는 보장하고, 출구까지 걸어갈 수 있는 통로를 냅니다. 보장 배치 외 나머지 벽의 추가 아이템 출현 확률은 **11%**로, 기존 22%의 절반입니다. 종류 선택·출구의 아이템 제외·화염 보호·획득 조건은 유지합니다. 화면에 표시된 MAP 번호와 시드로 같은 레이아웃을 재현할 수 있습니다.

필드와 하단 획득 표시는 `item_icons`의 빨강 Fire·파랑 Bomb·초록 Speed 이미지를 사용합니다. 원본 색상과 투명도를 살려 방향광 음영·반사광·부드러운 그림자를 한 번 계산한 뒤 텍스처로 캐시합니다. **하단 숫자는 능력치가 아니라 해당 스테이지에서 획득한 아이템 개수**입니다. 아이템을 주울 때마다 1씩 증가하며, 다음 스테이지나 새 게임을 시작하면 모두 0으로 초기화됩니다. 화력은 1, 폭탄 용량은 1, 이동 속도는 3칸/초로 돌아갑니다. 누적 점수와 남은 목숨은 다음 스테이지에도 유지합니다.

## 3. 명세·채점 기준 구현표

원본 PDF의 **6~19쪽은 게임 규칙, 20쪽은 채점 기준**입니다. 출구는 원본 방식으로 **적 전멸 + 숨은 출구 노출 + 열린 출구 진입**을 모두 요구합니다. 일반 적은 명세의 대안 방식처럼 막히기 전까지 직진합니다. Fire 아이템은 획득할 때마다 화력을 1칸씩 올립니다.

아래 기호의 정확한 파일·줄 번호는 이 README의 **코드 영역 안내 / 함수 찾기**에 있습니다. `T01`은 `tests/test_game.cpp`의 01번 테스트입니다.

| PDF / 번호 | 요구사항 | 구현 | 검증 |
|---|---|---|---|
| p6 | 플레이어·적·단단한 벽·부서지는 벽·폭탄·화염·숨은 출구 | `Game::buildArena`, `Renderer::retroBoard` | T01, T53, 실제 화면 |
| p6 | 좌상단 시작, 목숨 0 패배, 적 전멸 후 출구 진입 승리 | `newGame`, `loseLife`, `resolveContacts` | T01, T30, T34~36, T42 |
| p7 / ① | 네 방향 등속 이동 | `moveActor`, `Player::speed` | T02 |
| p7 / ② | 벽·폭탄 통과 금지. 방금 설치한 자신의 폭탄에서 한 번 이탈 허용 | `passable`, `moveActor` | T03~06, T74~75, T81~82 |
| p8 / ③ | Space로 현재 칸에 폭탄 | `placeBomb`, `Application::input` | T05 |
| p8 / ④ | 동시 설치 기본 용량 1 | `Player::capacity`, `placeBomb` | T05, T07, T40 |
| p8 / ⑤ | 설치 직후 이탈 허용, 완전히 벗어나면 해당 폭탄에 재진입 금지 | `passable`, `moveActor` | T06, T74~76, T81~82, C09 |
| p9 / ⑥ | 일정 시간 뒤 폭발 | `FuseTime=2.5`, `update` | T08 |
| p9~10 / ⑦ | 기본 화력 1, 십자 전파, 단단한 벽 차단, 연성 벽 파괴 및 사거리 내 계속 전파, 화염 소멸 | `explodeBombs`, `FlameTime=.5` | T09~12, T15 |
| p11~12 / ⑧ | 화염에 닿은 다른 폭탄 즉시 연쇄폭발. BFS 큐 | `explodeBombs` | T13~16, F3 장면 1 |
| p13 / ⑨ | 적도 네 방향 등속 이동 | `Enemy::speed`, `moveActor` | T18, T50 |
| p13 / ⑩ | 적도 벽·폭탄 통과 금지 | `passable` | T19, T57~58 |
| p13 / ⑪ | 칸 중심에서 다음 방향 결정 | `chooseEnemyDirection`, `moveActor` | T20~21 |
| p14 / ⑫ advanced | 8칸 이하에서 BFS 최단 경로 추격, 그 밖에서는 일반 이동 | `shortestPath`, `chooseEnemyDirection` | T22~26, T48, F2, F3 장면 2 |
| p15 / ⑬ | 여러 목숨 | `lives=3` | T01, T30 |
| p15 / ⑭ | 적 또는 자신의 화염 포함 모든 화염과 접촉하면 목숨 감소 | `resolveContacts` | T27~30, T47 |
| p15 / ⑮ | 피격 시 플레이어와 적이 최초 위치로 복귀 | `loseLife`, `resetPositions` | T28~29, T32 |
| p16 / ⑯ | 적이 화염과 접촉하면 사망 | `resolveContacts` | T31, T49 |
| p17 / ⑰ | 부서지는 벽 아래 숨은 출구 | `buildArena`, `reveal` | T01, T33 |
| p17 / ⑱ | 전멸 전에는 잠김, 전멸 후 열림, 진입 시 클리어 | `exitOpen`, `resolveContacts` | T34~36, T42, F3 장면 4 |
| p18 / ⑲ advanced | 일부 벽 아래 Fire·Bomb·Speed, 벽 파괴 후 노출 | `hidden`, `reveal`, `buildArena` | T37~38, T53, F3 장면 3 |
| p18 / ⑳ advanced | 접촉 시 능력 증가, 화염에 아이템 파괴 | `resolveContacts`, `addFlame` | T38~40, T56 |
| p19 | 위 충돌 처리의 통합 | `passable`, `touches`, `resolveContacts` | T03~06, T19, T27~40, T57~58 |
| p20 | texturing | 바닥·블록·캐릭터·폭탄의 64×64 RGBA 텍스처를 2D 사각형에 매핑 | `Renderer::initRetro`, `retroBoard`, 실제 창 확인 |

### 추가점수 구현 현황

| PDF p20 항목 | 구현과 확인 방법 |
|---|---|
| Advanced: Chaser | 보라색 적. BFS 최단 거리 ≤8일 때 추격. F2로 실제 경로 확인 |
| Advanced: Items | Fire=획득할 때마다 범위 +1, Bomb=용량 +1, Speed=레벨 +1·이동속도 +0.45칸/초. 기본 속도 3칸/초 |
| Sound | 합성 배경 음악, 설치·폭발·획득·피격·적 사망·클리어 효과음. M으로 켜기/끄기 |
| Stages / level | 3개 스테이지. 지형 색상·벽 배치·적 구성 변화. 다음 스테이지에 점수·남은 목숨 유지, 아이템 효과·획득 횟수 초기화 |
| Score board / ranking | 일반 캠페인의 STAGE 3 최종 클리어만 1회 기록. 점수 내림차순 상위 10개와 완료 날짜·시각(24시간제, 초 단위) 표시. 재실행 후 유지 |
| Special bombs | 관통 폭탄: 부서지는 벽 관통, 단단한 벽은 차단. 원격 폭탄: 자동 타이머 없이 수동 기폭, 화염에는 즉시 연쇄폭발 |
| Multiple players | 이번 요청에 따라 삭제. 1인 전용 |
| Completeness / presentation | 제목·도움말·상태 HUD·정지·패배·스테이지 완료·최종 승리·랭킹·6개 시연 장면·스크린샷 저장 |

원문 p20의 괄호에는 **보너스 최대 3점**이 표시돼 있습니다. 추가 기능 수만큼 가산점이 무제한 합산된다는 뜻은 아닙니다. 완성도 및 발표 품질 점수는 실제 평가에 달려 있습니다.

## 4. 스테이지와 점수

| 스테이지 | 이름 | 적 |
|---|---|---|
| 1 | Foundry | 일반 2 + 추격 1 |
| 2 | Dune Works | 일반 3 + 추격 1 |
| 3 | Night Circuit | 일반 2 + 추격 2 |

지형은 15×13입니다. 가장자리와 내부 짝수 좌표 교차점에 단단한 벽이 놓입니다. 부서지는 벽 배치는 스테이지별 고정 시드이므로 재시작 시 재현 가능합니다. 출발점과 인접 탈출 칸은 비워 두고, 각 스테이지에는 세 종류의 강화가 반드시 들어 있습니다. 출구는 `(13,9)`의 부서지는 벽 아래에 있습니다. 좌표는 좌상단부터 0 기준입니다.

점수는 벽 파괴 +10, 아이템 +50, 일반·추격 적 +200입니다. 모든 적은 화염에 한 번 닿으면 쓰러집니다. 클리어 보너스는 `1000 + max(0, 600 - floor(스테이지 경과 초) × 2)`입니다. 1인 일반 캠페인의 STAGE 3을 모두 클리어했을 때만 최종 점수와 완료 시각(`YYYY-MM-DD HH:mm:ss`)을 기록합니다. 게임오버와 날짜만 있는 기존 기록은 랭킹에서 제외합니다.

실행 파일 옆 `scores.tsv`에 저장합니다(예: `build/scores.tsv`). 형식이 잘못된 줄은 무시하고, 임시 파일에 기록을 완료한 뒤 기존 파일을 교체합니다. F3으로 여는 기능별 연습 장면은 랭킹에 기록하지 않습니다.

최종 클리어 직후에는 STAGE 3과 최종 점수를 유지한 채 `HIGH SCORES`를 바로 엽니다. 이번 클리어 기록 하나만 옅은 주황색으로 깜빡이며, 동점인 이전 기록은 강조하지 않습니다. 10위 밖이면 이번 점수를 목록 아래에 별도로 표시합니다. Enter로 랭킹을 닫아도 STAGE 3 결과가 유지되며 Space로 새 게임을 시작할 수 있습니다.

점수 계산 예시, 시간 보너스, 동점 처리와 저장 형식은 [랭킹 기능 및 점수 계산 방식](docs/RANKING_AND_SCORING.md)에 정리했습니다.

## 5. 알고리즘·자료구조 설명

### 전체 구조

```mermaid
flowchart LR
    W[Win32 키·창 메시지] --> A[Application: 입력·화면 전환]
    A --> G[Game: 120Hz 고정 시간 시뮬레이션]
    G --> R[Renderer: 클래식 2D 및 HUD]
    G --> E[이벤트 목록]
    E --> S[Audio: 별도 PCM 출력 스레드]
    G --> K[종료 결과: 로컬 랭킹]
    K --> R
```

`Game`은 입력과 시간 간격을 받아 상태만 갱신합니다. 화면·소리·파일과 분리되어 있어 GUI 없이도 규칙 테스트를 실행할 수 있습니다. `std::array`는 크기가 고정된 맵·BFS 방문 배열에, `std::vector`는 폭탄·화염·아이템·캐릭터에, `std::queue`는 두 BFS 알고리즘에, `std::set`은 연쇄폭발 중복 기폭 방지에 사용합니다.

### A. 이동과 충돌

- 논리 맵은 정수 격자이고, 캐릭터 위치는 실수입니다. `(x+.5, y+.5)`가 칸 중심입니다.
- `travel`과 `target`으로 한 칸의 이동 구간을 표현합니다. 매 틱 `speed × dt`만큼 이동하며 목표점까지의 남은 거리를 넘지 않습니다. 남는 거리는 다음 구간에서 처리합니다.
- 방향 전환은 칸 중심에서 합니다. 플레이어의 다음 방향키 입력은 `buffered`에 보관해 중심에 도착했을 때 적용합니다. 대각선 이동과 벽 모서리 관통을 방지합니다.
- 새 키 입력은 렌더 프레임의 **첫 물리 틱에서만** 버퍼에 저장합니다. 한 프레임에 2·4·8개의 물리 틱이 실행돼도 같은 입력을 다시 저장하지 않습니다. 짧게 한 번 누르면 한 칸 이동하고, 계속 누르면 등속으로 연속 이동합니다. 키를 놓으면 진행 중인 칸의 중심까지 이동한 뒤 멈춥니다. 입력 회귀 테스트 T59~62로 짧은 입력·연속 이동·방향 전환을 확인합니다.
- 다음 칸이 벽이면 구간을 시작하지 않습니다. 적은 폭탄도 장애물로 취급하며, 이미 이동 중인 목표 칸에 새 폭탄이 생기면 직전 중심 방향으로 되돌립니다.
- 일반·관통·원격 폭탄은 설치한 플레이어가 처음 겹쳐 있는 동안만 빠져나오도록 허용합니다. 완전히 벗어나면 폭탄별 `ownerCanExit`를 해제하여 재진입을 차단합니다. 이동 중 설치도 정상적으로 빠져나오며 적·BFS는 항상 폭탄을 피합니다. T06·T74~76·T81~82와 실제 입력 테스트 C09로 검증합니다.
- 캐릭터와 화염/아이템 접촉은 원과 칸 AABB의 최근접점 거리로 판단합니다. 적과 플레이어는 두 중심 간 거리로 판단합니다. 몸의 반경까지 고려하므로 단순히 같은 칸인지 비교하는 것보다 자연스럽습니다.

일반 적은 현재 방향으로 갈 수 있으면 교차로에서도 계속 직진합니다. 막혔을 때만 통과 가능한 방향 중 하나를 선택하고, 다른 선택지가 있으면 즉시 U턴을 피합니다. chaser는 먼저 8칸 이하의 BFS 경로를 시도하고, 범위 밖이거나 도달할 수 없으면 일반 적과 같은 방식으로 이동합니다. 방향 결정은 칸 중심에서 하며, 두 종류 모두 기존 실수 좌표 등속 이동을 그대로 사용합니다.

### B. 폭발의 네 방향 전파

`explodeBombs`에서 폭탄 중심에 화염을 만든 다음 각 방향으로 최대 `range`칸 진행합니다.

```text
중심에 화염
각 방향에 대해:
    다음 칸 = 현재 칸 + 방향
    단단한 벽이면 종료
    부서지는 벽이면 해당 칸에 화염 생성, 벽 파괴·출구/아이템 노출
        일반/원격 폭탄이면 그 방향 종료
        관통 폭탄이면 그 다음 칸으로 계속
    빈 칸이면 화염 생성, 기존 노출 아이템 제거
    다른 폭탄이면 큐에 넣고 그 방향 종료
```

**부서진 블록 칸에도 화염을 생성합니다.** 일반·원격 폭탄은 사거리 안의 연성 벽을 모두 부수며 그 뒤까지 계속 진행합니다. 단단한 벽은 광선을 막고 해당 칸에는 화염이 생기지 않습니다.

한 번의 연쇄폭발에 `waveId`를 부여하고, 방금 노출된 아이템에 `protectedWave`를 저장합니다. 같은 연쇄폭발이 그 칸을 여러 번 지나도 아이템은 살아남습니다. 해당 화염이 남아 있는 동안은 획득과 팝업 시간 진행을 보류하고, 화염이 사라지면 획득할 수 있습니다. 다른 `waveId`의 후속 폭발은 아이템을 파괴합니다.

동일한 순간의 연쇄폭발은 전파 시작 시의 벽 배열을 복사해서 판단합니다. 사거리 안의 연성 벽은 일반 폭탄도 파괴하며 통과하고, 단단한 벽에서만 광선이 멈춥니다.

네 방향 광선 자체는 폭탄당 **O(R)**입니다. 현재 소규모 맵에서는 폭탄 검색에 벡터 선형 탐색 O(B), 중복 제거에 집합 O(log B), 노출 아이템 제거에 O(I)를 사용하므로, 모든 폭탄의 연쇄폭발 상한은 대략 **O(B × R × (B + I + log B) + W×H)**입니다. B는 활성 폭탄 수, R은 화력, I는 노출 아이템 수입니다. W×H 항은 벽 스냅샷 비용입니다. 타일별 폭탄·아이템 인덱스를 두면 검색 비용을 줄일 수 있지만 이 데모 규모에서는 단순한 자료구조가 충분합니다.

### C. 연쇄반응 BFS

처음에는 도화선이 끝난 폭탄 ID들을 큐에 넣습니다. 큐에서 하나씩 꺼내 폭발시키고, 그 화염이 다른 폭탄에 닿으면 해당 ID를 큐 뒤에 넣습니다. 큐가 빌 때까지 **같은 update 안에서** 반복하므로 B·C·D의 남은 도화선과 관계없이 즉시 터집니다.

```text
초기: [A]
A 처리 → B 발견: [B]
B 처리 → C 발견: [C]
C 처리 → D 발견: [D]
D 처리: []
```

`queued` 집합은 여러 화염이 같은 폭탄을 중복으로 넣는 것을 막습니다. 각 폭탄은 안정적인 고유 ID로 검색하며, 벡터에서 제거한 객체의 참조를 이후에 재사용하지 않습니다. 재귀 호출이 없어 긴 연쇄반응에서도 재귀 스택이 늘지 않습니다.

### D. 추격 BFS

`shortestPath(from,to,8)`은 큐, 거리 배열 `dist`, 선행 칸 배열 `previous`를 사용합니다. 간선 비용이 모두 1인 네 방향 맵이므로 BFS의 최초 도달 경로가 최단 경로입니다. 벽과 폭탄 칸은 큐에 넣지 않습니다.

거리 8인 칸까지 탐색하므로 **정확히 8칸은 추격**, 9칸 이상 또는 도달 불가능이면 일반 이동입니다. 목표에 도달하면 `previous`를 거슬러 경로를 복원하고, 처음 두 칸으로 다음 이동 방향을 정합니다. 탐색은 칸 중심에 도착할 때 다시 수행합니다. F2는 동일한 점유 규칙의 전체 BFS 거리 지도로 탐색 영역 0~8을 표시하고, 최단 경로도 함께 그립니다. 여러 추격 적이 있으면 각 탐색 영역을 합쳐 표시합니다.

BFS 자체의 방문 노드·간선 수와 공간 복잡도는 **O(W×H)**입니다. 현재 `passable`이 폭탄 벡터를 선형 검색하므로 실제 최악 시간 상한은 **O(W×H×(1+B))**입니다. B는 설치된 폭탄 수입니다. 이 맵은 195칸이고, 추격 탐색은 깊이 8로 제한됩니다.

### E. 충돌 처리와 목숨, 아이템

틱의 처리 순서는 `화염 수명 감소 → 플레이어 입력/이동 → 적 이동 → 도화선·연쇄폭발 → 접촉 판정`입니다. 접촉은 `적의 화염 피해 → 플레이어의 위험 접촉 → 아이템 획득 → 열린 출구` 순서입니다. 위험 접촉으로 리셋되면 그 틱의 남은 처리는 종료합니다.

피격 시 팀 목숨을 정확히 한 번 줄이고, 설치 폭탄과 화염을 지우며 생존한 캐릭터들을 초기 위치로 돌립니다. 같은 틱에 두 플레이어가 맞아도 목숨은 하나만 줄어듭니다. 재시작 직후 1.6초 무적은 즉시 재피격을 방지합니다. 이미 죽은 적은 되살아나지 않습니다. 파괴한 벽, 획득한 능력, 점수는 유지합니다.

일반 적과 추격 적은 화염에 한 번 닿으면 즉시 쓰러집니다. 이미 쓰러진 적은 접촉 검사에서 제외하므로 여러 화염 칸과 겹치거나 다음 틱에도 화염이 남아 있어도 처치 점수는 한 번만 지급합니다.

### F. 렌더링, 시간 처리와 소리

- 2D 화면: 1280×900 기준 직교 좌표계에 바닥·블록·캐릭터·HUD를 그립니다. 창 크기가 바뀌어도 이 비율을 유지하며 남는 공간은 검은 여백으로 채웁니다. 글꼴 크기와 가운데 정렬도 게임 화면 영역에 맞춰 조정합니다. 홈, STAGE 준비, 도움말, 랭킹, 게임 화면이 같은 2D 렌더러를 사용합니다.
- 텍스처: 64×64 RGBA 바닥·돌·나무·캐릭터 이미지는 코드에서 생성합니다. 아이템은 제공된 PNG를 Windows 리소스로 내장하고 WIC로 RGBA 디코딩한 뒤 음영·반사광·그림자를 적용합니다. `glTexImage2D`로 업로드하고 UV 좌표로 2D 사각형에 매핑합니다. 별도 다운로드가 필요하지 않습니다.
- 효과: 텍스처에 그린 블록 면과 캐릭터 명암, 아이템 팝업, 반투명 화염, 출구 상태 표시를 사용합니다.
- 시간: `steady_clock`으로 실시간을 읽고 accumulator에 모읍니다. 게임은 1/120초 고정 틱, 렌더링은 약 60FPS로 분리합니다. 긴 정지 후 과도한 따라잡기를 막기 위해 프레임 delta는 최대 0.1초입니다. 도움말·메뉴·랭킹·일시정지 중에는 게임 시계를 멈춥니다.
- 소리: 별도 스레드에서 mono 22,050Hz 16bit PCM을 합성합니다. 3개 waveOut 버퍼를 돌리며 배경 선율과 이벤트별 주파수 변화·노이즈·감쇠 포락선을 믹싱합니다. 게임 스레드는 mutex로 보호된 이벤트 큐만 전달하므로 소리가 이동을 막지 않습니다.

## 6. 코드 영역 안내

소스의 `// [01]`, `// [02]` 주석과 아래 줄 범위가 대응합니다. include·선언부터 마지막 영역까지 모두 표에 포함했습니다. **줄 번호는 현재 제공 소스 기준**이며, 코드를 변경한 뒤 `python scripts/update_code_map.py`로 다시 맞출 수 있습니다. `L10~20`은 해당 파일의 10~20행입니다.

<!-- CODE_MAP_START -->

| 파일 / 주석 | 현재 줄 범위 | 해당 코드의 역할 |
|---|---|---|
| [src/game.hpp](src/game.hpp) / 공통 선언 | L1~10 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/game.hpp](src/game.hpp#L11) / [01] | L11~74 | 상수·열거형·좌표·플레이어·적·폭탄·화염·입력 데이터 선언 |
| [src/game.hpp](src/game.hpp#L75) / [02] | L75~140 | 게임 상태와 공개 API, 내부 시드·이동·파괴 함수 선언 |
| [src/game.cpp](src/game.cpp) / 공통 선언 | L1~10 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/game.cpp](src/game.cpp#L11) / [01] | L11~79 | 격자 방향 연산, 칸 중심·속도, 문자열·좌표 접근 |
| [src/game.cpp](src/game.cpp#L80) / [02] | L80~225 | 고정 시드 맵 생성, 시작 안전구역, 숨은 아이템·출구, 단계 전환 |
| [src/game.cpp](src/game.cpp#L226) / [03] | L226~279 | 6개 연습 장면의 명시적인 초기 배치와 능력 설정 |
| [src/game.cpp](src/game.cpp#L280) / [04] | L280~334 | 설치 폭탄 이탈·재진입 차단·적 장애물 판정, BFS 거리·경로 복원, 적의 방향 선택 |
| [src/game.cpp](src/game.cpp#L335) / [05] | L335~364 | 목표 중심까지 등속 이동, 벽 충돌·이탈 허용 해제·새 폭탄 회피 |
| [src/game.cpp](src/game.cpp#L365) / [06] | L365~404 | 소유자별 폭탄 용량·중복 설치 제한·최초 이탈 허용, 원격 기폭·종류 순환, 블록 파괴·아이템 노출 |
| [src/game.cpp](src/game.cpp#L405) / [07] | L405~442 | 폭발 큐·중복 제거·벽 스냅샷·블록 칸 화염·폭발 waveId·즉시 연쇄반응 |
| [src/game.cpp](src/game.cpp#L443) / [08] | L443~509 | 접촉 기하, 적 피해, 목숨·리스폰, 아이템 효과, 열린 출구 판정 |
| [src/game.cpp](src/game.cpp#L510) / [09] | L510~544 | 고정 틱 갱신 순서, 아이템 등장 애니메이션·타이머·도화선·정지, 이벤트 수거 |
| [src/game.cpp](src/game.cpp#L545) / [10] | L545~564 | F2 표시용 전체 8칸 BFS 거리 지도 |
| [src/main.cpp](src/main.cpp) / 공통 선언 | L1~15 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/main.cpp](src/main.cpp#L16) / [01] | L16~79 | 앱 소유권, 홈·단계 진행·새 게임, 도움말·R/Enter 랭킹·N/M 사운드·시연·캡처 명령 |
| [src/main.cpp](src/main.cpp#L80) / [02] | L80~113 | 방향키 전용 1인 입력, 방향 버퍼, 최종 클리어 저장·자동 랭킹·이번 기록 선택 |
| [src/main.cpp](src/main.cpp#L114) / [03] | L114~153 | Win32 창 메시지, 키 반복 입력 방지, 포커스 상실 처리 |
| [src/main.cpp](src/main.cpp#L154) / [04] | L154~250 | 창 생성·OpenGL/오디오 초기화, 검증용 캡처, 120Hz accumulator, 60FPS 제한, 자원 해제 |
| [src/movement.hpp](src/movement.hpp) / 공통 선언 | L1~4 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/movement.hpp](src/movement.hpp#L5) / [01] | L5~17 | 렌더 프레임의 새 키 입력을 첫 물리 틱에서만 소비, 유지 입력·칸 중심 방향 버퍼 처리 |
| [src/renderer.hpp](src/renderer.hpp) | L1~56 | 렌더러 API, 화면 상태·핸들·텍스처·폰트 선언 |
| [src/viewport.hpp](src/viewport.hpp) / 공통 선언 | L1~6 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/viewport.hpp](src/viewport.hpp#L7) / [01] | L7~25 | 1280×900 가상 캔버스 비율을 유지하는 중앙 뷰포트와 여백 계산 |
| [src/renderer.cpp](src/renderer.cpp) / 공통 선언 | L1~6 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/renderer.cpp](src/renderer.cpp#L7) / [01] | L7~64 | 2D WGL 자원·폰트·텍스처 생성, 비율을 유지하는 리사이즈·자원 해제 |
| [src/renderer.cpp](src/renderer.cpp#L65) / [02] | L65~75 | 2D 직교 좌표와 글꼴 출력 |
| [src/renderer.cpp](src/renderer.cpp#L76) / [03] | L76~85 | 2D 홈·보드·HUD·오버레이 합성 |
| [src/renderer.cpp](src/renderer.cpp#L86) / [04] | L86~104 | OpenGL front buffer 읽기와 BMP 파일 저장 |
| [src/retro.cpp](src/retro.cpp) / 공통 선언 | L1~41 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/retro.cpp](src/retro.cpp#L42) / [01] | L42~110 | 1122(4) 색상·입체 면·방향광·반사광, 내장 PNG 아이템 조명을 64x64 RGBA 텍스처로 캐시 |
| [src/retro.cpp](src/retro.cpp#L111) / [02] | L111~181 | 연속 실수 좌표의 일반·추격 적과 플레이어, PNG 아이템 팝업, 화염, 출구, F2 탐색 영역·최단 경로 |
| [src/retro.cpp](src/retro.cpp#L182) / [03] | L182~214 | 왼쪽 HIGH SCORE·가운데 MY SCORE·오른쪽 STAGE 헤더, 중앙 게임판, 목숨·아이템 아이콘·획득 횟수 |
| [src/retro.cpp](src/retro.cpp#L215) / [04] | L215~264 | 타이틀 로고·미리보기 맵·시작 안내의 홈 화면 |
| [src/retro.cpp](src/retro.cpp#L265) / [05] | L265~324 | 중앙 STAGE # 준비 화면, 도움말·랭킹·클리어·재시작 오버레이 |
| [src/item_icons.hpp](src/item_icons.hpp) / 공통 선언 | L1~5 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/item_icons.hpp](src/item_icons.hpp#L6) / [01] | L6~14 | 실행 파일 내장 PNG 아이콘의 RGBA 데이터·디코딩·조명 처리 API |
| [src/item_icons.cpp](src/item_icons.cpp) / 공통 선언 | L1~47 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/item_icons.cpp](src/item_icons.cpp#L48) / [01] | L48~61 | Windows 리소스에 내장한 제공 PNG를 WIC로 RGBA 디코딩 |
| [src/item_icons.cpp](src/item_icons.cpp#L62) / [02] | L62~94 | 둥근 카드 법선·좌측 상단 방향광·반사광·부드러운 그림자와 투명도 합성 |
| [src/audio.hpp](src/audio.hpp) / 공통 선언 | L1~7 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/audio.hpp](src/audio.hpp#L8) / [01] | L8~23 | 별도 스레드·원자 플래그·mutex 이벤트 큐를 가진 오디오 인터페이스 |
| [src/audio.cpp](src/audio.cpp) / 공통 선언 | L1~15 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/audio.cpp](src/audio.cpp#L16) / [01] | L16~26 | 스레드 시작·종료, 음소거, 게임 이벤트를 사운드 큐로 전달 |
| [src/audio.cpp](src/audio.cpp#L27) / [02] | L27~82 | waveOut 3중 버퍼, 배경 선율, 이벤트별 주파수·노이즈·감쇠 포락선 믹싱 |
| [src/scores.hpp](src/scores.hpp) / 공통 선언 | L1~5 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/scores.hpp](src/scores.hpp#L6) / [01] | L6~12 | 최종 클리어 기록 데이터와 읽기·저장·완료 시각 함수 선언 |
| [src/scores.cpp](src/scores.cpp) / 공통 선언 | L1~17 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [src/scores.cpp](src/scores.cpp#L18) / [01] | L18~52 | STAGE 3 완료·24시간제 시각 검증, 구형 기록 제외, 상위 10개 정렬·읽기 |
| [src/scores.cpp](src/scores.cpp#L53) / [02] | L53~86 | 임시 파일 완성 후 교체, 기존 파일 보존, 동점·10위 경계를 반영한 신규 기록 위치 반환, 로컬 완료 시각 생성 |
| [tests/test_game.cpp](tests/test_game.cpp) / 공통 선언 | L1~13 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [tests/test_game.cpp](tests/test_game.cpp#L14) / [01] | L14~49 | 테스트 하네스·실패 집계·독립 빈 맵·시간 진행 도우미 |
| [tests/test_game.cpp](tests/test_game.cpp#L50) / [02] | L50~140 | T01~17: 시작·이동·설치·최초 이탈·재진입 금지·폭발·연쇄반응 |
| [tests/test_game.cpp](tests/test_game.cpp#L141) / [03] | L141~223 | T18~36: 적 이동·8칸 BFS 경계·피격·목숨·숨은 출구·승리 |
| [tests/test_game.cpp](tests/test_game.cpp#L224) / [04] | L224~407 | T37~58: 아이템·단계별 초기화·특수 폭탄·1인 고정·캠페인/연습 적 구성·한 번 피격·중복 점수 방지·속도 유지·정지·랭킹·장시간 검증 |
| [tests/test_game.cpp](tests/test_game.cpp#L408) / [05] | L408~465 | T59~62: 여러 물리 틱의 짧은 입력 중복 방지, 연속 이동·방향 전환·연속 탭 입력 회귀 |
| [tests/test_game.cpp](tests/test_game.cpp#L466) / [06] | L466~541 | T63~73: 직진 적·BFS, Fire 획득별 범위 증가, 탐색 영역·팝업 시간, 부서진 칸 화염·연쇄폭발 아이템 보호·화염 접촉 |
| [tests/test_game.cpp](tests/test_game.cpp#L542) / [07] | L542~565 | T74~76: 폭탄별 이탈 허용 해제·이동 중 나타난 폭탄 회피·인접 폭발 피해 |
| [tests/test_game.cpp](tests/test_game.cpp#L566) / [08] | L566~618 | T77~80: 구형·미완료 기록 제외, 24시간제 시각, 동점 순서, 동일 기록·10위 경계의 신규 기록 위치 |
| [tests/test_game.cpp](tests/test_game.cpp#L619) / [09] | L619~641 | T81~82: 칸 경계 전후 설치·부드러운 이탈·재진입 차단·폭발 후 충돌 제거 |
| [tests/test_controls.cpp](tests/test_controls.cpp) / 공통 선언 | L1~9 | 헤더 포함, 컴파일 옵션 매크로, namespace 및 공통 선언 |
| [tests/test_controls.cpp](tests/test_controls.cpp#L10) / [01] | L10~39 | 실제 main.cpp 키 메시지 핸들러를 데스크톱 입력 주입 없이 호출하는 테스트 하네스 |
| [tests/test_controls.cpp](tests/test_controls.cpp#L40) / [02] | L40~330 | C01~C20: 입력·단계·폭탄 이탈 후 재진입 금지·랭킹·창 비율·복귀 입력, 내장 PNG 색상·투명도·음영·반사광·그림자 |
| [CMakeLists.txt](CMakeLists.txt) | L1~39 | 코어·게임·테스트 빌드 대상, 시스템 라이브러리, CTest 등록 |
| [src/item_icon_resources.h](src/item_icon_resources.h) | L1~4 | 내장 아이템 PNG의 리소스 ID |
| [src/item_icons.rc](src/item_icons.rc) | L1~4 | 제공된 Fire/Bomb/Speed 64px PNG 리소스 목록 |
| [build.ps1](build.ps1) | L1~24 | GCC 탐색 → 규칙 테스트 빌드·실행 → GUI 정적 링크 |
| [Run Demo.cmd](Run Demo.cmd) | L1~4 | 소스에 맞는 실행 파일을 찾는 run.ps1 호출 |
| [run.ps1](run.ps1) | L1~27 | 소스보다 새 실행 파일 선택, 필요 시 GCC/MSBuild 빌드 후 실행 |
| [scripts/package.py](scripts/package.py) | L1~35 | 검증된 소스·문서·실행 파일 묶기, ZIP 무결성 검사·SHA256 |
| [scripts/update_code_map.py](scripts/update_code_map.py) | L1~77 | README 영역·함수 줄 번호 자동 갱신 |

### 함수 찾기

알고리즘·요구사항 표에서 사용한 주요 함수의 실제 시작 행입니다.

| 함수 | 위치 |
|---|---|
| `Actor::cell` | [src/game.cpp:L32](src/game.cpp#L32) |
| `Actor::centered` | [src/game.cpp:L33](src/game.cpp#L33) |
| `Enemy::speed` | [src/game.cpp:L37](src/game.cpp#L37) |
| `Game::inside` | [src/game.cpp:L57](src/game.cpp#L57) |
| `Game::index` | [src/game.cpp:L58](src/game.cpp#L58) |
| `Game::tile` | [src/game.cpp:L59](src/game.cpp#L59) |
| `Game::setTile` | [src/game.cpp:L60](src/game.cpp#L60) |
| `Game::Game` | [src/game.cpp:L68](src/game.cpp#L68) |
| `Game::Game` | [src/game.cpp:L69](src/game.cpp#L69) |
| `Game::Game` | [src/game.cpp:L70](src/game.cpp#L70) |
| `Game::buildArena` | [src/game.cpp:L81](src/game.cpp#L81) |
| `Game::newGame` | [src/game.cpp:L176](src/game.cpp#L176) |
| `Game::loadStage` | [src/game.cpp:L195](src/game.cpp#L195) |
| `Game::nextStage` | [src/game.cpp:L221](src/game.cpp#L221) |
| `Game::loadScene` | [src/game.cpp:L227](src/game.cpp#L227) |
| `Game::passable` | [src/game.cpp:L281](src/game.cpp#L281) |
| `Game::shortestPath` | [src/game.cpp:L290](src/game.cpp#L290) |
| `Game::chooseEnemyDirection` | [src/game.cpp:L315](src/game.cpp#L315) |
| `Game::moveActor` | [src/game.cpp:L336](src/game.cpp#L336) |
| `Game::placeBomb` | [src/game.cpp:L366](src/game.cpp#L366) |
| `Game::detonateRemote` | [src/game.cpp:L382](src/game.cpp#L382) |
| `Game::cycleBomb` | [src/game.cpp:L388](src/game.cpp#L388) |
| `Game::reveal` | [src/game.cpp:L392](src/game.cpp#L392) |
| `Game::addFlame` | [src/game.cpp:L398](src/game.cpp#L398) |
| `Game::explodeBombs` | [src/game.cpp:L406](src/game.cpp#L406) |
| `Game::touches` | [src/game.cpp:L444](src/game.cpp#L444) |
| `Game::aliveEnemies` | [src/game.cpp:L449](src/game.cpp#L449) |
| `Game::exitOpen` | [src/game.cpp:L452](src/game.cpp#L452) |
| `Game::resetPositions` | [src/game.cpp:L453](src/game.cpp#L453) |
| `Game::loseLife` | [src/game.cpp:L461](src/game.cpp#L461) |
| `Game::resolveContacts` | [src/game.cpp:L468](src/game.cpp#L468) |
| `Game::togglePause` | [src/game.cpp:L511](src/game.cpp#L511) |
| `Game::update` | [src/game.cpp:L515](src/game.cpp#L515) |
| `Game::takeEvents` | [src/game.cpp:L541](src/game.cpp#L541) |
| `Game::distanceMap` | [src/game.cpp:L546](src/game.cpp#L546) |
| `Renderer::initialize` | [src/renderer.cpp:L8](src/renderer.cpp#L8) |
| `Renderer::createFonts` | [src/renderer.cpp:L22](src/renderer.cpp#L22) |
| `Renderer::resize` | [src/renderer.cpp:L50](src/renderer.cpp#L50) |
| `Renderer::shutdown` | [src/renderer.cpp:L56](src/renderer.cpp#L56) |
| `Renderer::ui` | [src/renderer.cpp:L66](src/renderer.cpp#L66) |
| `Renderer::text` | [src/renderer.cpp:L72](src/renderer.cpp#L72) |
| `Renderer::draw` | [src/renderer.cpp:L77](src/renderer.cpp#L77) |
| `Renderer::screenshot` | [src/renderer.cpp:L87](src/renderer.cpp#L87) |
| `Renderer::initRetro` | [src/retro.cpp:L43](src/retro.cpp#L43) |
| `Renderer::centered` | [src/retro.cpp:L105](src/retro.cpp#L105) |
| `Renderer::retroBoard` | [src/retro.cpp:L112](src/retro.cpp#L112) |
| `Renderer::retroHud` | [src/retro.cpp:L183](src/retro.cpp#L183) |
| `Renderer::retroTitleScreen` | [src/retro.cpp:L216](src/retro.cpp#L216) |
| `Renderer::retroOverlay` | [src/retro.cpp:L266](src/retro.cpp#L266) |
| `Audio::start` | [src/audio.cpp:L17](src/audio.cpp#L17) |
| `Audio::play` | [src/audio.cpp:L23](src/audio.cpp#L23) |
| `Audio::mute` | [src/audio.cpp:L24](src/audio.cpp#L24) |
| `Audio::stop` | [src/audio.cpp:L25](src/audio.cpp#L25) |
| `Audio::loop` | [src/audio.cpp:L28](src/audio.cpp#L28) |

`Application::start/commands`와 `Application::input/frozen/record`는 `main.cpp`의 [01]/[02]에 인라인 정의돼 있습니다. `localTimestamp/readScores/saveScore`는 `scores.cpp`의 [01]/[02]에 있습니다.
<!-- CODE_MAP_END -->

## 7. 검증과 발표

규칙 자동 테스트와 실제 GUI 확인 내역은 [검증 기록](docs/VALIDATION.md), 3분 이내 발표 동선은 [시연 순서](docs/DEMO_GUIDE.md)에 있습니다. 테스트를 다시 실행하면 결과가 콘솔에 표시됩니다.

연습 장면은 준비된 배치로 기능을 빠르게 관찰하기 위한 기능입니다. 실제 규칙 엔진과 동일한 `Game::update`, `explodeBombs`, `shortestPath`, `resolveContacts`를 사용합니다. 연습 장면의 폭탄 배치와 능력은 시연을 위해 다르며, 일반 캠페인과 구분 표시합니다. 모든 연습 장면은 1인 전용이며 안전한 출발점에서 시작합니다.

원본 PDF는 ETL에 프로젝트 ZIP 업로드와 3분 미만 데모를 안내합니다. `python scripts/package.py`를 실행하면 소스·빌드 스크립트·README·테스트·문서·실행 파일·원본 명세를 묶은 `dist/BomberLab-demo.zip`이 생성됩니다. ETL 제출은 별도로 진행합니다.

수정 후 `python scripts/update_code_map.py`, `python scripts/package.py` 순으로 실행하면 줄 번호와 ZIP을 다시 생성합니다. ZIP에는 개인 플레이 기록과 임시 캡처가 들어가지 않습니다. `dist/SHA256SUMS.txt`에 ZIP의 SHA256을 저장합니다.

## 8. 파일 구성

```text
final_project/
  final_project.pdf          원본 명세
  README.md                  실행법·모든 요구사항·알고리즘·줄 번호
  Run Demo.cmd / run.ps1     소스에 맞는 빌드 선택·원클릭 실행
  build.ps1                  GCC 빌드 + 테스트
  CMakeLists.txt             GCC/MSVC용 대체 빌드
  src/
    game.hpp / game.cpp      플랫폼 독립 게임 규칙
    movement.hpp             프레임별 이동 입력·회전 버퍼
    renderer.hpp / .cpp      2D OpenGL 자원·화면 합성·캡처
    viewport.hpp             창 크기별 화면 비율·중앙 배치·여백 계산
    retro.cpp                1122(4) 클래식 화면·셰이딩·홈/STAGE/HUD
    audio.hpp / .cpp         PCM 배경 음악·효과음
    scores.hpp / .cpp        로컬 랭킹 읽기·정렬·원자적 교체
    main.cpp                 창·입력·고정 틱·전체 수명 관리
  tests/test_game.cpp         85개 게임 규칙·회귀 테스트
  tests/test_controls.cpp     20개 Win32 입력·화면 전환·아이콘 테스트
  scripts/update_code_map.py  README 줄 번호 자동 갱신
  scripts/package.py          배포 ZIP·SHA256 생성 및 무결성 검사
  docs/DEMO_GUIDE.md          발표용 시연 순서
  docs/VALIDATION.md          검증 내역
  docs/CHANGES_1729.md        이번 수정 메모·직접 확인 순서
  docs/demo.png              실제 실행 화면
  build/BombermanDemo.exe     Windows x64 실행 파일
  build/bomber_tests.exe      테스트 실행 파일
  dist/BomberLab-demo.zip     배포용 묶음
```
