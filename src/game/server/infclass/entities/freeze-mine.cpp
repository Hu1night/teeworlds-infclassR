
#include "freeze-mine.h"

#include <base/math.h>
#include <base/vmath.h>
#include <game/generated/protocol.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/classes/ic_playerclass.h>
#include <game/server/infclass/entities/growingexplosion.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/ic_gamecontroller.h>
#include <game/server/infclass/ic_player.h>
#include <game/server/infclass/classes/infected/infected.h>

int CFreezeMine::EntityId{};

CFreezeMine::CFreezeMine(CGameContext *pGameContext, vec2 Pos, int Owner, float Radius) :
	CIcEntity(pGameContext, EntityId, Pos, Owner)
{
	m_ActualPos = Pos;
	m_Radius = (int)Radius;
	m_StartTick = Server()->Tick();
	for(int i = 0; i < 9; i++)
	{
		m_Ids[i] = Server()->SnapNewId().value();
	}
	GameWorld()->InsertEntity(this);
}

void CFreezeMine::Explode()
{
	new CGrowingExplosion(GameServer(), m_ActualPos, vec2(0.0f, 0.0f), GetOwner(), m_Radius / 32 * 2, EGrowingExplosionEffect::FREEZE_HUMAN);

	CIcCharacter *pOwnerChar = GetOwnerCharacter();
	if(pOwnerChar)
	{
		CInfClassInfected *pInfected = CInfClassInfected::GetInstance(pOwnerChar);
		if(pInfected)
			pInfected->OnFreezeMineExploded();
		GameServer()->SendScoreSound(GetOwner());
	}
	GameWorld()->DestroyEntity(this);
}

void CFreezeMine::Tick()
{
	for(TEntityPtr<CIcCharacter> pChr = GameWorld()->FindFirst<CIcCharacter>(); pChr; ++pChr)
	{
		if(pChr->IsHuman() == false)
			continue;
		float Len = distance(pChr->GetPos(), m_Pos);
		if(Len < pChr->GetProximityRadius() + m_Radius)
		{
			vec2 Dir = normalize(pChr->GetPos() - m_ActualPos);
			m_ActualPos += Dir * 8.0f;
			float ActualLen = distance(pChr->GetPos(), m_ActualPos);
			if(ActualLen < pChr->GetProximityRadius() + 4)
			{
				Explode();
				return;
			}
		}
	}
}

void CFreezeMine::Snap(int SnappingClient)
{
	if(NetworkClipped(SnappingClient))
		return;

	const CIcPlayer *pPlayer = GameController()->GetPlayer(SnappingClient);
	if(pPlayer && pPlayer->IsHuman())
		return;

	float time = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();
	float angle = fmodf(time * pi / 2, 2.0f * pi);

	for(int i = 0; i < 8; i++)
	{
		float shiftedAngle = angle + 2.0 * pi * static_cast<float>(i) / 8.0f;

		CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_Ids[i]);
		if(!pObj)
			continue;

		pObj->m_X = (int)(m_Pos.x + m_Radius * cos(shiftedAngle));
		pObj->m_Y = (int)(m_Pos.y + m_Radius * sin(shiftedAngle));
		pObj->m_VelX = 0;
		pObj->m_VelY = 0;
		pObj->m_StartTick = Server()->Tick();
	}

	CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_Ids[8]);
	if(!pObj)
		return;

	pObj->m_X = (int)m_ActualPos.x;
	pObj->m_Y = (int)m_ActualPos.y;
	pObj->m_Type = WEAPON_GRENADE;
	pObj->m_VelX = 0;
	pObj->m_VelY = 0;
	pObj->m_StartTick = Server()->Tick();
}
