
#include "police-shield.h"

#include <base/math.h>
#include <base/vmath.h>
#include <game/generated/protocol.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/entities/slime-entity.h>
#include <game/server/infclass/ic_gamecontroller.h>
#include <game/server/infclass/ic_player.h>

constexpr float BarrierMaxLength = 200.0f;
constexpr float BarrierRadius = 4.0f;

int CPoliceShield::EntityId{};

CPoliceShield::CPoliceShield(CGameContext *pGameContext, vec2 Pos, int Owner) :
	CPlacedObject(pGameContext, EntityId, Pos, Owner)
{
	SetMaxLength(BarrierMaxLength);
	m_Health = 50;
	GameWorld()->InsertEntity(this);

	m_EndPointId = Server()->SnapNewId().value();
	for(int i = 0; i < NUM_IDS; i++)
	{
		m_GrenadeIds[i] = Server()->SnapNewId().value();
	}
}

CPoliceShield::~CPoliceShield()
{
	Server()->SnapFreeId(m_EndPointId);
	for(int i = 0; i < NUM_IDS; i++)
	{
		Server()->SnapFreeId(m_GrenadeIds[i]);
	}
}

void CPoliceShield::Tick()
{
	CIcCharacter *pOwnerChar = GetOwnerCharacter();
	if(!pOwnerChar || !pOwnerChar->IsHuman())
	{
		GameWorld()->DestroyEntity(this);
		return;
	}

	if(m_Health <= 0)
	{
		GameServer()->SendBroadcast_Localization(GetOwner(), EBroadcastPriority::WEAPONSTATE, BROADCAST_DURATION_GAMEANNOUNCE,
			_("Shield was destroy!"),
			nullptr);
		GameWorld()->DestroyEntity(this);
		return;
	}

	if(!HasSecondPosition())
		return;

	const vec2 Pos2 = SecondPosition();

	for(TEntityPtr<CIcCharacter> p = GameWorld()->FindFirst<CIcCharacter>(); p; ++p)
	{
		if(p->IsHuman())
			continue;

		vec2 IntersectPos;
		closest_point_on_line(m_Pos, Pos2, p->GetPos(), IntersectPos);
		float Len = distance(p->GetPos(), IntersectPos);
		if(Len < p->GetProximityRadius() + BarrierRadius)
		{
			vec2 Vel = normalize(p->GetPos() - IntersectPos);
			p->SetVelocity(Vel);
		}
	}

	for(TEntityPtr<CSlimeEntity> pSlime = GameWorld()->FindFirst<CSlimeEntity>(); pSlime; ++pSlime)
	{
		vec2 IntersectPos;
		closest_point_on_line(m_Pos, Pos2, pSlime->m_Pos, IntersectPos);
		float Len = distance(pSlime->m_Pos, IntersectPos);

		if(Len < pSlime->GetProximityRadius() + BarrierRadius + 16.0f)
		{
			GameWorld()->DestroyEntity(pSlime);
			GameServer()->CreatePlayerSpawn(pSlime->m_Pos);
		}
	}
}

void CPoliceShield::Snap(int SnappingClient)
{
	if(!DoSnapForClient(SnappingClient))
		return;

	GameServer()->SnapLaserObject(CSnapContext(GameServer()->GetClientVersion(SnappingClient)), GetId().value(), m_Pos, SecondPosition(), Server()->Tick(), GetOwner());

	const CIcPlayer *pPlayer = GameController()->GetPlayer(SnappingClient);
	const bool AntiPing = pPlayer && pPlayer->GetAntiPingEnabled();
	if(AntiPing)
		return;

	{
		CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_GrenadeIds[0]);
		if(pObj)
		{
			pObj->m_X = (int)m_Pos.x;
			pObj->m_Y = (int)m_Pos.y;
			pObj->m_Type = WEAPON_GRENADE;
			pObj->m_VelX = 0;
			pObj->m_VelY = 0;
			pObj->m_StartTick = Server()->Tick();
		}
	}
	{
		CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_GrenadeIds[1]);
		if(pObj)
		{
			pObj->m_X = (int)SecondPosition().x;
			pObj->m_Y = (int)SecondPosition().y;
			pObj->m_Type = WEAPON_GRENADE;
			pObj->m_VelX = 0;
			pObj->m_VelY = 0;
			pObj->m_StartTick = Server()->Tick();
		}
	}

	GameController()->SendHammerDot(SecondPosition(), m_EndPointId);
}
