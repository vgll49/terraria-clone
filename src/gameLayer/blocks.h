#pragma once
#include <cstdint>

bool isCollidable(int type);

struct Block 
{
    enum
	{
		air = 0,
		dirt,
		grassBlock,
		stone,
		grass,
		sand,
		sandRuby,
		sandStone,
		woodPlank,
		stoneBricks,
		clay,
		woodLog,
		leaves,
		copper,
		iron,
		gold,
		copperBlock,
		ironBlock,
		goldBlock,
		bricks,
		snow,
		ice,
		rubyBlock,
		platform,
		workBench,
		glass,
		furnace,
		painting,
		sappling,
		snowBlueRuby,
		blueRubyBlock,
		door,
		jar,
		table,
		wordrobe,
		bookShelf,
		snowBricks,
		iceTable,
		iceWordrobe,
		iceBookShelf,
		icePlatform,
		sandTable,
		sandWordrobe,
		sandBookShelf,
		sandPlatform,
		woodenChest,
		iceChest,
		sandChest,
		boneChest,
		boneBricks,
		boneBench,
		boneWordrobe,
		boneBookShelf,
		bonePlatform,
		pearlstone,
		mithril,
		cherryLeaves,
		dirtWall,
		stoneWall, 
		woodWall,
		sandStoneWall,
		brickWall, 
		glassWall,  
		copperBlockWall, 
		silverBlockWall, 
		goldBlockWall, 
		snowWall, 
		sandWall, 
		stoneBricksWall, 
		rubyBlockWall, 
		heroglyphWall, 
		blueRubyWall, 
		plankedWall, 
		snowBrickWall, 
		boneBrickWall,
		pearlstoneWall,
		mithrilWall,
		cherryLeavesWall,

		BLOCKS_COUNT,

	};

    std::uint16_t type = 0;

	// TODO: use this later to let player also decide what kind of variation to place
	std::uint16_t variation = 0; // this may behave like a char, switch to int? 


	void sanitize()
	{
		if(type >= BLOCKS_COUNT)
		{
			type = 0;
		}
	}

	bool isCollidable() const
	{
		return ::isCollidable(type);
	} 
};

inline bool isCollidable(int type) 
{
	switch (type)
	{
		case Block::air:
		case Block::leaves:
		case Block::platform:
		case Block::workBench:
		case Block::painting:
		case Block::sappling:
		case Block::door:
		case Block::jar:
		case Block::table:
		case Block::wordrobe:
		case Block::bookShelf:
		case Block::icePlatform:
		case Block::iceTable:
		case Block::iceWordrobe:
		case Block::iceBookShelf:
		case Block::sandPlatform:
		case Block::sandTable:
		case Block::sandWordrobe:
		case Block::sandBookShelf:
		case Block::bonePlatform:
		case Block::boneBench:
		case Block::boneWordrobe:
		case Block::boneBookShelf:
		case Block::woodLog:
		case Block::dirtWall:
		case Block::stoneWall:
		case Block::woodWall:
		case Block::sandStoneWall:
		case Block::brickWall:
		case Block::glassWall:
		case Block::copperBlockWall:
		case Block::silverBlockWall:
		case Block::goldBlockWall:
		case Block::snowWall:
		case Block::sandWall:
		case Block::stoneBricksWall:
		case Block::rubyBlockWall:
		case Block::heroglyphWall:
		case Block::blueRubyWall:
		case Block::plankedWall:
		case Block::snowBrickWall:
		case Block::boneBrickWall:
		case Block::pearlstoneWall:
		case Block::mithrilWall:
		case Block::cherryLeavesWall:
			return false;
		default:
			return true;
	}

	return false;
} 

constexpr bool isWallBlock(std::uint16_t type)
{
    switch (type)
    {
        case Block::dirtWall:
        case Block::stoneWall:
        case Block::woodWall:
        case Block::sandStoneWall:
        case Block::brickWall:
        case Block::glassWall:
        case Block::copperBlockWall:
        case Block::silverBlockWall:
        case Block::goldBlockWall:
        case Block::snowWall:
        case Block::sandWall:
        case Block::stoneBricksWall:
        case Block::rubyBlockWall:
        case Block::heroglyphWall:
        case Block::blueRubyWall:
        case Block::plankedWall:
        case Block::snowBrickWall:
        case Block::boneBrickWall:
        case Block::pearlstoneWall:
        case Block::mithrilWall:
        case Block::cherryLeavesWall:
            return true;

        default:
            return false;
    }
}
