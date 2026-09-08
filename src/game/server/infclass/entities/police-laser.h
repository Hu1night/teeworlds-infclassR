#ifndef GAME_SERVER_ENTITIES_POLICE_LASER_H
#define GAME_SERVER_ENTITIES_POLICE_LASER_H

#include "ic_laser.h"

class CPoliceLaser final : public CIcLaser
{
public:
	CPoliceLaser(CGameContext *pGameContext, vec2 Pos, vec2 Direction, float StartEnergy, int Owner, int Dmg);

protected:
	bool OnCharacterHit(CIcCharacter *pHit, const vec2 &At) final;
};

#endif
