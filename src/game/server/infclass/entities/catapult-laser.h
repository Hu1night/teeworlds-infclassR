#ifndef GAME_SERVER_ENTITIES_CATAPULT_LASER_H
#define GAME_SERVER_ENTITIES_CATAPULT_LASER_H

#include "ic_laser.h"

class CCatapultLaser final : public CIcLaser
{
public:
	CCatapultLaser(CGameContext *pGameContext, vec2 Pos, vec2 Direction, float StartEnergy, int Owner, int Dmg);

protected:
	virtual bool HitTarget(vec2 From, vec2 To);
};

#endif
