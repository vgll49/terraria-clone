#include "assetManager.h"

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

Texture2D loadPackedTexture(
    const fs::path& packDirectory,
    const fs::path& fileName,
    const fs::path& defaultPath)
{
    
    const fs::path packedPath = fs::path("../") / packDirectory / fileName;
    const std::string packedPathString = packedPath.string();

    if (FileExists(packedPathString.c_str()))
        return LoadTexture(packedPathString.c_str());

        std::cout << "Working directory: " << fs::current_path() << '\n';
    std::cout << "Pack directory: " << fs::absolute(packDirectory) << '\n';
    std::cout << "Packed texture: " << fs::absolute(packedPath) << '\n';

    // std::string_view here because raylib needs null terminated strings (C-style string)
    const std::string defaultPathString = defaultPath.string();
    return LoadTexture(defaultPathString.c_str());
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
    zombie = LoadTexture(RESOURCES_PATH "zombie.png");
}

void AssetManager::unloadAll()
{
    unloadTexture(textures);
    unloadTexture(frame);
    unloadTexture(tree_textures);
    unloadTexture(player);
    unloadTexture(slime);
    unloadTexture(zombie);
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
    zombie = loadPackedTexture(packDirectory, "zombie.png", RESOURCES_PATH "zombie.png");
}
