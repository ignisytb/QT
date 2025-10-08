#pragma once
#include <QPainter>
#include <QPainterPath>

class Sprite {
public:
	Sprite(float x, float y, bool fixed=true);
	void move(float dt, float dist=0);
	void rotate(float dt, float ang);
	virtual void update(float dt, bool ismove=false);
	virtual void draw(QPainter* p);
	void setRot(float ang);
	void setPos(float x, float y);
	void damage(float dmg);
	void mamage(float dmg);
	void statusbar(QPainter* p, int stroke=10, int gap=30, int smore=4);

	float x, y, ang, size;

protected:
	float atk, def, spd;
	float hp, maxhp, reghp;
	float mp, maxmp, regmp;
	bool fixed=true;
};