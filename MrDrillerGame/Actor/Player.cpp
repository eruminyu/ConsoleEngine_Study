#include "Player.h"
#include <Input/Input.h>
#include <Game/GameSetting.h>
#include <Level/DrillerLevel.h>
#include "../Actor/Block.h"
#include <Render/Renderer.h>


using namespace Craft;


Player::Player()
    : Actor("@@@", Vector2::Zero, Color::Purple)
{
	int x = gridWidth / 2;
	int y = 2;

    SetPosition(Vector2(x, y));
	
}

void Player::Draw()
{
	std::shared_ptr<DrillerLevel> level = Cast<DrillerLevel>(GetOwner());
	if (!level || !level->IsWorldPositionVisible(GetPosition()))
	{
		return;
	}

	const Vector2 screenPosition = level->WorldToScreen(GetPosition());
	std::string sprite[cellHeight] =
	{
		" O ",
		"/|\\",
		"/ \\"
	};

	if (playerLook.x < 0)
	{
		sprite[1] = "<| ";
	}
	else if (playerLook.x > 0)
	{
		sprite[1] = " |>";
	}
	else if (playerLook.y > 0)
	{
		sprite[2] = " V ";
	}
	else if (playerLook.y < 0)
	{
		sprite[0] = " ^ ";
	}

	for (int row = 0; row < cellHeight; ++row)
	{
		Renderer::Get().Submit(
			sprite[row],
			Vector2(screenPosition.x, screenPosition.y + row),
			Color::Purple,
			20);
	}
}



void Player::Tick(float deltaTime)
{
    super::Tick(deltaTime);
	std::shared_ptr<DrillerLevel> level = Cast<DrillerLevel>(GetOwner());
	if (!level || !level->IsPlaying() || level->IsAutoMode())
	{
		return;
	}

	fallTimer.Tick(deltaTime);


	if (fallTimer.IsTimeOut())
	{
		Vector2 fallPosition = GetPosition();
		fallPosition.y += 1;
		

		bool canFall = fallPosition.y < worldHeight &&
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
		std::shared_ptr<Block> targetBlock = level->GetBlockAt(destroyPosition);

		std::vector<std::shared_ptr<Block>> connectedBlocks =
			level->FindConnectedBlocks(destroyPosition);
		if (!connectedBlocks.empty())
		{
			if (targetBlock->GetColor() == Block::SetColor::Dust)
			{
				level->ConsumeOxygen(20.0f);
			}
			else if (targetBlock->GetColor() == Block::SetColor::Oxygen)
			{
				level->RestoreOxygen();
			}
			else
			{
				level->ConsumeOxygen(3.0f);
			}
			level->AddScore(static_cast<int>(connectedBlocks.size()) * 10);
		}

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
	if (Input::Get().GetKeyDown(VK_UP))
	{
		playerLook = Vector2(0, -1);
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
		newPosition.x >= 0 &&
		newPosition.x < gridWidth &&
		newPosition.y >= 0 &&
		newPosition.y < worldHeight;

	if (isInside)
	{
		SetPosition(newPosition);
	}


	



	



	
	
}


