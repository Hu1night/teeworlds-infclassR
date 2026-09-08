#include "police-laser.h"
#include <game/server/gamecontext.h>
#include <game/infclass/damage_type.h>
#include <game/infclass/weapons.h>
#include <game/server/infclass/classes/humans/human.h>
#include "ic_character.h"

CPoliceLaser::CPoliceLaser(CGameContext *pGameContext, vec2 Pos, vec2 Direction, float StartEnergy, int Owner, int Dmg) : CIcLaser(pGameContext, Pos, Direction, StartEnergy, Owner, Dmg, EInfclassWeapon::POLICE_LASER)
{
	DoBounce();
}

bool CPoliceLaser::OnCharacterHit(CIcCharacter *pHit, const vec2 &At)
{
	pHit->Freeze(5.0f, GetOwner(), FREEZEREASON_FLASH);
	GameServer()->CreateSound(pHit->GetPos(), SOUND_PLAYER_PAIN_LONG);
	GameServer()->CreatePlayerSpawn(pHit->GetPos());
	return true;
}
