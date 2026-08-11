#pragma once

#include <Actor/Actor.h>

class Player : public Craft::Actor
{
	TYPE_DECLARATIONS(Player, Actor)


public:
	Player();

private:
	virtual void Tick(float deltaTime) override;
	//virtual void OnCollision(const std::shared_ptr<Actor>& other) override;
};

