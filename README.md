# terraria-clone

Toy project to learn low level gamedev fundamentals with C++ and raylib. 

## Current state:

Currently working on worldgen and predefined structures. Recently added the collision system. 

![progress_three](resources/progress_three.png)

![progress_two](resources/progress_two.png)

Older Screenshots, kept to see the Progression: 
![current_ingame](resources/current_ingame.png)

### Planned enhancements / ideas after base implementation

Current TODOS:
- [ ] refactor worldgen
- [ ] player to block ratio (i dont like 2 to 1, smaller)
- [ ] biome
- [ ] ores
- [ ] some more structures


Later:
- [ ] Currently map initialization is not using the block variations
- [ ] Player can decide which block variation to place
- [ ] More Biomes
- [ ] Better World Generation
- [ ] Structure System for Biomes (like Desert -> Cactus, Snow -> Snowytree etc.)
- [ ] Character Creation
- [ ] Implement a basic fragment shader for underground lighting
- [ ] Performance profiling with some tool 

Performance etc.
- [ ] only one rng device for the whole game (expensive creation)
- [ ] make seed usage consistent and get rid of under seeding. (Seed 64 bytes)


Docs I used: 
https://pthom.github.io/imgui_explorer/?lib=imgui

Some more assets: 
https://blacis.itch.io/pixel-monsters-mega-pack
https://blacis.itch.io/pixel-weapons-mega-pack





