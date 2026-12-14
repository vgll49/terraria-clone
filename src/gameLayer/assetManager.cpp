#include "assetManager.h"

#include <filesystem>
#include <iostream>

Texture2D loadPackedTexture(const std::filesystem::path& packDirectory,
                           const char* fileName,
                           const char* defaultPath)
{
    const std::string packedPath = (packDirectory / fileName).string();

    return LoadTexture(FileExists(packedPath.c_str()) ? packedPath.c_str() : defaultPath);
}

void unloadTexture(Texture2D& texture)
{
    if (texture.id != 0)
    {
        UnloadTexture(texture);
        texture = {};
    }
}


void AssetManager::loadAllDefaultTextures()
{
    unloadAll();
    textures = LoadTexture(RESOURCES_PATH "textures.png");
    frame = LoadTexture(RESOURCES_PATH "frame.png");
    tree_textures = LoadTexture(RESOURCES_PATH "treetextures.png");
    player = LoadTexture(RESOURCES_PATH "player.png");
    slime = LoadTexture(RESOURCES_PATH "slime.png");
}

void AssetManager::unloadAll()
{
    unloadTexture(textures);
    unloadTexture(frame);
    unloadTexture(tree_textures);
    unloadTexture(player);
    unloadTexture(slime);
}

void AssetManager::loadTexturePack(std::string name, std::string path)
{
    unloadAll();
    const std::filesystem::path packDirectory = std::filesystem::path(path) / name;

    textures = loadPackedTexture(packDirectory, "textures.png", RESOURCES_PATH "textures.png");
    frame = loadPackedTexture(packDirectory, "frame.png", RESOURCES_PATH "frame.png");
    tree_textures = loadPackedTexture(packDirectory, "treetextures.png", RESOURCES_PATH "treetextures.png");
    player = loadPackedTexture(packDirectory, "player.png", RESOURCES_PATH "player.png");
    slime = loadPackedTexture(packDirectory, "slime.png", RESOURCES_PATH "slime.png");
}
