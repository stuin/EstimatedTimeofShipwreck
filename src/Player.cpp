#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/core/AudioList.h"
#include "Skyrmion/tiling/GridMaker.h"
#include "Skyrmion/input/MovementSystems.h"
#include "Skyrmion/input/Settings.h"

#include "indexes.h"

std::vector<std::string> viewControls = {
	"/view/map", "/view/zoomIn", "/view/zoomOut"
};

class Player : public Node {
	DirectionHandler input;
	InputHandler viewInput;
	Vector2f screenSize;

	Indexer *collisionMap;
	Indexer *waterIndexer;

	Node *minimap;
	Node *minimapDot;
	Node *mapDot;
	Vector2f minimapOffset;
	float minimapScale = 2.0f;
	float mapScale = 1.0f;

	float shaderSeconds = 0;
	Vector2f shaderOffset;

	int maxSpeed = 300;
	float speed = 0;
	float angle = 0;
	bool startPos = true;

public:

	Player(Indexer *_waterIndexer) : Node(SHIP, RENDER_TEXTURE_RECT, Vector2i(128, 32)),
	input("/movement", SHIP), viewInput(viewControls, SHIP) {

		setTexture(TEXTURE_SHIP);
		setTextureVecRect(0,0);
		//setScale(2);

		screenSize = UpdateList::getScreenSize();
		Player *player = this;
		viewInput.pressedFunc = [player](int i) { player->viewKey(i); };

		setPosition(170*tileSize.x, 134*tileSize.y);

		waterIndexer = _waterIndexer;
		collisionMap = new Indexer(waterIndexer, 1, tileSize);

		minimap = new Node(MINIMAP, RENDER_TEXTURE_RECT, SETTINGS.getVector("/minimapSize", Vector2i(128,128)));
		minimapScale = SETTINGS.getInt("/minimapScale");
		minimap->setTexture(BUFFER_MINIMAP1);
		minimap->setTextureVecRect(0,0);
		minimap->setScale(minimapScale);
		minimap->setOrigin(0,0);
		minimapOffset = minimap->getSize()/2.0f/minimapScale;
		UpdateList::addNode(minimap);

		skColor playerDot = skColor(0,255,255);

		minimapDot = new Node(MINIMAP, RENDER_COLOR_SINGLE, Vector2i(2,2), minimap);
		minimapDot->setColor(playerDot);
		minimapDot->setPosition(minimap->getSize()/2.0f*minimapScale);
		UpdateList::addNode(minimapDot);

		mapScale = UpdateList::getNode(MAP)->getScale().x;
		mapDot = new Node(MAP, RENDER_COLOR_SINGLE, Vector2i(4,4), minimap);
		mapDot->setColor(playerDot);
		mapDot->setPosition(getPosition()/tileSize*mapScale);
		UpdateList::addNode(mapDot);
	}

	void update(double time) {
		Vector2f direction = input.getDirection();
		if(direction.y < 0 && speed < maxSpeed)
			speed += 75 * time;
		else if(direction.y > 0 && speed > maxSpeed/-1.5)
			speed -= 75 * time;
		else if(direction.y == 0) {
			if(speed > 1)
				speed -= 50*time;
			else if(speed < 1)
				speed += 50*time;
			else
				speed = 0;
		}

		int oldSpeed = speed;
		int speed1 = (abs(speed) < 10) ? 30 : speed;
		float newAngle = angle;
		if(direction.x != 0 && sgn(direction.x)==sgn(speed1)) {
			newAngle -= abs(speed1/2)*time;
			if(newAngle < 0)
				newAngle += 360;
			getTextureRect()->rotation = newAngle;
		} else if(direction.x != 0 && sgn(direction.x)!=sgn(speed1)) {
			newAngle += abs(speed1/2)*time;
			if(newAngle >= 360)
				newAngle -= 360;
		}

		if(speed >= maxSpeed/2 && !AudioList::isPlaying(AUDIO_WIND))
			AudioList::playEvent(AUDIO_WIND);

		Vector2f moveGoal = angleVector(newAngle, speed*time);
		Vector2f front = getPosition()+angleVector(newAngle, 50);
		Vector2f back = getPosition()+angleVector(newAngle, -50);

		if(!collisionMap->lineEmpty(front, back)) {
			setPosition(topDownMovement(this, moveGoal, collisionMap));
		} else {
			startPos = false;

			if(!collisionMap->lineEmpty(front, getPosition())) {
				Vector2f oldBack = getPosition()+angleVector(angle, -50);
				setPosition(getPosition()+(back-oldBack));
				front = getPosition()+angleVector(newAngle, 50);
				back = getPosition()+angleVector(newAngle, -50);
			} else if(!collisionMap->lineEmpty(back, getPosition())) {
				Vector2f oldBack = getPosition()+angleVector(angle, -50);
				setPosition(getPosition()-(back-oldBack));
				front = getPosition()+angleVector(newAngle, 50);
				back = getPosition()+angleVector(newAngle, -50);
			}

			if(collisionMap->lineEmpty(front+moveGoal, back+moveGoal))
				setPosition(getPosition()+moveGoal);
			else
				speed = 0;
		}
		angle = newAngle;
		getTextureRect()->rotation = newAngle;

		if(abs(oldSpeed) > maxSpeed/2 && abs(speed) < 1) {
			int health = recordCrash(oldSpeed/maxSpeed);
			if(health <= 0) {
				setHidden(true);
				UpdateList::pauseLayer(SHIP);
			}
		}

		//setPosition(getPosition()+moveGoal);
		//setPosition(moveActual);

		Vector2i mapPos = getPosition()/tileSize-Vector2f(minimapOffset);
		Vector2i mapRangePos = limitRange(mapPos, Vector2i(), collisionMap->getSize()-Vector2i(minimap->getSize()/minimapScale));
		minimap->setTextureVecRect(mapRangePos);
		if(mapPos != mapRangePos) {
			//minimapDot->setPosition(mapPos-mapRangePos+minimapOffset);
			minimapDot->setPosition(limitRange((mapPos-mapRangePos)*minimapScale, minimap->getSize()/-2.0f, minimap->getSize()/2.0f)+minimapOffset*minimapScale);
		} else
			minimapDot->setPosition(minimap->getSize()/2.0f);
		mapDot->setPosition(limitRange(getPosition()/tileSize, Vector2i(), waterIndexer->getSize())*mapScale);

		updateShaders(time);
	}

	void updateShaders(double time) {
		shaderSeconds += (float)time;
		UpdateList::updateUniform(UNIFORM_WAVE2_SECONDS, shaderSeconds);
		UpdateList::updateUniform(UNIFORM_WAVE3_SECONDS, shaderSeconds);

		if(shaderOffset != getPosition()) {
			shaderOffset = getPosition();
			Vector2f waveSize = UpdateList::getScreenSize()*2;
			UpdateList::updateUniform(UNIFORM_WAVE2_OFFSET, shaderOffset/waveSize);
			UpdateList::updateUniform(UNIFORM_WAVE3_OFFSET, shaderOffset/waveSize);
		}
	}

	void viewKey(int i) {
		if(i == 0) {
			UpdateList::hideLayer(MAP, !UpdateList::isLayerHidden(MAP));
		} else if(i == 1 && screenSize.x > UpdateList::getScreenSize().x/2) {
			screenSize = screenSize * 0.9f;
			UpdateList::setCamera(this, screenSize);
		} else if(i == 2 && screenSize.x*1.1f < UpdateList::getScreenSize().x*2) {
			screenSize = screenSize * 1.1f;
			UpdateList::setCamera(this, screenSize);
		}
	}

	void collide(Node *object) {

	}
};

Node *initializePlayer(Indexer *waterIndexer, Vector2i centerDock) {
	Player *player = new Player(waterIndexer);
	player->setPosition(centerDock*tileSize+tileSize/2);
	UpdateList::addNode(player);
	UpdateList::setCamera(player, UpdateList::getScreenSize(), Vector2f(),
		IntRect(Vector2i(), waterIndexer->getSize()*tileSize));

	return player;
}