#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/tiling/GridMaker.h"
#include "Skyrmion/input/MovementSystems.h"
#include "Skyrmion/input/Settings.h"

#include "indexes.h"

class Player : public Node {
	DirectionHandler input;
	Indexer *collisionMap;
	Indexer *waterIndexer;

	Node *minimap;
	Node *minimapDot;
	Node *mapDot;
	Vector2i minimapOffset;

	float shaderSeconds = 0;
	Vector2f shaderOffset;

	int speed = 200;

public:

	Player(Indexer *_waterIndexer) : Node(SHIP, RENDER_TEXTURE_RECT, Vector2i(128, 32)), input("/movement", SHIP) {

		setTexture(TEXTURE_SHIP);
		setTextureVecRect(0,0);
		//setScale(2);

		setPosition(170*tileSize.x, 134*tileSize.y);

		waterIndexer = _waterIndexer;
		collisionMap = new Indexer(waterIndexer, 1, tileSize);

		minimap = new Node(MINIMAP, RENDER_TEXTURE_RECT, Vector2i(256,256), this);
		minimap->setTexture(BUFFER_MINIMAP);
		minimap->setTextureVecRect(0,0);
		//minimap->setScale(2);
		minimap->setOrigin(0,0);
		minimap->setPosition(UpdateList::getScreenSize()/-2);
		minimapOffset = minimap->getSize()/2.0f;
		UpdateList::addNode(minimap);

		skColor playerDot = skColor(0,255,255);

		minimapDot = new Node(MINIMAP, RENDER_COLOR_SINGLE, Vector2i(2,2), minimap);
		minimapDot->setColor(playerDot);
		minimapDot->setPosition(minimap->getSize()/2.0f);
		UpdateList::addNode(minimapDot);

		mapDot = new Node(MAPSHIP, RENDER_COLOR_SINGLE, Vector2i(4,4), minimap);
		mapDot->setColor(playerDot);
		mapDot->setPosition(getPosition()/tileSize);
		UpdateList::addNode(mapDot);
	}

	void update(double time) {
		//Vector2f direction = input.getMovement(time * speed);
		Vector2f nextPos = topDownMovement(this, input.getDirection(), collisionMap, time * speed);
		Vector2f direction = nextPos-getPosition();
		setPosition(nextPos);

		Vector2i mapPos = getPosition()/tileSize-Vector2f(minimapOffset);
		Vector2i mapRangePos = limitRange(mapPos, Vector2i(), collisionMap->getSize()-Vector2i(minimap->getSize()));
		minimap->setTextureVecRect(mapRangePos);
		if(mapPos != mapRangePos) {
			//minimapDot->setPosition(mapPos-mapRangePos+minimapOffset);
			minimapDot->setPosition(limitRange(mapPos-mapRangePos, minimap->getSize()/-2.0f, minimap->getSize()/2.0f)+minimapOffset);
		} else
			minimapDot->setPosition(minimap->getSize()/2.0f);
		mapDot->setPosition(limitRange(getPosition()/tileSize, Vector2i(), waterIndexer->getSize()));

		if(direction != Vector2f())
			getTextureRect()->rotation = vectorAngle(direction)+90;

		updateShaders(time);
	}

	void updateShaders(double time) {
		shaderSeconds += (float)time;
		UpdateList::updateUniform(UNIFORM_WAVE2_SECONDS, shaderSeconds);
		UpdateList::updateUniform(UNIFORM_WAVE3_SECONDS, shaderSeconds);

		if(shaderOffset != getPosition()) {
			shaderOffset = getPosition();
			UpdateList::updateUniform(UNIFORM_WAVE2_OFFSET, shaderOffset/UpdateList::getScreenSize());
			UpdateList::updateUniform(UNIFORM_WAVE3_OFFSET, shaderOffset/UpdateList::getScreenSize());
		}
	}

	void collide(Node *object) {

	}
};

Node *initializePlayer(Indexer *waterIndexer, Vector2i centerDock) {
	Player *player = new Player(waterIndexer);
	player->setPosition(centerDock*tileSize);
	UpdateList::addNode(player);
	UpdateList::setCamera(player, UpdateList::getScreenSize());

	return player;
}