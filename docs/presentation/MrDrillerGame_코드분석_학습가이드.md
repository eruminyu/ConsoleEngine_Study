# MrDrillerGame 코드 분석 및 학습 가이드

## 문서 목적

이 문서는 발표 대본이 아니라 프로젝트 전체를 이해하기 위한 학습 자료다.

목표는 다음 질문에 스스로 답할 수 있는 상태가 되는 것이다.

1. 프로그램이 실행되면 어떤 객체가 어떤 순서로 만들어지는가?
2. 한 프레임에서 입력·게임 규칙·렌더링은 어떤 순서로 처리되는가?
3. Engine, Level, Actor는 각각 무엇을 책임지는가?
4. 플레이어 이동, 드릴, 연결 탐색과 그룹 중력은 어떻게 이어지는가?
5. 산소, 깊이, 게임 결과와 UI는 어떻게 연결되는가?
6. 자동 모드는 어떤 상태를 탐색하고 왜 산소량을 포함하는가?
7. 현재 코드의 장점과 개선할 부분은 무엇인가?

---

# 1. 한 문장으로 이해하는 프로젝트

`MrDrillerGame`은 CraftEngine의 프레임 루프와 `Level`·`Actor` 생명주기를 이용하고, `DrillerLevel`이 격자 월드의 블록·중력·산소·카메라·자동 경로를 조정하는 C++20 콘솔 게임이다.

---

# 2. 솔루션 구조

```text
ConsoleGameProject.slnx
├─ CraftEngine       공통 콘솔 게임 엔진 DLL
├─ Game              소코반 수업 예제
├─ ShootingGame      슈팅게임 수업 예제
└─ MrDrillerGame     개인 게임 프로젝트
```

MrDrillerGame의 주요 폴더는 다음과 같다.

```text
MrDrillerGame
├─ Main.cpp
├─ Game
│  ├─ DrillerGame.h/.cpp   화면 상태 전환
│  └─ GameSetting.h        격자·화면·목표 깊이 상수
├─ Level
│  ├─ StartLevel           시작 메뉴
│  ├─ DrillerLevel         게임 규칙의 중심
│  └─ PauseLevel           일시정지 화면
├─ Actor
│  ├─ Player               입력, 이동, 방향, 플레이어 낙하
│  ├─ Block                블록 종류와 3×3 출력
│  └─ UIActor              깊이·점수·산소·조작법 HUD
└─ Utils
   └─ Timer                deltaTime 누적 타이머
```

---

# 3. CraftEngine의 핵심 구조

## 3.1 Engine

핵심 파일: [Engine.cpp](../../CraftEngine/Engine/Engine.cpp), [Engine.h](../../CraftEngine/Engine/Engine.h)

`Engine`은 게임 규칙을 직접 알지 못한다. 다음과 같은 공통 실행만 담당한다.

- 엔진 설정 로드
- 입력 객체 생성
- Renderer 생성
- CollisionSystem 생성
- 고정 목표 프레임 기반 게임 루프
- Level 이벤트 호출
- Level 전환
- 액터 추가·삭제 반영
- 종료 처리

## 3.2 한 프레임의 정확한 순서

`Engine::Run()`의 처리 순서는 다음과 같다.

```text
1. ProcessInput()
2. QueryPerformanceCounter로 deltaTime 계산
3. 목표 프레임 시간이 지났는지 확인
4. OnInitialized()
5. BeginPlay()
6. Tick(deltaTime)
7. ProcessCollision()
8. Draw()
9. nextLevel이 있으면 mainLevel 전환
10. ProcessAddAndDestroyActors()
11. SavePreviousActorStates()
12. SavePreviousInputStates()
13. previous 시간 갱신
```

중요한 점은 액터 생성과 삭제가 `Tick()` 도중 바로 `actorList`에 반영되지 않는다는 것이다.

## 3.3 Level

핵심 파일: [Level.cpp](../../CraftEngine/Level/Level.cpp), [Level.h](../../CraftEngine/Level/Level.h)

`Level`은 자신에게 배치된 `Actor` 목록을 소유한다.

- `OnInitialized()`: Level당 한 번 초기화
- `BeginPlay()`: 새 Actor마다 한 번 초기화
- `Tick()`: 활성 Actor 갱신
- `Draw()`: 활성 Actor 출력 명령 제출
- `SpawnActor<T>()`: Actor 생성 예약
- `ProcessAddAndDestroyActors()`: 프레임 끝에서 목록 변경

## 3.4 Actor

핵심 파일: [Actor.cpp](../../CraftEngine/Actor/Actor.cpp), [Actor.h](../../CraftEngine/Actor/Actor.h)

모든 게임 객체의 공통 기반이다.

- 문자열 이미지
- 색상
- 위치와 이전 위치
- 문자열 너비
- 렌더 정렬 순서
- 활성·삭제 예약 상태
- 소유 Level 약참조

`Destroy()`는 객체를 즉시 삭제하지 않고 `hasExpired = true`로 설정한다.

## 3.5 스마트 포인터 소유 관계

```text
Engine
  └─ shared_ptr<Level> mainLevel
        └─ vector<shared_ptr<Actor>> actorList
              └─ weak_ptr<Level> owner
```

Actor가 Level을 `shared_ptr`로 소유하지 않는 이유는 순환 참조 방지다.

```text
Level이 Actor를 shared_ptr로 소유
Actor도 Level을 shared_ptr로 소유
→ 서로의 참조 수가 0이 되지 않음
```

따라서 Actor는 `weak_ptr`로 Level을 가리키며, 필요할 때 `lock()`해서 사용한다.

## 3.6 커스텀 타입 시스템

핵심 파일: [CraftObject.h](../../CraftEngine/Core/CraftObject.h)

`TYPE_DECLARATIONS` 매크로는 각 클래스에 고유 타입 ID를 만들고 부모 타입까지 검사하도록 한다.

```cpp
if (actor->IsTypeOf<Block>())
{
    // Block 또는 Block 파생 타입
}
```

`Craft::Cast<T>()`는 커스텀 타입 검사 후 `static_pointer_cast`를 사용한다.

## 3.7 Renderer와 이중 버퍼

핵심 파일: [Renderer.cpp](../../CraftEngine/Render/Renderer.cpp), [ScreenBuffer.cpp](../../CraftEngine/Render/ScreenBuffer.cpp)

Actor는 콘솔에 직접 그리지 않고 `Renderer::Submit()`으로 렌더 명령을 제출한다.

```text
Actor::Draw
→ Renderer::Submit
→ renderQueue
→ Frame 문자 배열에 정렬 순서대로 기록
→ 현재 ScreenBuffer에 출력
→ 활성 버퍼 교체
```

두 개의 콘솔 화면 버퍼를 번갈아 사용해 화면 깜빡임을 줄인다.

## 3.8 엔진 충돌과 MrDriller 격자 충돌의 차이

CraftEngine의 `CollisionSystem`은 이전 위치와 현재 위치를 포함하는 Swept AABB 방식으로 Actor 충돌을 찾는다.

MrDrillerGame의 주요 충돌은 `GetBlockAt(position)`으로 특정 논리 셀의 점유 여부를 찾는다.

```text
엔진 CollisionSystem
→ 이동 중 겹침과 Actor 폭을 검사

MrDriller GetBlockAt
→ 정확한 격자 한 칸에 Block이 있는지 검사
```

MrDriller의 이동과 블록 규칙은 격자 기반이므로 직접 셀을 조회하는 방식이 규칙을 표현하기 쉽다.

---

# 4. 프로그램 시작부터 첫 플레이 프레임까지

## 4.1 main()

핵심 파일: [Main.cpp](../../MrDrillerGame/Main.cpp)

```text
콘솔 제목 설정
→ DrillerGame 객체 생성
→ game.Run()
```

## 4.2 DrillerGame 생성

핵심 파일: [DrillerGame.cpp](../../MrDrillerGame/Game/DrillerGame.cpp)

생성자에서 세 Level을 만든다.

```text
levelList[0] = StartLevel
levelList[1] = DrillerLevel
levelList[2] = PauseLevel
```

이후 `ChangeState(StartMenu)`가 `mainLevel`을 시작 메뉴로 설정한다.

## 4.3 StartLevel에서 게임 시작

핵심 파일: [StartLevel.cpp](../../MrDrillerGame/Level/StartLevel.cpp)

- 위·아래 키: 메뉴 인덱스 변경
- Z 키 + GAME START: `StartGame()`
- Z 키 + EXIT: `ExitGame()`

`StartGame()`은 `RestartGame()`을 호출한다.

```text
새 DrillerLevel 생성
→ levelList의 GamePlay 항목 교체
→ ChangeState(GamePlay)
```

새 Level을 만드는 이유는 재시작 시 블록, 산소, 점수, 카메라와 게임 결과를 초기 상태로 되돌리기 위해서다.

## 4.4 DrillerLevel 초기화

핵심 파일: [DrillerLevel.cpp](../../MrDrillerGame/Level/DrillerLevel.cpp)

`OnInitialized()`에서 다음을 수행한다.

1. 부모 `Level::OnInitialized()` 호출
2. 난수 시드 설정
3. 자동 완주 보장 경로의 범위와 방향 무작위 결정
4. Player 생성 예약
5. UIActor 생성 예약
6. y=24까지 초기 블록 행 생성 예약

Actor는 `addRequestedActorList`에 먼저 들어가므로 실제 `actorList` 반영은 프레임 끝이다. 다음 프레임부터 `BeginPlay`, `Tick`, `Draw` 대상이 된다.

---

# 5. 화면과 월드 설정

핵심 파일: [GameSetting.h](../../MrDrillerGame/Game/GameSetting.h)

| 상수 | 값 | 의미 |
|---|---:|---|
| `cellWidth` | 3 | 논리 셀의 콘솔 문자 너비 |
| `cellHeight` | 3 | 논리 셀의 콘솔 문자 높이 |
| `gridWidth` | 10 | 월드 가로 셀 수 |
| `visibleGridRows` | 9 | 한 화면에 보이는 논리 행 수 |
| `targetDepth` | 100 | 클리어 목표 깊이 |
| `depthOriginY` | 6 | 깊이 0m 기준 월드 Y |
| `worldHeight` | 107 | 0~100m를 포함한 전체 월드 Y 범위 |
| `playAreaWidth` | 30 | 10칸 × 3문자 |
| `uiAreaWidth` | 20 | 오른쪽 UI 폭 |
| `screenHeight` | 30 | 콘솔 화면 높이 |

`GameSetting.h` 주석 중 “목표 200m”라는 설명은 현재 `targetDepth = 100`과 일치하지 않는다. 발표와 동작 기준은 실제 상수인 100m다.

---

# 6. Player 분석

핵심 파일: [Player.cpp](../../MrDrillerGame/Actor/Player.cpp), [Player.h](../../MrDrillerGame/Actor/Player.h)

## 6.1 생성과 위치

Player는 `@@@` 이미지와 밝은 흰색으로 Actor를 초기화한 뒤 논리 좌표 `(gridWidth / 2, 2)`에 배치된다.

실제 화면에서는 `Draw()`가 세 줄 ASCII 캐릭터를 그리므로 Actor 기본 이미지는 직접 사용되지 않는다.

## 6.2 Draw()

```text
Owner를 DrillerLevel로 Cast
→ 현재 월드 위치가 카메라 범위 안인지 확인
→ WorldToScreen으로 출력 위치 계산
→ 바라보는 방향에 따라 ASCII sprite 변경
→ 3줄을 Renderer에 제출
```

바라보는 방향은 `playerLook`으로 저장한다.

## 6.3 Tick()의 초기 조건

```cpp
if (!level || !level->IsPlaying() || level->IsAutoMode())
{
    return;
}
```

- Owner Level이 없으면 입력 처리 불가
- 게임오버·클리어 상태에서는 이동 불가
- 자동 모드에서는 Player가 직접 입력을 처리하지 않음

## 6.4 플레이어 중력

```text
fallTimer.Tick(deltaTime)
→ 0.2초 경과 확인
→ 아래 예정 위치 계산
→ worldHeight 안인지 확인
→ 아래에 Block이 없는지 확인
→ 가능하면 한 칸 하강
→ Timer Reset
```

Timer는 실제 낙하 성공 여부와 관계없이 판정할 때마다 Reset된다. 즉, 이 Timer의 의미는 “다음 중력 판정까지의 시간”이다.

## 6.5 드릴

Z 키를 누르면 `playerLook` 방향으로 한 칸 이동한 좌표를 계산하고 `DrillerLevel::DrillBlockAt()`을 호출한다.

Player는 블록 제거 규칙과 산소 비용을 알지 않는다. 목표 좌표만 Level에 전달한다.

## 6.6 좌우 이동과 한 칸 오르기

오른쪽을 예로 들면 다음과 같다.

```text
오른쪽 칸에 블록 없음
→ 오른쪽을 보고 한 칸 이동

오른쪽 칸에 블록 있음 + 아직 오른쪽을 보지 않음
→ 이동하지 않고 오른쪽으로 방향만 변경

오른쪽 칸에 블록 있음 + 이미 오른쪽을 봄
→ 블록 위 칸 검사
→ 비어 있으면 한 칸 위로 올라감
```

위·아래 방향키는 이동하지 않고 바라보는 방향만 바꾼다.

## 6.7 최종 경계 검사

모든 입력 처리 뒤 `newPosition`이 다음 조건을 만족할 때만 `SetPosition()`한다.

```text
0 <= x < gridWidth
0 <= y < worldHeight
```

---

# 7. Block 분석

핵심 파일: [Block.cpp](../../MrDrillerGame/Actor/Block.cpp), [Block.h](../../MrDrillerGame/Actor/Block.h)

## 7.1 블록 종류

```text
Red, Blue, Green, Yellow
Dust
Oxygen
```

`IsColorBlock()`은 일반 네 색상만 참이다.

## 7.2 논리 종류와 콘솔 색상

`SetColor`는 게임 규칙에 사용하는 논리 종류다. `ChangeColor()`는 이를 CraftEngine의 `Color` 값으로 변환한다.

이 분리 덕분에 연결 탐색은 `SetColor`로 비교하고, Renderer는 콘솔 색상만 사용한다.

## 7.3 Draw()

- 일반 블록: `###`
- 먼지 블록: `XXX`
- 산소 블록: `OOO`

각 문자열을 3줄 출력해 논리 한 칸을 3×3 문자로 표현한다.

---

# 8. DrillerLevel의 Tick 순서

`DrillerLevel::Tick()`은 게임 규칙이 만나는 중심이다.

정확한 순서는 다음과 같다.

```text
1. ESC 입력 → PauseGame 후 return
2. 게임 종료 상태 + R 입력 → RestartGame 후 return
3. 플레이 중 SPACE 입력 → AutoMode 토글
4. Level::Tick(deltaTime)
   └─ Player, Block, UIActor의 Tick
5. UpdateCameraOffset()
6. 게임 중이 아니면 return
7. UpdateBlockGravity(deltaTime)
8. 플레이어 아래쪽 행 추가 생성
9. UpdateAutoMode(deltaTime)
10. 카메라 위쪽 오래된 블록 정리 예약
11. 산소 자연 감소
12. 깊이 100m 검사 → GameClear
13. 산소 0 검사 → GameOver
```

이 순서를 외워야 하는 이유는 기능 간 결과가 달라지기 때문이다.

- Player 입력 후 카메라 위치 갱신
- 블록 중력 처리 후 자동 행동
- 산소 비용과 깊이 결과를 마지막에 판정

---

# 9. 월드 행 생성과 보장 경로

## 9.1 GenerateRowsThrough()

아직 만들지 않은 y부터 요청받은 `endY`까지 각 x 셀에 Block을 생성한다.

일반 셀 확률은 다음과 같다.

- 산소 블록: 4%
- 먼지 블록: 다음 10%
- 나머지: 일반 네 색상 무작위

## 9.2 보장 경로

자동 모드가 산소 규칙을 지키며 목표까지 갈 수 있도록 별도 경로를 계산한다.

게임 시작 시 정하는 값:

- `routeLeftX`
- `routeRightX`
- `routeRowsPerStep` 2~4
- `routeInitialDirection` -1 또는 1

경로는 좌우 끝점을 왕복한다.

보장 경로 셀에는 먼지 블록을 배치하지 않고, 10m마다 산소 블록을 배치한다.

`x == routeX`뿐 아니라 `x == previousRouteX`도 경로로 처리해 경로가 옆으로 이동하는 구간을 연결한다.

---

# 10. 드릴과 연결 블록 탐색

## 10.1 DrillBlockAt()

```text
목표 좌표 Block 조회
→ 없으면 return
→ FindConnectedBlocks로 제거 그룹 계산
→ 블록 종류에 따라 산소 변경
→ 그룹 크기 × 10점 추가
→ 그룹의 모든 Block에 Destroy 요청
```

산소 비용은 목표 블록 종류를 기준으로 한 번 적용된다. 연결 그룹의 각 블록마다 산소 3을 소비하지 않는다.

## 10.2 FindConnectedBlocks()

특수 블록이면 시작 블록 하나만 반환한다.

일반 색상 블록이면 다음 방식으로 탐색한다.

```text
connectedBlocks = [startBlock]

index = 0부터 connectedBlocks.size()까지 반복
  current = connectedBlocks[index]
  current의 상·하·좌·우 좌표 계산
  각 이웃에서 Block 조회
  같은 색인지 확인
  이미 connectedBlocks에 있는지 확인
  새 블록이면 목록 뒤에 추가
```

목록 크기가 탐색 도중 늘어나므로 새로 발견한 블록도 이후 반복에서 검사한다.

## 10.3 시간 복잡도 관점

현재 구현은 학습 프로젝트 규모에서는 동작하지만 다음 비용이 겹친다.

- `GetBlockAt()`: Actor 전체 순회
- 방문 여부: `std::find()`로 연결 목록 순회
- 각 Block마다 최대 네 이웃 조회

월드가 커지면 좌표→Block 인덱스와 방문 집합이 필요하다.

---

# 11. 그룹 중력

## 11.1 왜 개별 이동이 위험한가?

Actor A를 먼저 아래로 옮기면 Actor B가 아래를 검사할 때 A의 새 위치를 보게 된다. 순회 순서가 게임 결과에 영향을 줄 수 있다.

## 11.2 현재 해결 구조

```text
processedBlocks
→ 이미 그룹 판정을 마친 Block 목록

movableGroups
→ 이번 중력 틱에 이동 가능한 그룹 목록
```

각 그룹에 대해 다음을 확인한다.

1. 모든 블록의 아래 위치 계산
2. 월드 끝 또는 아직 생성되지 않은 행인지 확인
3. 아래에 다른 그룹 Block이 있는지 확인
4. 모두 통과하면 movableGroups에 저장

모든 판정이 끝난 뒤 그룹 Block의 y를 1 증가시킨다.

## 11.3 같은 그룹 내부 블록

그룹 Block 아래에 같은 그룹 Block이 있는 경우는 낙하를 막지 않는다.

예:

```text
R
R
빈칸
```

위 R 아래에는 R이 있지만 같은 그룹이므로 전체 그룹은 함께 한 칸 떨어질 수 있다.

## 11.4 플레이어 압사

블록의 새 위치가 Player 위치라면 `gameResult = GameOver`로 바뀐다.

자동 모드에서는 낙하 예정 그룹이 Player를 덮치려 할 때 위협 Block을 찾아 위쪽으로 드릴한다. 수동 모드는 원래 압사 규칙을 유지한다.

---

# 12. 산소·점수·깊이·게임 결과

## 12.1 산소

```text
초기값: 100
자연 감소: 1초당 1
일반 블록 드릴: -3
먼지 블록 드릴: -20
산소 블록 드릴: 100으로 회복
```

자연 감소는 `while (oxygenTimer >= 1.0f)`로 처리한다. 한 프레임이 1초 이상 지연되어도 누락된 초만큼 반복 감소할 수 있다.

## 12.2 점수

```text
점수 증가 = 연결 제거 블록 수 × 10
```

## 12.3 깊이

```text
depth = player.y - depthOriginY
```

0보다 작으면 0으로 반환한다.

## 12.4 GameResult

```text
Playing
GameOver
GameClear
```

bool 두 개로 게임오버와 클리어를 따로 저장하면 둘 다 참인 모순 상태가 생길 수 있다. enum은 한 번에 한 상태만 표현한다.

---

# 13. 자동 모드와 경로 탐색

## 13.1 자동 행동 주기

SPACE로 자동 모드를 토글한다. 자동 행동은 0.18초마다 수행된다.

```text
아래쪽 행 생성 보장
→ FindAutoPath()
→ 경로가 없으면 AutoMode 종료
→ 다음 칸 방향으로 playerLook 변경
→ 다음 칸에 Block이 있으면 DrillBlockAt()
→ 없으면 Player 위치 이동
```

## 13.2 SearchState

```cpp
struct SearchState
{
    Vector2 position;
    int oxygen;
};
```

위치뿐 아니라 산소량까지 상태에 포함한다.

## 13.3 visited 배열

```text
visited[worldHeight][gridWidth][101]
previous[worldHeight][gridWidth][101]
```

현재 값으로 약 `107 × 10 × 101 = 108,070`개의 가능한 상태가 있다.

## 13.4 이웃 비용

다음 위치로 이동할 때 먼저 산소 1을 차감한다. 이는 실제 1초 자연 감소와 완전히 같은 시간 계산이 아니라 보수적인 탐색 비용이다.

다음 셀에 Block이 있으면:

- 산소 블록: 100
- 먼지 블록: 추가 -20
- 일반 블록: 추가 -3

산소가 0 이하인 상태는 탐색하지 않는다.

## 13.5 경로 복원

목표 y에 도달한 상태에서 `previous`를 따라 시작 상태까지 역추적하고, 결과를 뒤집어 시작→목표 경로를 만든다.

---

# 14. UIActor

핵심 파일: [UIActor.cpp](../../MrDrillerGame/Actor/UIActor.cpp)

`UIActor::Draw()`은 DrillerLevel의 공개 조회 함수만 사용한다.

- 깊이 / 목표 깊이
- 점수
- 수동·자동 모드
- 산소 세로 게이지
- 조작법
- 클리어·게임오버·재시작 안내

UIActor가 산소를 직접 감소시키거나 게임 결과를 바꾸지 않는다는 점이 중요하다. UI는 상태를 읽고 표현만 한다.

---

# 15. 일시정지와 재시작

## 일시정지

플레이 중 ESC:

```text
DrillerLevel::Tick
→ DrillerGame::PauseGame
→ mainLevel = PauseLevel
```

기존 DrillerLevel 객체는 `levelList`에 그대로 남아 있으므로 Resume 시 같은 게임 상태로 돌아간다.

## 재시작

```text
새 DrillerLevel 생성
→ 기존 GamePlay 항목 교체
→ GamePlay 상태 전환
```

재시작은 상태를 수동으로 하나씩 초기화하지 않고 새 Level로 교체한다.

---

# 16. 현재 코드의 강점

1. 현재 위치와 예정 위치를 분리했다.
2. 월드 좌표와 출력 좌표를 분리했다.
3. Level과 Actor의 책임이 대체로 구분돼 있다.
4. 생성·삭제를 프레임 끝에 반영해 순회 안정성을 유지한다.
5. 그룹 중력에서 판정과 적용을 분리했다.
6. `GameResult` enum으로 모순 상태를 차단했다.
7. 수동과 자동 드릴이 `DrillBlockAt()` 규칙을 공유한다.
8. 오래된 블록을 정리해 Actor 수 증가를 제한한다.
9. 전체 솔루션 Debug x64 빌드가 성공한다.

---

# 17. 현재 코드의 개선 지점

## 17.1 DrillerLevel의 책임 집중

`DrillerLevel.cpp`는 맵 생성, 드릴, 중력, 산소, 카메라, 자동 경로를 모두 포함한다.

향후 후보:

```text
BlockField       좌표별 Block 저장과 조회
BlockGravity     그룹 낙하 판정
OxygenSystem     산소 변화 규칙
WorldGenerator   행 생성과 보장 경로
AutoNavigator    경로 탐색
```

실제로 리팩터링할 때는 먼저 테스트를 만들고 사용자 승인 후 기능을 바꾸지 않는 범위에서 진행해야 한다.

## 17.2 GetBlockAt() 반복 순회

현재는 Actor 목록을 선형 검색한다. 10×107 크기에서는 버틸 수 있지만 경로 탐색과 그룹 탐색에서 반복 호출된다.

개선 후보:

- `std::vector<std::vector<std::weak_ptr<Block>>>`
- `(x, y)`를 키로 하는 해시 맵
- Block 전용 격자와 Actor 목록 동기화

## 17.3 자동화 테스트 부재

현재 저장소에는 테스트 프로젝트가 없다.

우선순위가 높은 테스트:

1. 같은 색 블록 연결 탐색
2. 특수 블록이 그룹에 포함되지 않는지
3. 그룹 아래 일부만 막힌 경우 낙하하지 않는지
4. 그룹 전체가 비었을 때 정확히 한 칸 떨어지는지
5. 일반·먼지·산소 비용
6. 깊이 100m 클리어
7. 산소 0 게임오버
8. Pause 후 같은 Level로 복귀
9. Restart 후 점수·산소·월드 초기화
10. 자동 탐색의 산소 상태 중복 차단

## 17.4 마법 숫자

다음 값은 `GameSetting.h`로 모을 수 있다.

- 플레이어 낙하 0.2초
- 그룹 중력 0.2초
- 자동 행동 0.18초
- 오래된 블록 보존 10행
- 자동 생성 여유 10행
- 일반/먼지 산소 비용 3/20

## 17.5 문서와 코드 불일치

과거 학습 문서에는 목표 깊이 150m, 주석에는 200m, 기존 PPT에는 50m가 남아 있었다. 현재 코드는 100m다.

발표와 최종 문서에서는 실제 코드를 기준으로 100m로 통일했다.

---

# 18. 수동 테스트 표

| 범주 | 테스트 | 기대 결과 |
|---|---|---|
| 이동 | 빈 좌우 칸 이동 | 한 칸 이동 |
| 이동 | 블록을 처음 마주침 | 이동 없이 방향만 변경 |
| 이동 | 같은 방향 재입력, 블록 위 빈칸 | 한 칸 오름 |
| 방향 | 위·아래 키 | 이동 없이 방향만 변경 |
| 중력 | 플레이어 아래 빈칸 | 0.2초마다 한 칸 낙하 |
| 중력 | 플레이어 아래 블록 | 현재 위치 유지 |
| 드릴 | 빈칸에 Z | 변화 없음 |
| 드릴 | 일반 색상 연결 블록 | 같은 색 연결 그룹 제거, 수×10점, 산소 -3 |
| 드릴 | 먼지 블록 | 한 블록 제거, 산소 -20 |
| 드릴 | 산소 블록 | 한 블록 제거, 산소 100 |
| 블록 중력 | 그룹 아래 모두 빈칸 | 그룹 전체 한 칸 이동 |
| 블록 중력 | 그룹 아래 하나라도 다른 블록 | 그룹 정지 |
| 압사 | 낙하 위치에 Player | GameOver |
| 카메라 | Player 하강 | 화면 구간만 아래로 이동 |
| 결과 | 깊이 100m | GameClear |
| 결과 | 산소 0 | GameOver |
| 상태 | ESC | PauseLevel |
| 상태 | Pause에서 Enter | 기존 게임 재개 |
| 상태 | R | 새 DrillerLevel로 재시작 |

---

# 19. 3단계 학습 순서

## 1단계: 흐름 외우기

다음 네 흐름을 종이에 쓰지 않고 말한다.

1. Engine 한 프레임 순서
2. StartMenu에서 GamePlay까지
3. Z 입력에서 Block 제거까지
4. 그룹 중력 판정에서 이동까지

## 2단계: 함수 책임 설명하기

다음 함수를 한 문장으로 설명한다.

- `Player::Tick()`
- `DrillerLevel::Tick()`
- `GetBlockAt()`
- `FindConnectedBlocks()`
- `DrillBlockAt()`
- `UpdateBlockGravity()`
- `FindAutoPath()`
- `WorldToScreen()`

## 3단계: 왜 그렇게 했는지 설명하기

- 왜 예정 위치를 만드는가?
- 왜 Actor 삭제를 예약하는가?
- 왜 블록을 바로 떨어뜨리지 않는가?
- 왜 위치와 산소량을 함께 방문 상태로 쓰는가?
- 왜 Player가 산소 비용을 직접 계산하지 않는가?

---

# 20. 암기 카드

## 카드 1

**질문:** Engine과 Level의 차이는?

**답:** Engine은 모든 게임에 공통인 실행 루프를 담당하고, Level은 현재 화면과 게임 규칙을 관리한다.

## 카드 2

**질문:** 현재 위치와 예정 위치를 나누는 이유는?

**답:** 충돌과 경계를 먼저 확인하고 안전할 때만 실제 위치를 바꾸기 위해서다.

## 카드 3

**질문:** Actor의 owner가 weak_ptr인 이유는?

**답:** Level과 Actor의 순환 소유를 막기 위해서다.

## 카드 4

**질문:** 블록 그룹을 즉시 이동하지 않는 이유는?

**답:** 순회 순서가 뒤쪽 블록의 판정에 영향을 주지 않도록 판정과 적용을 분리하기 위해서다.

## 카드 5

**질문:** 자동 BFS 상태에 산소가 필요한 이유는?

**답:** 같은 위치라도 남은 산소에 따라 이후 가능한 경로가 달라지기 때문이다.

## 카드 6

**질문:** WorldToScreen의 역할은?

**답:** 고정된 월드 좌표를 카메라 오프셋과 셀 크기를 적용한 콘솔 출력 좌표로 바꾼다.

## 카드 7

**질문:** 특수 블록이 색상 그룹에 들어가지 않는 근거는?

**답:** `IsColorBlock()`이 일반 네 색상만 참을 반환한다.

## 카드 8

**질문:** 재시작은 어떻게 초기화되는가?

**답:** 기존 값을 하나씩 되돌리지 않고 새 DrillerLevel을 생성해 GamePlay 항목을 교체한다.

---

# 21. 최종 자가 점검 질문

아래 질문에 코드 없이 답할 수 있으면 발표에 필요한 구조 이해가 갖춰진 것이다.

1. `DrillerLevel::OnInitialized()`에서 생성한 Actor가 왜 그 프레임에 바로 Tick되지 않는가?
2. Pause 후 Resume하면 왜 같은 플레이 상태가 남아 있는가?
3. Restart하면 왜 산소와 점수가 초기화되는가?
4. 먼지 블록 여러 개가 붙어 있어도 왜 한 번에 하나만 제거되는가?
5. 일반 블록 그룹 아래에 같은 그룹 블록이 있어도 왜 낙하 가능한가?
6. `CleanupBlocksAboveView()`가 바로 vector에서 erase하지 않는 이유는?
7. 자동 모드에서 다음 칸에 블록이 있으면 어떤 함수가 호출되는가?
8. 산소 블록을 만났을 때 BFS 상태는 어떻게 바뀌는가?
9. UIActor가 게임 상태를 직접 변경하지 않는 이유는?
10. 현재 성능 개선의 첫 후보가 `GetBlockAt()`인 이유는?

