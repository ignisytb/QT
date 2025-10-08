#pragma once
#include "RigidSprite.h"

struct Status {
	float hp, maxhp;
	float mp, maxmp;
	float spd, defspd;
	float atk, def;
};

class Character : public RigidSprite {
public:
	Character(float x, float y, Status stat);
	~Character(){};
	void move(float dt);
	void rotate(float dt, float ang);
	void damage(float dmg);
	void mamage(float dmg);

	virtual void update(float dt) override;

	inline static const Status DefaultStatus{100,100,100,100,200,200,1,1};

protected:
	Status status;
	float trgang;
};