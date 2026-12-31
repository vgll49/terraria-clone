#pragma once
#include <raylib.h>
#include <string>

struct AssetManager 
{   

    Texture2D textures = {};
    Texture2D frame =  {};
    Texture2D tree_textures = {};
    Texture2D player = {};
    Texture2D slime = {};
    Texture2D zombie = {};
    Texture2D items = {};

    void loadAllDefaultTextures();

    void unloadAll();

    void loadTexturePack(std::string name, std::string path);
};
