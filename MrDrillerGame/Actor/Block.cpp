#include "Block.h"
#include <Level/DrillerLevel.h>
#include <Game/GameSetting.h>

using namespace Craft;

Block::Block(const Craft::Vector2& position, SetColor color)
	: Actor("#", position, ChangeColor(color)), color(color)
{
	//Craft::Vector2 position = (30, 10);
}

Craft::Color Block::ChangeColor(SetColor color)
{
	switch (color)
	{
	case SetColor::Red:
		return Craft::Color::Red;

	case SetColor::Blue:
		return Craft::Color::Blue;

	case SetColor::Green:
		return Craft::Color::Green;

	case SetColor::Yellow:
		return Craft::Color::Yellow;

	default:
		return Craft::Color::White;
	}
}


void Block::Tick(float deltaTime)
{
	super::Tick(deltaTime);
	std::shared_ptr<DrillerLevel> level = Cast<DrillerLevel>(GetOwner());

	fallTimer.Tick(deltaTime);

	if (fallTimer.IsTimeOut())
	{
		Vector2 fallPosition = GetPosition();
		fallPosition.y += 1;

		bool canFall = fallPosition.y < playAreaDownBorder && !level->HasBlockAt(fallPosition);
		
		if (canFall)
		{
			SetPosition(fallPosition);
		}
		fallTimer.Reset();
		
	}

	Vector2 newlPosition = GetPosition();

	bool isInside =
		newlPosition.x > playAreaLeftBorder &&
		newlPosition.x < playAreaRightBorder &&
		newlPosition.y > playAreaUpBorder &&
		newlPosition.y < playAreaDownBorder;

	if (isInside)
	{
		SetPosition(newlPosition);
	}

	if (level->IsPlayerAt(newlPosition))
	{
		QuitGame();
	}


	


}

