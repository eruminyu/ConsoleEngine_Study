#pragma once
#include <Level/Level.h>
//#include <Actor/Block.h>
#include <memory>
#include <vector>
#include <algorithm>

class Block;



class DrillerLevel : public Craft::Level
{

public:
	virtual void OnInitialized() override;
	virtual void Draw() override;
	
	bool HasBlockAt(const Craft::Vector2& position) const;
	bool IsPlayerAt(const Craft::Vector2& position) const;

	std::shared_ptr<Block> GetBlockAt(const Craft::Vector2& position) const;
	std::vector<std::shared_ptr<Block>> FindConnectedBlocks(
		const Craft::Vector2& startPosition) const;




};


