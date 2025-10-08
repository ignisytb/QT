#include "Sprite.h"

class Monster : public Sprite {
public:
	Monster(float x, float y);
	void update(float dt, Sprite* target);
	void draw(QPainter* p) override;
};