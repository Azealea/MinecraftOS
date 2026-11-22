#pragma once

#include "camera.h"
#include "voxel/block/block.h"

enum GameMode
{
    GAMEMODE_NOCLIP,
    GAMEMODE_CLIP,
    GAMEMODE_COUNT,
};

typedef struct
{
    Camera cam;
    enum BlockType chosenBlock;
    enum GameMode mode;
} Player;

Player player_init(VEC3(i32) pos);
