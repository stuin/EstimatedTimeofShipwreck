#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/tiling/GridMaker.h"
#include "Skyrmion/tiling/NoiseIndexer.hpp"

#include "indexes.h"

Indexer *waterIndexer;
Indexer *pathDisplay;
std::vector<Node *> docks;
Node *arrow;

int currentFrom = -1;
int currentTo = -1;
int seed;

class Dock : public Node {
	int i;

public:
	Vector2i dockPos;

	Dock(Vector2i pos, int _i) : Node(DOCKS, RENDER_COLOR_CIRCLE, Vector2i(120,120)) {
		i = _i;
		dockPos = pos;

		setColor(skColor(0,255,255));
		setPosition(pos*tileSize+tileSize/2);
		collideWith(SHIP);
	}

	void update(double time) {
		if(currentTo == i)
			arrow->getTextureRect()->rotation = vectorAngle(arrow->getGPosition(), getPosition())-90;
	}

	void collide(Node *object) {
		if(i == currentTo) {
			std::cout << "Reached destination " << i << "\n";
			currentFrom = i;
			currentTo = intNoise(seed++, docks.size()-2);
			if(currentTo >= i)
				currentTo++;

			Dock *to = (Dock*)docks[currentTo];
			pathDisplay->clearGrid(0);
			pathDisplay->drawPath(waterIndexer->getPath(dockPos, to->dockPos), 2);
			arrow->getTextureRect()->rotation = vectorAngle(arrow->getGPosition(), to->getPosition())+90;
		}
	}
};


void setupDocks(Indexer *_waterIndexer, Indexer *_pathDisplay, int count) {
	docks.reserve(count);
	waterIndexer = _waterIndexer;
	pathDisplay = _pathDisplay;
	seed = time(NULL);

	arrow = new Node(DOCKARROW, RENDER_TEXTURE_RECT, Vector2i(192, 32));
	arrow->setTexture(TEXTURE_ARROW);
	arrow->setTextureVecRect(0,0);
	UpdateList::addNode(arrow);
}

void spawnDock(Vector2i pos, bool center) {
	Dock *dock = new Dock(pos, docks.size());
	docks.push_back(dock);
	UpdateList::addNode(dock);

	if(center)
		currentTo = docks.size()-1;
}