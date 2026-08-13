#pragma once
#include <Actor/Actor.h>
#include <Utils/Timer.h>




class Block : public Craft::Actor

{
	TYPE_DECLARATIONS(Block, Actor)

public:
	enum class SetColor
	{
		Red, 
		Blue, 
		Green, 
		Yellow, 
		Count
	};

	Block(const Craft::Vector2& position, SetColor color);

public:
	SetColor GetColor() const
	{
		return color;
	}
	


private:
	virtual void Tick(float deltaTime) override;

	static Craft::Color ChangeColor(SetColor color);

	
	Timer fallTimer { 0.2f };

	SetColor color;




};

