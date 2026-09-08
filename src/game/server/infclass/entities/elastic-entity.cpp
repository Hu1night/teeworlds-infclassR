
#include "elastic-entity.h"

#include <base/math.h>
#include <base/vmath.h>
#include <engine/shared/config.h>
#include <game/generated/protocol.h>
#include <game/infclass/damage_type.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/entities/ic_laser.h>
#include <game/server/infclass/ic_gamecontroller.h>
#include <game/server/infclass/ic_player.h>

int CElasticEntity::EntityId{};

CElasticEntity::CElasticEntity(CGameContext *pGameContext, vec2 CenterPos, vec2 Dir, int OwnerClientID) :
	CIcEntity(pGameContext, EntityId, CenterPos, OwnerClientID)
{
	GameWorld()->InsertEntity(this);
	m_DetectionRadius = 60.0f;
	m_StartTick = Server()->Tick();
	m_Direction = Dir;
	m_ActualDir = Dir;
	m_Damage = 3;
	m_Radius = Config()->m_InfElasticEntityRadius;
	m_LifeSpan = Config()->m_InfElasticEntityLifeSpan * Server()->TickSpeed();
	m_StartGrowingTick = Server()->Tick();
	m_CollisionNum = 0;

	for(int i = 0; i < NUM_IDS; i++)
	{
		m_Ids[i] = Server()->SnapNewId().value();
	}
	for(int i = 0; i < NUM_PARTICLES; i++)
	{
		m_ParticleIds[i] = Server()->SnapNewId().value();
	}
}

CElasticEntity::~CElasticEntity()
{
	for(int i = 0; i < NUM_PARTICLES; i++)
	{
		Server()->SnapFreeId(m_ParticleIds[i]);
	}
	for(int i = 0; i < NUM_IDS; i++)
	{
		Server()->SnapFreeId(m_Ids[i]);
	}
}

void CElasticEntity::Explode()
{
	GameController()->CreateExplosion(m_ActualPos, GetOwner(), EDamageType::ELASTIC_ENTITY);
	GameServer()->CreateSound(m_ActualPos, SOUND_GRENADE_EXPLODE);

	int Degrees = 0;
	for(int i = 0; i < NUM_IDS; i++)
	{
		vec2 DirPos = m_ActualPos + (direction(Degrees * pi / 180) * 2);
		vec2 Dir = normalize(DirPos - m_ActualPos);
		vec2 StartPos = DirPos + Dir * -3.0f;
		CIcLaser *pLaser = new CIcLaser(GameServer(), StartPos, Dir, 200.0f, GetOwner(), 8, EInfclassWeapon::CATAPULT_LASER);
		pLaser->DoBounce();
		Degrees += 360 / NUM_IDS;
	}

	GameWorld()->DestroyEntity(this);
}

vec2 CElasticEntity::GetPos(float Time)
{
	float Curvature = 3.25f;
	float Speed = 1500.0f;

	return CalcPos(m_Pos, m_Direction, Curvature, Speed, Time);
}

void CElasticEntity::TickPaused()
{
	m_StartTick++;
}

void CElasticEntity::Collision(bool Down)
{
	GameController()->CreateExplosion(m_LastPos, GetOwner(), EDamageType::ELASTIC_ENTITY);

	float Pt = (Server()->Tick() - m_StartTick - 1) / (float)Server()->TickSpeed();
	float Ct = (Server()->Tick() - m_StartTick) / (float)Server()->TickSpeed();
	vec2 PrevPos = GetPos(Pt);
	vec2 CurPos = GetPos(Ct);

	if(Down)
		m_CollisionNum++;

	vec2 CollisionPos;
	CollisionPos.x = m_LastPos.x;
	CollisionPos.y = CurPos.y;
	int CollideY = GameServer()->Collision()->IntersectLine(PrevPos, CollisionPos, nullptr, nullptr);
	CollisionPos.x = CurPos.x;
	CollisionPos.y = m_LastPos.y;
	int CollideX = GameServer()->Collision()->IntersectLine(PrevPos, CollisionPos, nullptr, nullptr);

	m_Pos = m_LastPos;
	m_ActualPos = m_Pos;
	vec2 Vel;
	Vel.x = m_Direction.x;
	Vel.y = m_Direction.y + 2 * 3.25f / 10000 * Ct * 1500.0f;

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

	m_Direction.x *= (Down ? 100 : 175 - 50) / 100.0f;
	m_Direction.y *= (Down ? 100 : 175 - 50) / 100.0f;
	m_StartTick = Server()->Tick();

	m_ActualDir = normalize(m_Direction);
}

void CElasticEntity::Tick()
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

	for(TEntityPtr<CIcCharacter> pChr = GameWorld()->FindFirst<CIcCharacter>(); pChr; ++pChr)
	{
		if(pChr->IsHuman())
			continue;
		float Len = distance(pChr->GetPos(), m_ActualPos);
		if(Len < pChr->GetProximityRadius() + m_Radius)
		{
			vec2 Vel = normalize(pChr->GetPos() - m_ActualPos);
			pChr->SaturateVelocity(pChr->Velocity() + Vel * 8.0f, 200.0f);
			pChr->TakeDamage(vec2(0.0f, 0.0f), Config()->m_InfElasticEntityDamage, GetOwner(), EDamageType::ELASTIC_ENTITY);
		}
	}

	int Collide = GameServer()->Collision()->IntersectLine(PrevPos, CurPos, nullptr, &m_LastPos);
	if(Collide)
	{
		Collision();
	}

	if(m_LifeSpan <= 0 || m_CollisionNum >= Config()->m_InfElasticEntityCheckNum)
	{
		Explode();
	}
	else
	{
		m_LifeSpan--;
	}
}

void CElasticEntity::Snap(int SnappingClient)
{
	if(NetworkClipped(SnappingClient, m_ActualPos))
		return;

	int Degrees = 0;

	for(int i = 0; i < NUM_IDS; i++)
	{
		vec2 StartPos = m_ActualPos + (direction(Degrees * pi / 180) * m_Radius);
		Degrees += 360 / NUM_IDS;
		vec2 EndPos = m_ActualPos + (direction(Degrees * pi / 180) * m_Radius);
		int SnappingClientVersion = GameServer()->GetClientVersion(SnappingClient);
		CSnapContext Context(SnappingClientVersion);
		GameServer()->SnapLaserObject(Context, m_Ids[i], EndPos, StartPos, Server()->Tick());
	}

	const CIcPlayer *pPlayer = GameController()->GetPlayer(SnappingClient);
	const bool AntiPing = pPlayer && pPlayer->GetAntiPingEnabled();
	if(AntiPing)
		return;

	for(int i = 0; i < NUM_PARTICLES; i++)
	{
		float RandomRadius = random_float() * (m_Radius - 4.0f);
		float RandomAngle = 2.0f * pi * random_float();
		vec2 ParticlePos = m_ActualPos + vec2(RandomRadius * cos(RandomAngle), RandomRadius * sin(RandomAngle));

		CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_ParticleIds[i]);
		if(pObj)
		{
			pObj->m_X = (int)ParticlePos.x;
			pObj->m_Y = (int)ParticlePos.y;
			pObj->m_VelX = (int)(m_Direction.x * 100.0f);
			pObj->m_VelY = (int)(m_Direction.y * 100.0f);
			pObj->m_StartTick = Server()->Tick();
			pObj->m_Type = WEAPON_HAMMER;
		}
	}
}
