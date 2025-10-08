#pragma once
#include <QPainter>

struct Pos {
	float x, y, ang;
};

class Sprite{
public:
	Sprite(float x, float y);
	~Sprite(){};

	Pos getPos();
	void setPos(float x, float y);
	void setRotate(float ang);
	float distance(float x, float y);
	void toward(float x, float y);
	
	virtual void update(float dt);
	virtual void draw(QPainter* p);

protected:
	Pos pos;
};