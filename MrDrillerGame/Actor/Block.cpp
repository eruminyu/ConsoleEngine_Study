#include "Block.h"


using namespace Craft;

Block::Block(const Craft::Vector2& position)
	: Actor("#", position, Color::Red)
{
	//Craft::Vector2 position = (30, 10);
}
