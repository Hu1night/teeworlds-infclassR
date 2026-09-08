#include "slime-entity.h"

#include <base/math.h>
#include <base/vmath.h>
#include <game/generated/protocol.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/entities/slug-slime.h>

int CSlimeEntity::EntityId{};

CSlimeEntity::CSlimeEntity(CGameContext *pGameContext, int Owner, vec2 Pos, vec2 Dir) :
	CIcEntity(pGameContext, EntityId, Pos, Owner)
{
	m_ActualPos = Pos;
	m_ActualDir = Dir;
	m_Direction = Dir;
	m_StartTick = Server()->Tick();

	GameWorld()->InsertEntity(this);
}

vec2 CSlimeEntity::GetPos(float Time)
{
	float Curvature = 3.25f;
	float Speed = 2000.0f;

	return CalcPos(m_Pos, m_Direction, Curvature, Speed, Time);
}

void CSlimeEntity::TickPaused()
{
	m_StartTick++;
}

void CSlimeEntity::Tick()
{
	float Pt = (Server()->Tick() - m_StartTick - 1) / (float)Server()->TickSpeed();
	float Ct = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();
	vec2 PrevPos = GetPos(Pt);
	vec2 CurPos = GetPos(Ct);

	m_ActualPos = CurPos;
	m_ActualDir = normalize(CurPos - PrevPos);

	if(GameLayerClipped(CurPos))
	{
		GameWorld()->DestroyEntity(this);
		return;
	}

	int Collide = GameServer()->Collision()->IntersectLine(PrevPos, CurPos, nullptr, &m_LastPos);
	if(Collide)
	{
		Explode();
	}
}

void CSlimeEntity::Collision()
{
	// Bounce logic kept for reference; the slime explodes on collision instead
}

void CSlimeEntity::Snap(int SnappingClient)
{
	if(NetworkClipped(SnappingClient, m_ActualPos))
		return;

	float t = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();
	vec2 Pos = GetPos(t);

	GameServer()->SnapPickup(CSnapContext(GameServer()->GetClientVersion(SnappingClient)), GetId().value(), Pos, POWERUP_HEALTH, 0);
}

void CSlimeEntity::Explode()
{
	float t = (Server()->Tick() - m_StartTick - 1.5f) / (float)Server()->TickSpeed();
	new CSlugSlime(GameServer(), GetPos(t), GetOwner());

	GameServer()->SendHitSound(GetOwner());

	GameWorld()->DestroyEntity(this);
}
