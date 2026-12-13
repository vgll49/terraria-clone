#include "assetManager.h"

void AssetManager::loadAll()
{
    dirt = LoadTexture(RESOURCES_PATH "dirt.png");
    textures = LoadTexture(RESOURCES_PATH "textures.png");
    frame = LoadTexture(RESOURCES_PATH "frame.png");
    tree_textures = LoadTexture(RESOURCES_PATH "treetextures.png");
    backgroundTextures = LoadTexture(RESOURCES_PATH "texturesWithBackgroundVersion.png");
    player = LoadTexture(RESOURCES_PATH "player.png");
    slime = LoadTexture(RESOURCES_PATH "slime.png");
}
