#pragma once 

#include <raylib.h>
#include <cstdint>
#include <physics.h>

Rectangle getTextureAtlas(int x, int y, int cellSizePixelsX, int cellSizePixelsY);
std::uint64_t hashCoordinates(int x, int y);
Rectangle getRectangleForEntity(Transform2D transform, float textureW, float textureH);
