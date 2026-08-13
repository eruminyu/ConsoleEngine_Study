#include "DrillerLevel.h"
#include <Actor/Player.h>
//#include <Actor/Block.h>
#include "../Actor/Block.h"
#include <Game/GameSetting.h>
#include <Util/Util.h>

#include <Render/Renderer.h>
#include <Math/Vector2.h>
#include <Math/Color.h>
#include<string>

using namespace Craft;

void DrillerLevel::OnInitialized()
{

	Level::OnInitialized();
	Util::SetRandomSeed();

	

	const int playHeight = playAreaDownBorder - playAreaUpBorder - 1;
	const int fillHeight = static_cast<int>(playHeight * 0.6f);
	const int startY = playAreaDownBorder - fillHeight;

	for (int y = startY; y < playAreaDownBorder; ++y)
	{
		for (int x = playAreaLeftBorder + 1; x < playAreaRightBorder; ++x)
		{
			int randomNumber = Util::RandomRange(0, static_cast<int>(Block::SetColor::Count) - 1);
			Block::SetColor randomColor = static_cast<Block::SetColor>(randomNumber);
			SpawnActor<Block>(Vector2(x, y), randomColor);
		}
	}
	// QuitGame용 단일 블록
	SpawnActor<Block>(
		Vector2(25, 3),
		Block::SetColor::Red
	);
	SpawnActor<Player>();
	//SpawnActor<Block>(Vector2(24, 7));
	//SpawnActor<Block>(Vector2(20, 10));
	//SpawnActor<Block>(Vector2(25, 6));
	//SpawnActor<Block>(Vector2(20, 5));


	//SpawnActor<Block>(Vector2(26, 10), randomColor);
	//SpawnActor<Block>(Vector2(27, 10), Block::SetColor::Green);
	//SpawnActor<Block>(Vector2(28, 10), Block::SetColor::Yellow);
	//SpawnActor<Block>(Vector2(29, 10), Block::SetColor::Red);
	//
	//SpawnActor<Block>(Vector2(26, 12), Block::SetColor::Blue);
	//SpawnActor<Block>(Vector2(27, 12), Block::SetColor::Green);
	//SpawnActor<Block>(Vector2(28, 12), Block::SetColor::Yellow);
	//SpawnActor<Block>(Vector2(29, 12), Block::SetColor::Red);


}







void DrillerLevel::Draw()
{
	Level::Draw();



	// 가로선 문자열 정의
	const std::string horizontalLine = "+"
		+ std::string(playAreaWidth, '-')
		+ "+"
		+ std::string(uiAreaWidth, '-')
		+ "+";

	Renderer::Get().Submit(
		horizontalLine,
		Vector2(0, 0),
		Color::White
	);
	Renderer::Get().Submit(
		horizontalLine,
		Vector2(0, screenHeight - 1),
		Color::White
	);

	for (int y = 1; y < screenHeight - 1; ++y)
	{
		Renderer::Get().Submit("|", Vector2(0, y), Color::White);
		Renderer::Get().Submit("|", Vector2(dividerX, y), Color::White);
		Renderer::Get().Submit("|", Vector2(uiRightBorder, y), Color::White);
	}


	

}

bool DrillerLevel::HasBlockAt(const Craft::Vector2& position) const
{
	for (const auto& actor : actorList)
	{
		if (!actor->IsTypeOf<Block>())
		{
			continue;
		}

		if (actor->GetPosition() == position)
		{
			return true;
		}

	}
	return false;
}

bool DrillerLevel::IsPlayerAt(const Craft::Vector2& position) const
{
	for (const auto& actor : actorList)
	{
		if (!actor->IsTypeOf<Player>())
		{
			continue;
		}

		if (actor->GetPosition() == position)
		{
			return true;
		}
	}

	return false;
}

std::shared_ptr<Block> DrillerLevel::GetBlockAt(const Craft::Vector2& position) const
{
	for (const auto& actor : actorList)
	{
		if (!actor->IsTypeOf<Block>())
		{
			continue;
		}

		if (actor->GetPosition() == position)
		{
			return Cast<Block>(actor);
		}
	}
	return nullptr;
}

std::vector<std::shared_ptr<Block>>
DrillerLevel::FindConnectedBlocks(const Craft::Vector2& startPosition) const
{
	std::vector<std::shared_ptr<Block>> connectedBlocks;

	std::shared_ptr<Block> startBlock = GetBlockAt(startPosition);

	if (!startBlock)
	{
		return connectedBlocks;
	}

	connectedBlocks.push_back(startBlock);

	for (size_t index = 0; index < connectedBlocks.size(); ++index)
	{
		std::shared_ptr<Block> currentBlock = connectedBlocks[index];

		Craft::Vector2 currentPosition = currentBlock->GetPosition();

		Craft::Vector2 neighborPositions[4] =
		{
			Craft::Vector2(currentPosition.x, currentPosition.y - 1),
			Craft::Vector2(currentPosition.x, currentPosition.y + 1),
			Craft::Vector2(currentPosition.x - 1, currentPosition.y),
			Craft::Vector2(currentPosition.x + 1, currentPosition.y),
		};

		for (const Craft::Vector2& neighborPosition : neighborPositions)
		{
			std::shared_ptr<Block> neighborBlock = GetBlockAt(neighborPosition);

			if (!neighborBlock)
			{
				continue;
			}

			if (neighborBlock->GetColor() != startBlock->GetColor())
			{
				continue;
			}

			bool alreadyFound =
				std::find(
					connectedBlocks.begin(),
					connectedBlocks.end(),
					neighborBlock) != connectedBlocks.end();

			if (alreadyFound)
			{
				continue;
			}

			connectedBlocks.push_back(neighborBlock);

		}

		
	}


	return connectedBlocks;
}






