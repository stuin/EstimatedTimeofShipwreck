#pragma once

//#include "Skyrmion/input/MovementEnums.h"
#include "Skyrmion/tiling/GridMaker.h"
#include "Skyrmion/core/Color.h"

#define LAYER_FOREACH(E) \
    E(WATER1) \
    E(WATER2) \
    E(WATER3) \
    E(BEACH) \
    E(DOCKS) \
    E(DOCKARROW) \
    E(SHIP) \
    E(MINIMAP) \
    E(MAP) \
    E(MAPGROUPS) \
    E(MAPPATHS) \
    E(MAPDOCKS) \
    E(MAPSHIP) \
    E(EDITOR) \
	E(TOUCHSCREENINPUT) \

NAMED_ENUM(LAYER);

#define TEXTURE_FOREACH(E, F) \
	E(TEXTURE_INVALID) \
	F(TEXTURE_SHIP, "res/ship.png") \
	F(TEXTURE_ARROW, "res/arrow.png") \
	F(TEXTURE_BEACH, "res/beachTiles.png") \
	F(SHADER_WAVE2, "res/shaders/glsl%i/wave.fs") \
	F(SHADER_WAVE3, "res/shaders/glsl%i/wave.fs") \
	F(SHADER_PAN, "res/shaders/glsl%i/pan.fs") \
	E(BUFFER_MINIMAP) \
	E(UNIFORM_WAVE2_SECONDS) \
	E(UNIFORM_WAVE2_OFFSET) \
	E(UNIFORM_WAVE2_SIZE) \
	E(UNIFORM_WAVE3_SECONDS) \
	E(UNIFORM_WAVE3_OFFSET) \
	E(UNIFORM_WAVE3_SIZE) \

FILE_ENUM(TEXTURE);

static const std::map<int, int> perlinIndex = {
	{0, -1},
	{1, -1},
	{2, 3},
	{3, 1},
	{4, 0},
	{5, 2},
	{6, 4}
};

static const std::map<int, int> collisionIndex = {
	{-1, 0},
	{0, 1},
	{1, 1},
	{2, 1},
	{3, 1},
	{4, 0},
	{5, 1},
	{6, 1},
	{7, 1}
};

static const std::map<int, skColor> minimapIndex = {
	{-1, skColor(0, 107, 150)},
	{0, skColor(255, 255, 174)},
	{1, skColor(0, 255, 47)},
	{2, skColor(38, 121, 0)},
	{3, skColor(123, 123, 123)},
	{4, skColor(119, 68, 27)}
};

static const std::map<int, skColor> randomIndex = {
	{0, COLOR_EMPTY},
	{1, COLOR_BLACK}
};

static const std::map<int, skColor> randomIndex2 = {
	{0, COLOR_EMPTY},
	{1, COLOR_EMPTY},
	{2, COLOR_RED}
};

static const Vector2i tileSize = Vector2i(24,24);

Node *initializePlayer(Indexer *waterIndexer, Vector2i centerDock);
void setupDocks(Indexer *_waterIndexer, Indexer *_pathDisplay, int count);
void spawnDock(Vector2i pos, bool center);