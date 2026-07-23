#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/tiling/GridMaker.h"
#include "Skyrmion/input/MovementSystems.h"

#include "indexes.h"

class Player : public Node {
	DirectionHandler input;
	Indexer *collisionMap;

public:

	Player(Indexer *_collisionMap) : Node(SHIP, RENDER_TEXTURE_RECT, Vector2i(128, 32)), input("/movement", SHIP), collisionMap(_collisionMap) {

		setTexture(TEXTURE_SHIP);
		setTextureVecRect(0,0);
		setScale(2);
	}

	void update(double time) {
		//Vector2f prevPosition = getPosition();
		Vector2f direction = input.getMovement(time * 32);
		//setPosition(topDownMovement(this, input.getDirection(), &collisionMap, time * 32));
		setPosition(getPosition()+direction);

		if(direction != Vector2f())
			getRenderComponent()->getTextureRect()->rotation = angle(direction)+90;
	}

	void collide(Node *object) {

	}
};

void initializePlayer(Indexer *collisionMap) {
	Player *player = new Player(collisionMap);
	player->setPosition(UpdateList::getScreenSize()/2);
	UpdateList::addNode(player);

	UpdateList::startEngine();
}