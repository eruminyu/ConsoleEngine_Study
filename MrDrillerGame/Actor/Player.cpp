#include "Player.h"
#include <Input/Input.h>
#include <Game/GameSetting.h>


using namespace Craft;


Player::Player()
    : Actor("@", Vector2::Zero, Color::Purple)
{
	int x = 25;
	int y = 7;

    SetPosition(Vector2(x, y));
	
}

void Player::Tick(float deltaTime)
{
    super::Tick(deltaTime);

	Vector2 newPosition = GetPosition();
	
	if (Input::Get().GetKeyDown(VK_RIGHT))
	{
		newPosition.x += 1;
	}
	
	if (Input::Get().GetKeyDown(VK_LEFT))
	{
		newPosition.x -= 1;
	}
	if (Input::Get().GetKeyDown(VK_UP))
	{
		newPosition.y -= 1;
	}
	if (Input::Get().GetKeyDown(VK_DOWN))
	{
		newPosition.y += 1;
	}

	// 경계를 벗어났는지 체크
	bool isInside =
		newPosition.x > playAreaLeftBorder &&
		newPosition.x < playAreaRightBorder &&
		newPosition.y > playAreaUpBorder &&
		newPosition.y < playAreaDownBorder;

	if (isInside)
	{
		SetPosition(newPosition);
	}
}


