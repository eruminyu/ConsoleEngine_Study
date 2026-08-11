#pragma once

// 플레이 영역 너비
constexpr int playAreaWidth = 30;
// UI 영역 너비
constexpr int uiAreaWidth = 20;
// 플레이/UI 구분선
constexpr int dividerX = playAreaWidth + 1;

// 전체 화면 너비
constexpr int screenWidth = playAreaWidth + uiAreaWidth + 3;
// 전체 화면 높이
constexpr int screenHeight = 30;
// 오른쪽 경계선
constexpr int uiRightBorder = screenWidth - 1;

// 플레이어 오른쪽 경계
constexpr int playAreaRightBorder = playAreaWidth + 1;
// 플레이어 왼쪽 경계
constexpr int playAreaLeftBorder = 0;
// 플레이어 위쪽 경계
constexpr int playAreaUpBorder = 0;
// 플레이어 아래쪽 경계
constexpr int playAreaDownBorder = screenHeight - 1;