#include "Skyrmion/core/UpdateList.h"
#include "Skyrmion/core/AudioList.h"
#include "Skyrmion/tiling/GridMaker.h"
#include "Skyrmion/tiling/NoiseIndexer.hpp"

#include "indexes.h"
#include "Timer.hpp"

Indexer *waterIndexer;
Indexer *pathDisplay;
std::vector<Node *> docks;
std::vector<Timer *> timers;
Node *arrow;

int currentFrom = 0;
int currentTo = 0;
int seed;

class Dock : public Node {
	int i;
	int colliding = 0;

public:
	Vector2i dockPos;

	Dock(Vector2i pos, int _i) : Node(DOCKS, RENDER_COLOR_CIRCLE, Vector2i(120,120)) {
		i = _i;
		dockPos = pos;

		setColor(skColor(0,255,255));
		setPosition(pos*tileSize+tileSize/2);
		collideWith(SHIP);

		UpdateList::addListener(this, EVENT_BUFFER);
	}

	void update(double time) {
		if(currentTo == i) {
			arrow->getTextureRect()->rotation = vectorAngle(arrow->getGPosition(), getPosition())-90;
			timers[4]->setRemaining(vectorLength(arrow->getGPosition(), getPosition())/tileSize.x);
		}

		if(colliding == 1) {
			UpdateList::pauseLayer(TIMERS, false);
			AudioList::playEvent(AUDIO_BELLS1);
		}
		if(colliding > 0)
			colliding--;
	}

	void collide(Node *object) {
		if(i == currentTo && vectorLength(getPosition(), object->getPosition()) < 60) {
			if(timers[2]->remaining > 0) {
				timers[5]->addRemaining(1);
				if(timers[1]->remaining > 0)
					timers[5]->addRemaining(1);
				AudioList::playEvent(AUDIO_QUEST_WIN);
			}

			std::cout << "Reached destination " << i << "\n";
			currentFrom = i;
			currentTo = intNoise(seed++, docks.size()-2);
			if(currentTo >= i)
				currentTo++;

			Dock *to = NULL;
			if(currentTo < docks.size())
				to = (Dock*)docks[currentTo];
			if(to != NULL) {
				pathDisplay->clearGrid(0);
				std::vector<Vector2i> path = waterIndexer->getPath(dockPos, to->dockPos, false);
				std::vector<Vector2i> simplified = waterIndexer->simplifyPath(path);
				pathDisplay->drawPath(path, 2);
				//pathDisplay->drawPath(simplified, 3);

				arrow->getTextureRect()->rotation = vectorAngle(arrow->getGPosition(), to->getPosition())+90;

				timers[0]->setRemaining(path.size());
				timers[1]->setRemaining(path.size()/10+simplified.size()/2);
				timers[2]->setRemaining(path.size()/5+simplified.size());
				timers[3]->setRemaining(0);
				timers[4]->setRemaining(vectorLength(arrow->getGPosition(), to->getPosition())/tileSize.x);
				timers[5]->setRemaining(100);
			}

			UpdateList::pauseLayer(TIMERS);
			colliding = 2;
		}
		if(vectorLength(getPosition(), object->getPosition()) < 60) {
			timers[5]->setRemaining(100);

			UpdateList::pauseLayer(TIMERS);
			colliding = 2;
		}
	}

	void recieveEvent(Event event) {
		if(event.type == EVENT_BUFFER && event.code == BUFFER_PATHS)
			UpdateList::scheduleBufferRefresh(BUFFER_MINIMAP1);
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

	Node *timerBackground = new Node(TIMERS, RENDER_COLOR_RECT);
	timerBackground->setColor(COLOR_BLACK, 0);
	timerBackground->setColor(COLOR_WHITE, 1);
	timerBackground->setPosition(15, UpdateList::getScreenSize().y/2-10);
	timerBackground->setOrigin(0,0);
	UpdateList::addNode(timerBackground);

	timers.push_back(new Timer("Distance", 0, timers.size(), 0));
	timers.push_back(new Timer("Bonus", 0, timers.size(), 1, AUDIO_BELLS2));
	timers.push_back(new Timer("Goal", 0, timers.size(), 1, AUDIO_QUEST_FAIL));
	timers.push_back(new Timer("Time", 0, timers.size(), -1));
	timers.push_back(new Timer("Range", 0, timers.size(), 0));
	timers.push_back(new Timer("Repair", 100, timers.size(), 1, AUDIO_SHIP_CRASH));
	timers.push_back(new Timer("Score", 0, timers.size(), 0));

	timerBackground->setSize((8+6)*15, timers.size()*30);
}

void spawnDock(Vector2i pos, bool center) {
	Dock *dock = new Dock(pos, docks.size());
	docks.push_back(dock);
	UpdateList::addNode(dock);

	if(center)
		currentTo = docks.size()-1;
}

int recordCrash(float speed) {
	AudioList::playEvent(AUDIO_SHIP_CRASH);
	timers[5]->addRemaining(-20*speed);
	return timers[5]->remaining;
}