#include "catapult-laser.h"
#include <game/server/gamecontext.h>
#include <game/server/infclass/ic_gamecontroller.h>
#include <game/infclass/damage_type.h>
#include <game/infclass/weapons.h>
#include <game/server/infclass/classes/humans/human.h>
#include "ic_character.h"

CCatapultLaser::CCatapultLaser(CGameContext *pGameContext, vec2 Pos, vec2 Direction, float StartEnergy, int Owner, int Dmg) : CIcLaser(pGameContext, Pos, Direction, StartEnergy, Owner, Dmg, EInfclassWeapon::REVIVER_LASER)
{
	DoBounce();
}

bool CCatapultLaser::HitTarget(vec2 From, vec2 To)
{
	GameController()->CreateExplosion(To, GetOwner(), EDamageType::CATAPULT_PISTOL);

	return CIcLaser::HitTarget(From, To);
}
