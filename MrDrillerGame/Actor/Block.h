#pragma once
#include <Actor/Actor.h>

class Block : public Craft::Actor

{
	TYPE_DECLARATIONS(Block, Actor)

public:
	Block(const Craft::Vector2& position);

private:

};

