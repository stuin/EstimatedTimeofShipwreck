class Timer : public Node {
	std::string name;
	std::string text;
	int sound = 0;


public:
	double remaining;
	float speed;

	Timer(std::string _name, int _remaining, int index, float _speed=1, int _sound=0) : Node(TIMERS, RENDER_STRING) {
		name = _name;
		remaining = _remaining;
		speed = _speed;
		sound = _sound;

		text = name + ": " + std::to_string(_remaining);
		setString(text.c_str());
		setColor(COLOR_BLACK);
		setTexture(FONT_RIDGE);
		getRenderComponent()->setSize(30);

		setPosition(Vector2i(30, index*30+UpdateList::getScreenSize().y/2));
		UpdateList::addNode(this);
	}

	void update(double time) {
		if(speed != 0 && time != -1 && (remaining > 0 || speed < 0)) {
			remaining -= time*speed;
			text = name + ": " + std::to_string((int)remaining);

			if(remaining <= 0 && sound != 0)
				AudioList::playEvent(sound);
		}
	}

	void setRemaining(int time) {
		remaining = time;
		text = name + ": " + std::to_string((int)remaining);
	}

	void addRemaining(double time) {
		setRemaining(remaining + time);
	}
};