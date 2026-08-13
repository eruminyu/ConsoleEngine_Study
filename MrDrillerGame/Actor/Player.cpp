#include "Player.h"
#include <Input/Input.h>
#include <Game/GameSetting.h>
#include <Level/DrillerLevel.h>
#include "../Actor/Block.h"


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
	std::shared_ptr<DrillerLevel> level = Cast<DrillerLevel>(GetOwner());

	fallTimer.Tick(deltaTime);


	if (fallTimer.IsTimeOut())
	{
		Vector2 fallPosition = GetPosition();
		fallPosition.y += 1;
		

		bool canFall = fallPosition.y < playAreaDownBorder &&
			!level->HasBlockAt(fallPosition);

		if (canFall)
		{
			SetPosition(fallPosition);
		}

		fallTimer.Reset();

	}


	Vector2 newPosition = GetPosition();

	if (Input::Get().GetKeyDown('Z'))
	{
		Vector2 destroyPosition = GetPosition();
		destroyPosition.x += playerLook.x;
		destroyPosition.y += playerLook.y;

		std::vector<std::shared_ptr<Block>> connectedBlocks =
			level->FindConnectedBlocks(destroyPosition);

		for (const std::shared_ptr<Block>& block : connectedBlocks)
		{
			block->Destroy();
		}
	}

	if (Input::Get().GetKeyDown(VK_RIGHT))
	{
		Vector2 inputDirection(1, 0);

		Vector2 movePosition = GetPosition();
		movePosition.x += 1;

		bool hasBlockInFront =
			level->HasBlockAt(movePosition);

		if (!hasBlockInFront)
		{
			playerLook = inputDirection;
			newPosition = movePosition;
		}
		else if (playerLook != inputDirection)
		{
			playerLook = inputDirection;
		}
		else
		{
			Vector2 blockUp = movePosition;
			blockUp.y -= 1;

			bool canBlockUp =
				blockUp.y > playAreaUpBorder &&
				!level->HasBlockAt(blockUp);

			if (canBlockUp)
			{
				newPosition = blockUp;
			}
		}
	}

	if (Input::Get().GetKeyDown(VK_LEFT))
	{
		Vector2 inputDirection(-1, 0);

		Vector2 movePosition = GetPosition();
		movePosition.x -= 1;

		bool hasBlockInFront =
			level->HasBlockAt(movePosition);

		if (!hasBlockInFront)
		{
			playerLook = inputDirection;
			newPosition = movePosition;
		}
		else if (playerLook != inputDirection)
		{
			playerLook = inputDirection;
		}
		else
		{
			Vector2 blockUp = movePosition;
			blockUp.y -= 1;

			bool canBlockUp =
				blockUp.y > playAreaUpBorder &&
				!level->HasBlockAt(blockUp);

			if (canBlockUp)
			{
				newPosition = blockUp;
			}
		}
	}

	if (Input::Get().GetKeyDown(VK_DOWN))
	{
		playerLook = Vector2(0, 1);
	}
	//if (Input::Get().GetKeyDown(VK_UP))
	//{
	//	newPosition.y -= 1;
	//
	//	if (level->HasBlockAt(newPosition))
	//	{
	//		return;
	//	}
	//}
	//if (Input::Get().GetKeyDown(VK_DOWN))
	//{
	//	newPosition.y += 1;
	//
	//	if (level->HasBlockAt(newPosition))
	//	{
	//		return;
	//	}
	//}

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


