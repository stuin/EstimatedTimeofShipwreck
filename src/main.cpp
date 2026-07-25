#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/core/AudioList.h"
#include "Skyrmion/input/Settings.h"
#include "Skyrmion/util/FuncNode.hpp"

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
	Vector2i waveSize = UpdateList::getScreenSize()/waveScale;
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

	UpdateList::getLayerData(WATER2).shader = SHADER_WAVE2;
	UpdateList::getLayerData(WATER3).shader = SHADER_WAVE3;
	UpdateList::createUniform(UNIFORM_WAVE2_SIZE, SHADER_WAVE2, "size", waveSize);
	UpdateList::createUniform(UNIFORM_WAVE3_SIZE, SHADER_WAVE3, "size", waveSize);
	UpdateList::createUniform(UNIFORM_WAVE2_SECONDS, SHADER_WAVE2, "seconds", 0.0f);
	UpdateList::createUniform(UNIFORM_WAVE3_SECONDS, SHADER_WAVE3, "seconds", 0.0f);
	UpdateList::createUniform(UNIFORM_WAVE2_OFFSET, SHADER_WAVE2, "offset", Vector2f());
	UpdateList::createUniform(UNIFORM_WAVE3_OFFSET, SHADER_WAVE3, "offset", Vector2f());

	UpdateList::createUniform(0, SHADER_WAVE2, "panY", -0.06f);
	UpdateList::createUniform(0, SHADER_WAVE2, "speedX", 4.0f);
	UpdateList::createUniform(0, SHADER_WAVE3, "panX", 0.02f);
	UpdateList::createUniform(0, SHADER_WAVE3, "freqX", 10.0f);
}

void land(int seed) {
	Vector2i size = SETTINGS.getVector("/worldSize", Vector2i(1000,1000));

	NoiseIndexer *noiseIndexer1 = new NoiseIndexer(size, 5, intNoise(seed), NOISEPerlin);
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
	int dockRow = size.x/dockSpacing;
	int dockCount = dockRow*dockRow;
	Vector2i centerDock;
	Vector2i lastDock;
	for(int i = 0; i < dockCount; i++) {
		Vector2i position = Vector2i(dockSpacing*(i%dockRow), dockSpacing*(i/dockRow)) + Vector2i(dockSpacing/2,dockSpacing/2);
		position = waterGroups->getNearest(position, maxGroup.y);
		position = waterGroups->getNearest(position, 1);
		beachGrid->setTileI(position.x, position.y, 4);

		if(i == dockRow*dockRow/2+dockRow/2)
			centerDock = position;
		if(lastDock == Vector2i())
			lastDock = position;
	}

	GridMaker *waterPaths = new GridMaker(collisionMap);

	TileMap *island1 = new TileMap(TEXTURE_BEACH, 16,16, beachGrid, BEACH);
	island1->setScale(1.5, 1.5);
	UpdateList::addNode(island1);

	ColorMap *minimapBase = new ColorMap(beachGrid, mapColorFunc(minimapIndex), MAP, BUFFER_MINIMAP);
	minimapBase->setPosition(UpdateList::getScreenSize()/-2);
	UpdateList::addNode(minimapBase);

	setupDocks(collisionMap, waterPaths, dockCount);

	beachGrid->mapGrid([minimapBase, collisionMap, centerDock, waterPaths](int c, Vector2f pos) {
		if(c == 4) {
			Node *dockDot = new Node(MAPDOCKS, RENDER_COLOR_SINGLE, Vector2i(4,4), minimapBase);
			dockDot->setColor(skColor(255,0,0));
			dockDot->setPosition(pos);
			UpdateList::addNode(dockDot);

			spawnDock(pos, pos==Vector2f(centerDock));

			//waterPaths->drawPath(collisionMap->getPath(pos, centerDock), 2);
		}
	});

	ColorMap *minimapGroup = new ColorMap(waterGroups, mapColorFunc(randomIndex, randomColorFunc()), MAPGROUPS);
	minimapGroup->setParent(minimapBase);
	UpdateList::addNode(minimapGroup);

	ColorMap *minimapPaths = new ColorMap(waterPaths, mapColorFunc(randomIndex2), MAPPATHS);
	minimapPaths->setParent(minimapBase);
	UpdateList::addNode(minimapPaths);

	initializePlayer(collisionMap, centerDock);
}

void initialize() {
	//Load settings file
	//SETTINGS.loadSettings("res/settings.json");

	int seed = SETTINGS.getInt("/worldSeed", 2000);
	if(seed == 0)
		seed = time(NULL);

	AudioList::initAudio();
	AudioList::musicStream("res/Project_31.mp3", SETTINGS.getInt("/musicVolume", 100));

	water(intNoise(seed));
	land(intNoise(seed+1));

	Node *player = UpdateList::getNode(SHIP);

	//UpdateList::getNode(WATER1)->setParent(player);
	UpdateList::getNode(WATER2)->setParent(player);
	UpdateList::getNode(WATER3)->setParent(player);

	UpdateList::getNode(MAP)->setParent(player);
	UpdateList::getNode(DOCKARROW)->setParent(player);


	//UpdateList::hideLayer(MAPBASE);
	UpdateList::hideLayer(MAPGROUPS);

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
		BLANK_NAMES,
		LAYER_NAMES
	};
};