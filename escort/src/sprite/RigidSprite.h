#pragma once
#include "Sprite.h"

class RigidSprite : public Sprite {
public:
	RigidSprite(float x, float y);
	~RigidSprite(){};
	void onCollision(Sprite* oth);
};