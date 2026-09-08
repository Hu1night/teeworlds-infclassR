#include "reviver-laser.h"
#include <game/server/gamecontext.h>
#include <game/infclass/damage_type.h>
#include <game/infclass/weapons.h>
#include <game/server/infclass/classes/humans/human.h>
#include "ic_character.h"
#include "heal-boom.h"

CReviverLaser::CReviverLaser(CGameContext *pGameContext, vec2 Pos, vec2 Direction, float StartEnergy, int Owner, int Dmg) : CIcLaser(pGameContext, Pos, Direction, StartEnergy, Owner, Dmg, EInfclassWeapon::REVIVER_LASER)
{
	DoBounce();
}

bool CReviverLaser::OnCharacterHit(CIcCharacter *pHit, const vec2 &At)
{
	CIcCharacter *pChr = GetOwnerCharacter();
	CInfClassHuman *pHuman = CInfClassHuman::GetInstance(pChr);
	if(!pHuman)
		return true;
	
	if(pHuman->HasHealBoom())
	{
		new CHealBoom(GameServer(), pHit->GetPos(), GetOwner());
		pHuman->OnHealBoomSpawned();
		return true;
	}
	else
	{
		pHit->TakeDamage(vec2(0, 0), 3, GetOwner(), EDamageType::REVIVER_LASER);
		pHit->Freeze(1.0f, GetOwner(), FREEZEREASON_FLASH);
		return true;
	}
}
