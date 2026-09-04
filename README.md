# Mr. Driller-C

Windows 콘솔에서 동작하는 C++20 드릴 액션 게임입니다. 자체 제작한 `CraftEngine` 위에서 레벨 상태 전환, 블록 연결·낙하, 산소와 점수, 카메라 스크롤, 자동 플레이 경로 탐색을 구현했습니다.

## 조작법

| 키 | 동작 |
|---|---|
| 방향키 | 이동 또는 드릴 방향 전환 |
| `Z` | 바라보는 방향의 블록 파괴 / 메뉴 선택 |
| `Space` | 자동 플레이 켜기·끄기 |
| `Esc` | 일시정지 |
| `Enter` 또는 `Esc` | 일시정지 해제 |
| `R` | 재시작 |
| `Q` | 일시정지 화면에서 메인 메뉴로 이동 |

## 프로젝트 구성

- `CraftEngine/`: 입력, 레벨, 액터, 충돌, 콘솔 렌더링을 담당하는 DLL 엔진
- `MrDrillerGame/`: 게임 상태, 플레이어, 블록, UI와 핵심 게임 규칙
- `Config/`: 콘솔 크기와 프레임 속도 설정

## 빌드

Visual Studio의 C++ 데스크톱 개발 도구와 Windows SDK가 필요합니다.

1. `ConsoleGameProject.slnx`를 엽니다.
2. `x64`와 `Debug` 또는 `Release` 구성을 선택합니다.
3. 솔루션을 빌드합니다.

Release 실행 파일은 `Bin/x64/Release/MrDrillerGame/`에 생성됩니다. `CraftEngine.dll`과 `Config/Setting.txt`도 같은 실행 폴더 아래에 자동으로 복사됩니다.

## 릴리즈

GitHub Releases에는 `Releases/MrDrillerGame-Windows-x64.zip` 파일을 업로드하면 됩니다. ZIP을 압축 해제한 뒤 `MrDrillerGame.exe`를 실행하세요.
