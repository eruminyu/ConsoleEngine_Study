#pragma once
#include <Actor/Actor.h>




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
		Dust,
		Oxygen,
		Count
	};

	bool IsColorBlock() const
	{
		return color == SetColor::Red
			|| color == SetColor::Blue
			|| color == SetColor::Green
			|| color == SetColor::Yellow;
	}

	Block(const Craft::Vector2& position, SetColor color);
	virtual void Draw() override;

public:
	SetColor GetColor() const
	{
		return color;
	}
	


private:
	virtual void Tick(float deltaTime) override;

	static Craft::Color ChangeColor(SetColor color);

	
	SetColor color;




};

