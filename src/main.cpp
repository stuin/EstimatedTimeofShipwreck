#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/core/AudioList.h"
#include "Skyrmion/input/Settings.h"
#include "Skyrmion/util/FuncNode.hpp"

#include "Skyrmion/tiling/ColorMap.hpp"
#include "Skyrmion/tiling/NoiseIndexer.hpp"
#include "Skyrmion/tiling/MathIndexers.hpp"

#include "indexes.h"

void water() {
	int scale = 2;
	int topDivisions = 20;
	int midDivisions = 3;
	Vector2i size = UpdateList::getScreenSize()/scale;

	skColor midColor = skColor(0, 107, 150);
	NoiseIndexer *noiseIndexer1 = new NoiseIndexer(size, midDivisions, 0, NOISEPerlin);
	noiseIndexer1->setFrequency(5);
	noiseIndexer1->setOctaves(3, 0.5);

	ColorMap *water1 = new ColorMap(noiseIndexer1, percentColorFunc(midDivisions, true, midColor), WATER1);
	water1->setScale(scale);
	UpdateList::addNode(water1);

	NoiseIndexer *noiseIndexer2 = new NoiseIndexer(size, topDivisions, 0, NOISECellular);
	noiseIndexer2->setFrequency(15);

	ColorMap *water2 = new ColorMap(noiseIndexer2, cutoffColorFunc(topDivisions/2, skColor(0.8)), WATER2);
	//ColorMap *water2 = new ColorMap(noiseIndexer2, percentColorFunc(topDivisions/1.5, true), WATER);
	water2->setScale(scale);
	UpdateList::addNode(water2);

	NoiseIndexer *noiseIndexer3 = new NoiseIndexer(size, topDivisions, 0, NOISECellular);
	noiseIndexer3->setFrequency(15);
	noiseIndexer3->setSeed(1000);

	ColorMap *water3 = new ColorMap(noiseIndexer3, cutoffColorFunc(topDivisions/3), WATER3);
	//ColorMap *water3 = new ColorMap(noiseIndexer3, percentColorFunc(topDivisions/2, true), WATER3);
	water3->setScale(scale);
	UpdateList::addNode(water3);

	UpdateList::getLayerData(WATER2).shader = SHADER_WAVE2;
	UpdateList::getLayerData(WATER3).shader = SHADER_WAVE3;
	UpdateList::createUniform(0, SHADER_WAVE2, "size", size);
	UpdateList::createUniform(0, SHADER_WAVE3, "size", size);
	UpdateList::createUniform(UNIFORM_WAVE2_SECONDS, SHADER_WAVE2, "seconds", 0.0f);
	UpdateList::createUniform(UNIFORM_WAVE3_SECONDS, SHADER_WAVE3, "seconds", 0.0f);
	UpdateList::createUniform(UNIFORM_WAVE2_OFFSET, SHADER_WAVE2, "offset", Vector2f());
	UpdateList::createUniform(UNIFORM_WAVE3_OFFSET, SHADER_WAVE3, "offset", Vector2f());

	UpdateList::createUniform(0, SHADER_WAVE2, "panY", -0.06f);
	UpdateList::createUniform(0, SHADER_WAVE2, "speedX", 4.0f);
	UpdateList::createUniform(0, SHADER_WAVE3, "panX", 0.02f);
	UpdateList::createUniform(0, SHADER_WAVE3, "freqX", 10.0f);
}

void initialize() {
	//Load settings file
	//SETTINGS.loadSettings("res/settings.json");

	int seed = SETTINGS.getInt("/world/seed", 0);
	if(seed == 0)
		seed = time(NULL);

	water();

	FuncNode waterTime(WATER1, [](double time) {
		float seconds = UpdateList::getUniform(UNIFORM_WAVE2_SECONDS).fValues[0];
		seconds += (float)time;
		UpdateList::updateUniform(UNIFORM_WAVE2_SECONDS, seconds);
		UpdateList::updateUniform(UNIFORM_WAVE3_SECONDS, seconds);
	});

	AudioList::initAudio();
	AudioList::musicStream("res/Project_31.mp3", SETTINGS.getInt("/musicVolume", 100));

	//Finish engine setup
	UpdateList::globalLayer(SHIP);
	UpdateList::globalLayer(EDITOR);
	UpdateList::globalLayer(TOUCHSCREENINPUT);

	initializePlayer(NULL);
}

WindowConfig windowConfig() {
	if(!SETTINGS.hasLoaded())
		SETTINGS.loadSettings("res/settings.json");

	return {
		"Estimated Time of Shipwreck",
		SETTINGS.getVector("/screenSize", Vector2i(1920, 1080)),
		skColor(60, 117, 154),
		TEXTURE_FILES,
		BLANK_NAMES,
		LAYER_NAMES
	};
};