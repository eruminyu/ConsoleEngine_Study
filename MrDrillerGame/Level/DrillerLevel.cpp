#include "DrillerLevel.h"
#include <Actor/Player.h>
#include <Actor/Block.h>
#include <Game/GameSetting.h>

#include <Render/Renderer.h>
#include <Math/Vector2.h>
#include <Math/Color.h>
#include<string>

using namespace Craft;

void DrillerLevel::OnInitialized()
{

	Level::OnInitialized();
	SpawnActor<Player>();
	SpawnActor<Block>(Vector2(25, 10));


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

void DrillerLevel::IsBlockAs()
{
}




