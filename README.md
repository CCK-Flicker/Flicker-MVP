# 시간 관리국 · Department of Time

**한 물체를 과거로 되돌리는 동안 다른 물체를 미래로 보내 길을 여는 1인칭 3D 퍼즐 게임입니다.** 시간 거래를 독점하는 기관에 출근한 플레이어는 시간총으로 고장 난 설비를 복구하고, 출입 권한을 얻어 퇴근을 시도합니다.

**팀 Flicker · 싱글플레이 · Windows 10/11 x64 · C++20 · DirectX 11**

**[Windows 실행 파일 다운로드](https://raw.githubusercontent.com/CCK-Flicker/Flicker-MVP/4c636c0ffdaed3054c5df8085368f3bcf6a2980e/Windows/AtlasPrologue.exe)** · [실행 및 조작 안내](RUN.md) · [Windows 빌드·테스트 결과](https://github.com/CCK-Flicker/Flicker-MVP/actions/runs/50602361971)

## 바로 플레이

1. `AtlasPrologue.exe`를 내려받아 실행합니다. 원자로 열차 화면에서 **게임 시작**을 클릭하거나 **Enter**를 누르면 나무와 다리 튜토리얼이 시작됩니다.
2. 끊어진 다리를 **좌클릭**하고 화분을 **우클릭**한 다음 **F를 누르고** 있습니다. 다리가 이어지는 동안 화분의 나무가 자랍니다. 중간에 F를 놓았다가 다시 눌러 두 물체가 함께 멈추고 이어지는 것을 확인할 수 있습니다.
3. 복구된 다리를 건너 출구를 통과합니다. Stage 1을 바로 확인하려면 **F10**을 누르고 **Space**로 기상 연출을 건너뜁니다. 정면 작업대의 끊어진 전선을 좌클릭하고 왼쪽 구석의 토마토를 우클릭한 뒤 F를 누르고 있으면 전선이 이어지고 조명이 켜지는 동시에 토마토가 익습니다.

## 핵심 규칙

시간총은 두 물체 사이에 **같은 양의 시간**을 옮깁니다. 파란 과거 빔으로 고른 물체는 시간을 내주고, 주황 미래 빔으로 고른 물체는 그만큼 시간을 받습니다. Stage 1과 Stage 2에서는 각 물체의 시간이 따로 유지되므로 중간 상태에서 대상을 바꿔 이어서 풀 수 있습니다. 두 물체가 반대 방향으로도 움직일 수 있으면 빔을 바꿔 쏴 앞선 전송을 되돌릴 수 있습니다. 화면의 두 게이지로 각 물체의 잔량을 확인합니다.

![Stage 1 점등 후 작업대. 복구된 전선 옆에 토마토 화분이 놓여 있다.](docs/graphics/stage1-time-transfer.png)

튜토리얼, Stage 1, Stage 2의 공통 조작입니다.

| 조작 | 동작 |
| --- | --- |
| WASD · 마우스 | 이동 · 시점 이동 및 조준 |
| 좌클릭 · 우클릭 | 과거로 돌릴 물체 선택 · 미래로 진행시킬 물체 선택 |
| F 길게 누르기 | 누르는 동안 전송, 놓으면 정지 |
| E · H | 가까운 물체 조사·사용 · 현재 상황의 도움말 |
| Esc · R | 닫기·선택 취소·일시 정지 · 현재 방 재시작 |
| F1 · F9 · F10 · F2 | 시작 화면 · 튜토리얼 · Stage 1 · 아틀라스 프롤로그 |

나무와 다리 튜토리얼에서는 마우스 휠로 전송량을 조절할 수 있습니다. **Tab**을 눌러 커서를 꺼낸 뒤 화면의 **Help**를 클릭해도 도움말을 열 수 있습니다.

## 플레이 가능한 구간

소스를 새로 빌드하면 **원자로 열차 시작 화면 → 나무와 다리 → 토마토와 사원증 → 얼어붙은 비상 열쇠 → 037호 숙소** 순으로 이어집니다.

| 구간 | 플레이 목표 |
| --- | --- |
| 튜토리얼 · 나무와 다리 | 다리와 화분으로 같은 양의 시간이 두 물체 사이에서 옮겨가는 규칙을 익힙니다. |
| Stage 1 · 토마토와 사원증 | 정전된 방에서 전력을 복구하고 사원증을 확보합니다. 사원증을 인증하고 직접 문을 통과하면 `CLEAR`와 암전 뒤 Stage 2로 이어집니다. |
| Stage 2 · 얼어붙은 비상 열쇠 | 중앙 승강장, 세척실, 해동실을 오가며 물 높이와 설비 상태를 바꿉니다. 얼음 속 비상 열쇠를 꺼내 승강기로 하강하면 037호 숙소에서 깨어납니다. |
| 아틀라스 프롤로그 | 037호 숙소에서 시작해 열차와 지하 산업 시설을 탐색합니다. 집하장에서는 한 장치의 시간을 두 설비에 나눠 보내 통로를 엽니다. |

위 다운로드는 Stage 2까지 포함한 빌드입니다. 제출 PDF에 나온 메뉴·튜토리얼·Stage 1·프롤로그 화면은 [PDF 검수 기준 빌드 `775fe98`](https://github.com/CCK-Flicker/Flicker-MVP/tree/775fe98)에서 촬영했습니다. PDF의 Stage 2 화면은 당시 설계 시각화입니다.

## 구현과 제작 기록

- **동시 전송과 물체 상태** · Stage 1과 Stage 2는 매 틱 한 물체의 시간을 줄이는 동시에 상대 물체의 시간을 늘립니다. 물체별 시간에 따라 전선, 조명, 물 높이와 출입 조건이 갱신됩니다. [Stage 1 퍼즐 코드](Stage1/Puzzle.cpp) · [Stage 2 퍼즐 코드](Stages/Stage2/Puzzle.cpp)
- **구간 연결과 3D 렌더링** · 구간 ID와 다음 구간을 등록해 시작점과 전환을 관리합니다. 공통 DirectX 11 렌더러가 두 방의 조명과 빔을 그립니다. [구간 연결](Campaign/Route.cpp) · [렌더러](native/Renderer.cpp) · [그래픽 검수 화면](docs/graphics-quality.md)
- **AI 활용과 적용 결과** · Codex로 퍼즐별 물체 상태·입력·완료 조건을 구현 명세로 구체화하고, 출구 통과와 전환을 자동 검증했습니다. ElevenLabs의 Hani 음성으로 제출 영상의 기관 방송과 시연 내레이션을 제작해 대본, 음성 테이크, 타임코드를 남겼습니다. [퍼즐 구현 명세](docs/stage-and-story-notes.md) · [음성 제작 기록](Audio/ElevenLabs/README.md) · [첫 방 시연 대본](Audio/ElevenLabs/tutorial-montage/README.md)

## 빌드와 테스트

Windows에서 **Visual Studio 2022의 C++ 데스크톱 개발 워크로드**, **Windows SDK**, **CMake 3.22 이상**을 설치하고, 저장소 루트의 Developer PowerShell에서 실행합니다.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
.\build\Release\AtlasPrologue.exe
```

Stage 2부터 확인하려면 내려받은 파일이 있는 폴더에서 `.\AtlasPrologue.exe --start=stage2`를 실행합니다. `stage1_walk`는 메뉴부터 전송 정지·재개, 사원증 인증, Stage 2 진입까지 검증합니다. `stage2_walk`는 Stage 2의 복수 진행 순서와 승강기 하강 뒤 숙소 기상·이동을 확인합니다. [Stage 1 검증 코드](Stage1/Verify.cpp) · [Stage 2 검증 코드](tests/Stage2.cpp) · [배포 빌드 `4c636c0`의 Windows CI 결과](https://github.com/CCK-Flicker/Flicker-MVP/actions/runs/50602361971)

## 팀 개발 가이드

| 수정할 부분 | 코드 |
| --- | --- |
| 구간 순서·직접 진입 | [구간 등록](Campaign/Route.cpp) · [공통 Stage 인터페이스](Campaign/Stage.h) |
| Stage 1 배치·소품·완료 조건 | [배치](Stage1/Layout.cpp) · [소품](Stage1/Props/) · [퍼즐](Stage1/Puzzle.cpp) |
| Stage 2 방 배치·장치 | [배치](Stages/Stage2/Layout.cpp) · [소품](Stages/Stage2/Props/) · [퍼즐](Stages/Stage2/Puzzle.cpp) |

[팀 작업 절차와 스테이지 추가 예제](https://github.com/CCK-Flicker/Flicker-MVP/blob/4c636c0ffdaed3054c5df8085368f3bcf6a2980e/README.md#팀-개발-가이드) · [아틀라스 프롤로그 동선](Prologue/README.md) · [Stage 2 설계와 풀이](docs/stage-2-elevator-flow.md) · [초기 10개 층과 엔딩 기획](https://github.com/CCK-Flicker/Flicker-MVP/blob/4d510da/README.md) · [이전 10개 층 버전 실행 안내](RUN.md#기존-본편)
