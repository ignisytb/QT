#pragma once
#include "Character.h"
#include <QSet>

class Playable : public Character {
public:
	Playable(float x, float y, Status stat);
	~Playable(){};
	void keyboardinteraction(QSet<int> keys);
	
	virtual void draw(QPainter* p) override;

protected:
	float size;
};