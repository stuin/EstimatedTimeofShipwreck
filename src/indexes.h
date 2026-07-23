#pragma once

//#include "Skyrmion/input/MovementEnums.h"
#include "Skyrmion/tiling/GridMaker.h"

#define LAYER_FOREACH(E) \
    E(WATER1) \
    E(WATER2) \
    E(WATER3) \
    E(GROUND) \
    E(SHIP) \
    E(EDITOR) \
	E(TOUCHSCREENINPUT) \

NAMED_ENUM(LAYER);

#define TEXTURE_FOREACH(E, F) \
	E(TEXTURE_INVALID) \
	F(TEXTURE_SHIP, "res/ship.png") \
	F(TEXTURE_WATER, "res/waterTiles.png") \
	F(SHADER_WAVE2, "res/shaders/glsl%i/wave.fs") \
	F(SHADER_WAVE3, "res/shaders/glsl%i/wave.fs") \
	F(SHADER_PAN, "res/shaders/glsl%i/pan.fs") \
	E(BUFFER_WAVE2) \
	E(BUFFER_WAVE3) \
	E(UNIFORM_WAVE2_SECONDS) \
	E(UNIFORM_WAVE2_OFFSET) \
	E(UNIFORM_WAVE3_SECONDS) \
	E(UNIFORM_WAVE3_OFFSET) \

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

void initializePlayer(Indexer *collisionMap);