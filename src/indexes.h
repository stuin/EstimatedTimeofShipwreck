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
    E(TIMERS) \
    E(MAP) \
    E(MAPGROUPS) \
    E(MAPPATHS) \
    E(MAPDOCKS) \
    E(EDITOR) \
	E(TOUCHSCREENINPUT) \

NAMED_ENUM(LAYER);

#define TEXTURE_FOREACH(E, F) \
	E(TEXTURE_INVALID) \
	F(TEXTURE_SHIP, "res/ship.png") \
	F(TEXTURE_ARROW, "res/arrow.png") \
	F(TEXTURE_BEACH, "res/beachTiles.png") \
	F(FONT_RIDGE, "res/BlueRidge.otf") \
	F(SHADER_WAVE2, "res/shaders/glsl%i/wave.fs") \
	F(SHADER_WAVE3, "res/shaders/glsl%i/wave.fs") \
	E(BUFFER_PATHS) \
	E(BUFFER_MINIMAP1) \
	E(BUFFER_MINIMAP2) \
	E(UNIFORM_WAVE2_SECONDS) \
	E(UNIFORM_WAVE2_OFFSET) \
	E(UNIFORM_WAVE2_SIZE) \
	E(UNIFORM_WAVE3_SECONDS) \
	E(UNIFORM_WAVE3_OFFSET) \
	E(UNIFORM_WAVE3_SIZE) \

FILE_ENUM(TEXTURE);

#define AUDIO_CHANNEL_FOREACH(E) \
	E(AUDIO_DEFAULT) \
	E(AUDIO_EFFECTS) \
	E(AUDIO_AMBIENT) \

NAMED_ENUM(AUDIO_CHANNEL);


#define AUDIO_EVENT_FOREACH(E, F) \
	E(AUDIO_INVALID) \
	F(AUDIO_BUTTON_HOVER, "res/sounds/button hover.mp3") \
	F(AUDIO_BUTTON_PRESS, "res/sounds/button press.mp3") \
	F(AUDIO_QUEST_ACCEPT, "res/sounds/quest accept.mp3") \
	F(AUDIO_QUEST_FAIL, "res/sounds/quest fail.mp3") \
	F(AUDIO_QUEST_WIN, "res/sounds/quest win.mp3") \
	F(AUDIO_SHIP_CRASH, "res/sounds/ship crash.mp3") \
	F(AUDIO_SHIP_HORN, "res/sounds/ship horn.mp3") \
	E(AUDIO_BELLS) \
	F(AUDIO_BELLS1, "res/sounds/bells 1.mp3") \
	F(AUDIO_BELLS2, "res/sounds/bells 2.mp3") \
	F(AUDIO_SEA, "res/sounds/sea sounds.mp3") \
	E(AUDIO_SEAGULL) \
	F(AUDIO_SEAGULL1, "res/sounds/seagull 1.mp3") \
	F(AUDIO_SEAGULL2, "res/sounds/seagull 2.mp3") \
	F(AUDIO_SEAGULL3, "res/sounds/seagull 3.mp3") \
	E(AUDIO_WIND) \
	F(AUDIO_WIND1, "res/sounds/wind 1.mp3") \
	F(AUDIO_WIND2, "res/sounds/wind 2.mp3") \

FILE_ENUM(AUDIO_EVENT);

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

static const std::map<int, skColor> minimapIndex2 = {
	{-1, COLOR_EMPTY},
	{0, skColor(255, 255, 174)},
	{1, skColor(0, 255, 47)},
	{2, skColor(38, 121, 0)},
	{3, skColor(123, 123, 123)},
	{4, skColor(119, 68, 27)}
};

static const std::map<int, skColor> randomIndex = {
	{-1, COLOR_EMPTY},
	{0, COLOR_EMPTY},
	{1, COLOR_BLACK}
};

static const std::map<int, skColor> randomIndex2 = {
	{-1, COLOR_EMPTY},
	{0, COLOR_EMPTY},
	{1, COLOR_EMPTY},
	{2, COLOR_RED},
	{3, skColor(0, 255, 255)}
};

static const Vector2i tileSize = Vector2i(24,24);

Node *initializePlayer(Indexer *waterIndexer, Vector2i centerDock);
void setupDocks(Indexer *_waterIndexer, Indexer *_pathDisplay, int count);
void spawnDock(Vector2i pos, bool center);
int recordCrash(float speed);