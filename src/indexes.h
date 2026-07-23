#pragma once

//#include "Skyrmion/input/MovementEnums.h"
#include "Skyrmion/tiling/GridMaker.h"

#define LAYER_FOREACH(E) \
    E(GROUND) \
    E(WATER) \
    E(WATER2) \
    E(WATER3) \
    E(SHIP) \
    E(EDITOR) \
	E(TOUCHSCREENINPUT) \

NAMED_ENUM(LAYER);

#define TEXTURE_FOREACH(E, F) \
	E(TEXTURE_INVALID) \
	F(TEXTURE_PLAYER, "res/player.png") \
	F(TEXTURE_WATER, "res/waterTiles.png") \
	F(SHADER_WAVE2, "res/shaders/glsl%i/wave.fs") \
	F(SHADER_WAVE3, "res/shaders/glsl%i/wave.fs") \
	E(UNIFORM_WAVE2_SECONDS) \
	E(UNIFORM_WAVE3_SECONDS) \
	E(BUFFER_WAVE2) \
	E(BUFFER_WAVE3) \

FILE_ENUM(TEXTURE);

static const std::map<int, int> collisionIndex = {
	{-1, 0},
	{0, 0},
	{1, 0},
	{2, 0},
	{3, 0},
	{4, 0},
	{5, 1},
	{6, 1},
	{7, 1}
};

//void initializePlayer(Indexer *collisionMap);