#pragma once
#include <Level/Level.h>





class DrillerLevel : public Craft::Level
{

public:
	virtual void OnInitialized() override;
	virtual void Draw() override;
	//virtual void Tick()	override;
	
	bool HasBlockAt(const Craft::Vector2& position) const;
	void IsBlockAs();
};


