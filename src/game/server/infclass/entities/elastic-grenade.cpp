
#include "elastic-grenade.h"

#include <base/math.h>
#include <base/vmath.h>
#include <engine/shared/config.h>
#include <game/generated/protocol.h>
#include <game/infclass/damage_type.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/ic_gamecontroller.h>

int CElasticGrenade::EntityId{};

CElasticGrenade::CElasticGrenade(CGameContext *pGameContext, int Owner, int Weapon, vec2 Pos, vec2 Dir) :
	CIcEntity(pGameContext, EntityId, Pos, Owner)
{
	m_ActualPos = Pos;
	m_ActualDir = Dir;
	m_Direction = Dir;
	m_Weapon = Weapon;
	m_CollisionNum = 0;
	m_LifeSpan = Config()->m_InfElasticGrenadeLifeSpan * Server()->TickSpeed();
	m_StartTick = Server()->Tick();

	GameWorld()->InsertEntity(this);
}

vec2 CElasticGrenade::GetPos(float Time)
{
	float Curvature = GameServer()->Tuning()->m_GrenadeCurvature;
	float Speed = GameServer()->Tuning()->m_GrenadeSpeed;

	return CalcPos(m_Pos, m_Direction, Curvature, Speed, Time);
}

void CElasticGrenade::TickPaused()
{
	m_StartTick++;
}

void CElasticGrenade::Tick()
{
	CIcCharacter *pOwnerChar = GetOwnerCharacter();
	if(!pOwnerChar || !pOwnerChar->IsHuman())
	{
		GameWorld()->DestroyEntity(this);
		return;
	}

	float Pt = (Server()->Tick() - m_StartTick - 1) / (float)Server()->TickSpeed();
	float Ct = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();
	vec2 PrevPos = GetPos(Pt);
	vec2 CurPos = GetPos(Ct);

	m_ActualPos = CurPos;
	m_ActualDir = normalize(CurPos - PrevPos);

	m_LifeSpan--;

	for(TEntityPtr<CIcCharacter> pChr = GameWorld()->FindFirst<CIcCharacter>(); pChr; ++pChr)
	{
		if(pChr->IsHuman())
			continue;
		float Len = distance(pChr->GetPos(), m_ActualPos);
		if(Len < pChr->GetProximityRadius())
		{
			Explode();
			return;
		}
	}

	if(GameLayerClipped(CurPos))
	{
		GameWorld()->DestroyEntity(this);
		return;
	}

	vec2 LastPos;
	int Collide = GameServer()->Collision()->IntersectLine(PrevPos, CurPos, nullptr, &LastPos);
	if(Collide)
	{
		m_CollisionNum++;
		vec2 CollisionPos;
		CollisionPos.x = LastPos.x;
		CollisionPos.y = CurPos.y;
		int CollideY = GameServer()->Collision()->IntersectLine(PrevPos, CollisionPos, nullptr, nullptr);
		CollisionPos.x = CurPos.x;
		CollisionPos.y = LastPos.y;
		int CollideX = GameServer()->Collision()->IntersectLine(PrevPos, CollisionPos, nullptr, nullptr);

		m_Pos = LastPos;
		m_ActualPos = m_Pos;
		vec2 Vel;
		Vel.x = m_Direction.x;
		Vel.y = m_Direction.y + 2 * GameServer()->Tuning()->m_GrenadeCurvature / 10000 * Ct * GameServer()->Tuning()->m_GrenadeSpeed;

		if(CollideX && !CollideY)
		{
			m_Direction.x = -Vel.x;
			m_Direction.y = Vel.y;
		}
		else if(!CollideX && CollideY)
		{
			m_Direction.x = Vel.x;
			m_Direction.y = -Vel.y;
		}
		else
		{
			m_Direction.x = -Vel.x;
			m_Direction.y = -Vel.y;
		}
		m_LifeSpan = Config()->m_InfElasticGrenadeLifeSpan * Server()->TickSpeed();

		m_Direction.x *= (100 - 50) / 100.0f;
		m_Direction.y *= (100 - 50) / 100.0f;
		m_StartTick = Server()->Tick();

		m_ActualDir = normalize(m_Direction);
	}

	if(m_LifeSpan <= 0 || m_CollisionNum >= Config()->m_InfElasticGrenadeCheckNum)
	{
		Explode();
	}
}

void CElasticGrenade::FillInfo(CNetObj_Projectile *pProj)
{
	pProj->m_X = (int)m_Pos.x;
	pProj->m_Y = (int)m_Pos.y;
	pProj->m_VelX = (int)(m_Direction.x * 100.0f);
	pProj->m_VelY = (int)(m_Direction.y * 100.0f);
	pProj->m_StartTick = m_StartTick;
	pProj->m_Type = WEAPON_GRENADE;
}

void CElasticGrenade::Snap(int SnappingClient)
{
	float Ct = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();

	if(NetworkClipped(SnappingClient, GetPos(Ct)))
		return;

	CNetObj_Projectile *pProj = Server()->SnapNewItem<CNetObj_Projectile>(GetId().value());
	if(pProj)
		FillInfo(pProj);
}

void CElasticGrenade::Explode()
{
	GameController()->CreateExplosion(m_ActualPos, GetOwner(), EDamageType::ELASTIC_GRENADE);
	GameServer()->CreateSound(m_ActualPos, SOUND_GRENADE_EXPLODE);

	GameWorld()->DestroyEntity(this);
}
