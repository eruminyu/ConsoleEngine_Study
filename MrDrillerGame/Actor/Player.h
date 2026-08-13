#pragma once

#include <Actor/Actor.h>
#include <Utils/Timer.h>

class Player : public Craft::Actor
{
	TYPE_DECLARATIONS(Player, Actor)


public:
	Player();



private:
	virtual void Tick(float deltaTime) override;
	Timer fallTimer{ 0.2f };

	Craft::Vector2 playerLook{ 1, 0 };



};

