#pragma once
#include <cstdint>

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
		switch (type)
		{
			case air:
			case leaves:
			case platform:
			case workBench:
			case painting:
			case sappling:
			case door:
			case jar:
			case table:
			case wordrobe:
			case bookShelf:
			case icePlatform:
			case iceTable:
			case iceWordrobe:
			case iceBookShelf:
			case sandPlatform:
			case sandTable:
			case sandWordrobe:
			case sandBookShelf:
			case bonePlatform:
			case boneBench:
			case boneWordrobe:
			case boneBookShelf:
			case woodLog:
			case dirtWall:
			case stoneWall:
			case woodWall:
			case sandStoneWall:
			case brickWall:
			case glassWall:
			case copperBlockWall:
			case silverBlockWall:
			case goldBlockWall:
			case snowWall:
			case sandWall:
			case stoneBricksWall:
			case rubyBlockWall:
			case heroglyphWall:
			case blueRubyWall:
			case plankedWall:
			case snowBrickWall:
			case boneBrickWall:
			case pearlstoneWall:
			case mithrilWall:
			case cherryLeavesWall:
				return false;
			default:
				return true;
		}

		return false;
	} 
};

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
