#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/core/AudioList.h"
#include "Skyrmion/input/Settings.h"
#include "Skyrmion/util/RandomSound.hpp"

#include "Skyrmion/tiling/ColorMap.hpp"
#include "Skyrmion/tiling/TileMap.hpp"
#include "Skyrmion/tiling/NoiseIndexer.hpp"
#include "Skyrmion/tiling/MathIndexers.hpp"

#include "indexes.h"

void water(int seed) {
	int waveScale = 2;
	int worldScale = 4;
	int topDivisions = 20;
	int midDivisions = 3;
	Vector2i waveSize = UpdateList::getScreenSize()*2/waveScale;
	Vector2i worldSize = SETTINGS.getVector("/worldSize", Vector2i(1000,1000))*24/worldScale;

	skColor midColor = skColor(0, 107, 150);
	NoiseIndexer *noiseIndexer1 = new NoiseIndexer(worldSize, midDivisions, intNoise(seed), NOISEPerlin);
	noiseIndexer1->setFrequency(20);
	noiseIndexer1->setOctaves(3, 0.5);

	ColorMap *water1 = new ColorMap(noiseIndexer1, percentColorFunc(midDivisions, true, midColor), WATER1);
	water1->setScale(worldScale);
	//water1->setOrigin(waveSize/2);
	UpdateList::addNode(water1);

	NoiseIndexer *noiseIndexer2 = new NoiseIndexer(waveSize, topDivisions, intNoise(seed+1), NOISECellular);
	noiseIndexer2->setFrequency(15);

	ColorMap *water2 = new ColorMap(noiseIndexer2, cutoffColorFunc(topDivisions/2, skColor(0.8)), WATER2);
	//ColorMap *water2 = new ColorMap(noiseIndexer2, percentColorFunc(topDivisions/1.5, true), WATER);
	water2->setScale(waveScale);
	water2->setOrigin(waveSize/2);
	UpdateList::addNode(water2);

	NoiseIndexer *noiseIndexer3 = new NoiseIndexer(waveSize, topDivisions, intNoise(seed+2), NOISECellular);
	noiseIndexer3->setFrequency(15);
	noiseIndexer3->setSeed(1000);

	ColorMap *water3 = new ColorMap(noiseIndexer3, cutoffColorFunc(topDivisions/3), WATER3);
	//ColorMap *water3 = new ColorMap(noiseIndexer3, percentColorFunc(topDivisions/2, true), WATER3);
	water3->setScale(waveScale);
	water3->setOrigin(waveSize/2);
	UpdateList::addNode(water3);

	//Set up shader uniforms
	UpdateList::getLayerData(WATER2).shader = SHADER_WAVE2;
	UpdateList::getLayerData(WATER3).shader = SHADER_WAVE3;
	UpdateList::createUniform(UNIFORM_WAVE2_SIZE, SHADER_WAVE2, "size", waveSize);
	UpdateList::createUniform(UNIFORM_WAVE3_SIZE, SHADER_WAVE3, "size", waveSize);
	UpdateList::createUniform(UNIFORM_WAVE2_SECONDS, SHADER_WAVE2, "seconds", 0.0f);
	UpdateList::createUniform(UNIFORM_WAVE3_SECONDS, SHADER_WAVE3, "seconds", 0.0f);
	UpdateList::createUniform(UNIFORM_WAVE2_OFFSET, SHADER_WAVE2, "offset", Vector2f());
	UpdateList::createUniform(UNIFORM_WAVE3_OFFSET, SHADER_WAVE3, "offset", Vector2f());

	//Set unchanging values
	UpdateList::createUniform(0, SHADER_WAVE2, "freq", Vector2f(20, 20));
	UpdateList::createUniform(0, SHADER_WAVE2, "amp", Vector2f(5, 5));
	UpdateList::createUniform(0, SHADER_WAVE2, "speed", Vector2f(4, -2.5));
	UpdateList::createUniform(0, SHADER_WAVE2, "pan", Vector2f(0.05, -0.06));

	UpdateList::createUniform(0, SHADER_WAVE3, "freq", Vector2f(10, 20));
	UpdateList::createUniform(0, SHADER_WAVE3, "amp", Vector2f(5, 5));
	UpdateList::createUniform(0, SHADER_WAVE3, "speed", Vector2f(2.5, -2.5));
	UpdateList::createUniform(0, SHADER_WAVE3, "pan", Vector2f(0.02, -0.05));
}

void land(int seed) {
	Vector2i worldSize = SETTINGS.getVector("/worldSize", Vector2i(1000,1000));

	NoiseIndexer *noiseIndexer1 = new NoiseIndexer(worldSize, 5, intNoise(seed), NOISEPerlin);
	noiseIndexer1->setFrequency(15);
	noiseIndexer1->setOctaves(3, 0.5);
	MapIndexer *noiseIndexer2 = new MapIndexer(noiseIndexer1, perlinIndex, -1);

	GridMaker *beachGrid = new GridMaker(noiseIndexer2);
	MapIndexer *collisionMap = new MapIndexer(beachGrid, collisionIndex, 0);
	GridMaker *waterGroups = new GridMaker(collisionMap);

	int currentGroup = 1;
	Vector2i maxGroup(0,0);

	waterGroups->mapGrid([&currentGroup, &maxGroup, waterGroups](int c, Vector2f pos) {
		if(c == 0) {
			int count = waterGroups->setTileRecursive(pos.x, pos.y, currentGroup);
			if(count > maxGroup.x)
				maxGroup = Vector2i(count, currentGroup);
			//if(count > 100)
			currentGroup++;
		}
	});

	int dockSpacing = 75;
	int dockRow = worldSize.x/dockSpacing;
	int dockCount = dockRow*dockRow;
	Vector2i centerDock;
	Vector2i lastDock;
	for(int i = 0; i < dockCount; i++) {
		Vector2i position = Vector2i(dockSpacing*(i%dockRow), dockSpacing*(i/dockRow)) + Vector2i(dockSpacing/2,dockSpacing/2);
		position = waterGroups->getNearest(position, 1);
		position = waterGroups->getNearest(position, maxGroup.y);
		beachGrid->setTileI(position.x, position.y, 4);

		if(i == dockRow*dockRow/2+dockRow/2)
			centerDock = position;
		if(lastDock == Vector2i())
			lastDock = position;
	}

	GridMaker *waterPaths = new GridMaker(collisionMap);

	//TileMap *island1 = new TileMap(TEXTURE_BEACH, 16,16, beachGrid, BEACH);
	ColorMap *island1 = new ColorMap(beachGrid, mapColorFunc(minimapIndex2), BEACH);
	//island1->setScale(1.5, 1.5);
	island1->setScale(24,24);
	UpdateList::addNode(island1);

	Vector2f mapScaleV = UpdateList::getScreenSize()/Vector2f(worldSize);
	float mapScale = std::min(mapScaleV.x, mapScaleV.y);
	ColorMap *mapBase = new ColorMap(beachGrid, mapColorFunc(minimapIndex), MAP, BUFFER_MINIMAP1);
	mapBase->setScale(mapScale);
	UpdateList::addNode(mapBase);

	UpdateList::getBufferData(BUFFER_MINIMAP1).layers[MAPPATHS] = true;
	UpdateList::getBufferData(BUFFER_MINIMAP1).layers[MAPDOCKS] = true;

	setupDocks(collisionMap, waterPaths, dockCount);

	beachGrid->mapGrid([mapBase, collisionMap, centerDock, waterPaths](int c, Vector2f pos) {
		if(c == 4) {
			Node *dockDot = new Node(MAPDOCKS, RENDER_COLOR_SINGLE, Vector2i(3,3));
			dockDot->setColor(skColor(255,0,0));
			dockDot->setPosition(Vector2f(pos.x, collisionMap->getSize().y-pos.y));
			UpdateList::addNode(dockDot);

			spawnDock(pos, pos==Vector2f(centerDock));

			//waterPaths->drawPath(collisionMap->getPath(pos, centerDock), 2);
		}
	});

	//ColorMap *minimapGroup = new ColorMap(waterGroups, mapColorFunc(randomIndex, randomColorFunc()), MAPGROUPS);
	//UpdateList::addNode(minimapGroup);

	ColorMap *minimapPaths = new ColorMap(waterPaths, mapColorFunc(randomIndex2), MAPPATHS, BUFFER_PATHS);
	UpdateList::addNode(minimapPaths);

	//ColorMap *water4 = new ColorMap(collisionMap, percentColorFunc(1), WATER4);
	//UpdateList::addNode(water4);
	//UpdateList::getLayerData(WATER4).shader = SHADER_EDGE;
	//UpdateList::createUniform(0, SHADER_EDGE, "size", collisionMap->getSize());

	initializePlayer(collisionMap, centerDock);
}

void initialize() {
	//Load settings file
	//SETTINGS.loadSettings("res/settings.json");

	int seed = SETTINGS.getInt("/worldSeed", 0);
	if(seed == 0)
		seed = time(NULL);

	AudioList::initAudio(AUDIO_CHANNEL_NAMES, AUDIO_EVENT_FILES);
	AudioList::musicStream("res/Project_31.mp3", SETTINGS.getInt("/audio/musicVolume", 100));
	AudioList::setVolume(AUDIO_EFFECTS, SETTINGS.getInt("/audio/effectsVolume", 100));
	AudioList::setVolume(AUDIO_AMBIENT, SETTINGS.getInt("/audio/ambientVolume", 100));

	//Setup events
	AudioList::assignEvents(AUDIO_EFFECTS, AUDIO_BUTTON_HOVER, AUDIO_SHIP_HORN);
	AudioList::assignEvent(AUDIO_EFFECTS, AUDIO_BELLS, 2);
	AudioList::assignEvent(AUDIO_AMBIENT, AUDIO_SEA);
	AudioList::assignEvent(AUDIO_AMBIENT, AUDIO_SEAGULL, 3);
	AudioList::assignEvent(AUDIO_AMBIENT, AUDIO_WIND, 2);

	UpdateList::addUNode(new RandomSound(AUDIO_SEA, 0, 0));
	UpdateList::addUNode(new RandomSound(AUDIO_SEAGULL, 6, 15));

	water(intNoise(seed));
	land(intNoise(seed+1));

	Node *player = UpdateList::getNode(SHIP);

	//UpdateList::getNode(WATER1)->setParent(player);
	UpdateList::getNode(WATER2)->setParent(player);
	UpdateList::getNode(WATER3)->setParent(player);

	//UpdateList::getNode(MAP)->setParent(player);
	UpdateList::getNode(DOCKARROW)->setParent(player);

	UpdateList::hideLayer(MAP);
	UpdateList::hideLayer(MAPGROUPS);
	UpdateList::hideLayer(MAPPATHS);
	UpdateList::hideLayer(MAPDOCKS);

	UpdateList::screenLayer(MINIMAP);
	UpdateList::screenLayer(MAP);
	UpdateList::screenLayer(MAPGROUPS);
	UpdateList::screenLayer(MAPPATHS);
	UpdateList::screenLayer(MAPDOCKS);
	UpdateList::screenLayer(TIMERS);

	UpdateList::pauseLayer(TIMERS);

	//Finish engine setup
	UpdateList::globalLayer(SHIP);
	UpdateList::globalLayer(DOCKS);
	UpdateList::globalLayer(EDITOR);
	UpdateList::globalLayer(TOUCHSCREENINPUT);

	UpdateList::startEngine();
}

WindowConfig windowConfig() {
	if(!SETTINGS.hasLoaded())
		SETTINGS.loadSettings("res/settings.json");

	return {
		"Estimated Time of Shipwreck",
		SETTINGS.getVector("/screenSize", Vector2i(1920, 1080)),
		skColor(60, 117, 154),
		TEXTURE_FILES,
		LAYER_NAMES
	};
};