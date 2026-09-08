
#include "reviver-grenade.h"

#include <base/math.h>
#include <base/vmath.h>
#include <engine/shared/config.h>
#include <game/generated/protocol.h>
#include <game/infclass/damage_type.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/entities/growingexplosion.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/ic_gamecontroller.h>

int CReviverGrenade::EntityId{};

CReviverGrenade::CReviverGrenade(CGameContext *pGameContext, int Owner, vec2 Pos, vec2 Dir) :
	CIcEntity(pGameContext, EntityId, Pos, Owner)
{
	m_ActualPos = Pos;
	m_ActualDir = Dir;
	m_Direction = Dir;
	m_StartTick = Server()->Tick();
	m_LifeSpan = Config()->m_InfReviverGrenadeLifeSpan * Server()->TickSpeed();

	GameWorld()->InsertEntity(this);

	for(int i = 0; i < (int)(sizeof(m_aSnapId) / sizeof(m_aSnapId[0])); i++)
	{
		m_aSnapId[i] = Server()->SnapNewId().value();
	}
}

CReviverGrenade::~CReviverGrenade()
{
	for(int i = 0; i < (int)(sizeof(m_aSnapId) / sizeof(m_aSnapId[0])); i++)
	{
		Server()->SnapFreeId(m_aSnapId[i]);
	}
}

vec2 CReviverGrenade::GetPos(float Time)
{
	float Curvature = GameServer()->Tuning()->m_GrenadeCurvature;
	float Speed = GameServer()->Tuning()->m_GrenadeSpeed;

	return CalcPos(m_Pos, m_Direction, Curvature, Speed, Time);
}

void CReviverGrenade::TickPaused()
{
	m_StartTick++;
}

void CReviverGrenade::Tick()
{
	float Pt = (Server()->Tick() - m_StartTick - 1) / (float)Server()->TickSpeed();
	float Ct = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();
	vec2 PrevPos = GetPos(Pt);
	vec2 CurPos = GetPos(Ct);

	m_ActualPos = CurPos;
	m_ActualDir = normalize(CurPos - PrevPos);

	m_LifeSpan--;

	if(GameLayerClipped(CurPos))
	{
		GameWorld()->DestroyEntity(this);
		return;
	}

	CIcCharacter *pOwnerChar = GetOwnerCharacter();
	const bool IsInfected = pOwnerChar && pOwnerChar->IsInfected();
	CharacterFilter OnlyOtherTeamFilter = IsInfected ? CIcCharacter::GetHumansFilter() : CIcCharacter::GetInfectedFilter();
	CIcCharacter *pTargetChr = CIcCharacter::GetInstance(GameWorld()->IntersectCharacter(PrevPos, CurPos, 6.0f, CurPos, OnlyOtherTeamFilter));
	vec2 LastPos;
	int Collide = GameServer()->Collision()->IntersectLine(PrevPos, CurPos, nullptr, &LastPos);
	if(pTargetChr || Collide || m_LifeSpan <= 0)
	{
		Explode();
	}
}

void CReviverGrenade::Explode()
{
	new CGrowingExplosion(GameServer(), m_ActualPos, vec2(0.0f, -1.0f), GetOwner(), 7.5, EGrowingExplosionEffect::LOVE_INFECTED);

	GameController()->CreateExplosionDisk(m_ActualPos, 80.0f, 80.0f, 0, -1.0f, GetOwner(), EDamageType::REVIVER_GRENADE);
	GameServer()->CreateSound(m_ActualPos, SOUND_GRENADE_EXPLODE);

	for(TEntityPtr<CIcCharacter> pChr = GameWorld()->FindFirst<CIcCharacter>(); pChr; ++pChr)
	{
		if(pChr->IsHuman())
			continue;
		float Len = distance(pChr->GetPos(), m_ActualPos);
		if(Len < pChr->GetProximityRadius() + 80.0f)
		{
			pChr->SlowMotionEffect(Config()->m_InfReviverGrenadeSlowTime, GetOwner());
		}
	}

	GameWorld()->DestroyEntity(this);
}

void CReviverGrenade::Snap(int SnappingClient)
{
	float Ct = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();

	if(NetworkClipped(SnappingClient, GetPos(Ct)))
		return;

	CNetObj_Projectile *pProj = Server()->SnapNewItem<CNetObj_Projectile>(GetId().value());
	if(pProj)
	{
		pProj->m_X = (int)m_Pos.x;
		pProj->m_Y = (int)m_Pos.y;
		pProj->m_VelX = (int)(m_Direction.x * 100.0f);
		pProj->m_VelY = (int)(m_Direction.y * 100.0f);
		pProj->m_StartTick = m_StartTick;
		pProj->m_Type = WEAPON_GRENADE;
	}

	int Degres = Server()->Tick() * 4;
	for(int i = 0; i < (int)(sizeof(m_aSnapId) / sizeof(m_aSnapId[0])); i++)
	{
		vec2 Pos = GetPos(Ct) + (direction(Degres*pi/180) * 16.f);
		int SnappingClientVersion = GameServer()->GetClientVersion(SnappingClient);
		CSnapContext Context(SnappingClientVersion);
		GameServer()->SnapLaserObject(Context, m_aSnapId[i], Pos, Pos, Server()->Tick());
		Degres += 360 / (int)(sizeof(m_aSnapId) / sizeof(m_aSnapId[0]));
	}
}
