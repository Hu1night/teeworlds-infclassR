
#include "elastic-hole.h"

#include <base/math.h>
#include <base/vmath.h>
#include <engine/shared/config.h>
#include <game/generated/protocol.h>
#include <game/infclass/damage_type.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/entities/growingexplosion.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/classes/humans/human.h>
#include <game/server/infclass/ic_gamecontroller.h>
#include <game/server/infclass/ic_player.h>

int CElasticHole::EntityId{};

CElasticHole::CElasticHole(CGameContext *pGameContext, vec2 CenterPos, int OwnerClientID, bool IsExplode, float MaxRadius) :
	CIcEntity(pGameContext, EntityId, CenterPos, OwnerClientID)
{
	GameWorld()->InsertEntity(this);
	m_StartTick = Server()->Tick();
	m_MaxRadius = MaxRadius;
	m_IsExplode = IsExplode;
	m_Radius = 0;
	m_LifeSpan = Config()->m_InfElasticHoleLifeSpan * Server()->TickSpeed();

	for(int i = 0; i < NUM_IDS; i++)
	{
		m_Ids[i] = Server()->SnapNewId().value();
	}
	for(int i = 0; i < NUM_PARTICLES; i++)
	{
		m_ParticleIds[i] = Server()->SnapNewId().value();
	}
	for(int i = 0; i < NUM_AMMO; i++)
	{
		m_AmmoIds[i] = Server()->SnapNewId().value();
	}
	CIcCharacter *pChr = GetOwnerCharacter();
	CInfClassHuman *pHuman = CInfClassHuman::GetInstance(pChr);
	if(pHuman)
	{
		pHuman->OnElasticHoleSpawned();
	}
}

CElasticHole::~CElasticHole()
{
	for(int i = 0; i < NUM_PARTICLES; i++)
	{
		Server()->SnapFreeId(m_ParticleIds[i]);
	}
	for(int i = 0; i < NUM_IDS; i++)
	{
		Server()->SnapFreeId(m_Ids[i]);
	}
	for(int i = 0; i < NUM_AMMO; i++)
	{
		Server()->SnapFreeId(m_AmmoIds[i]);
	}
}

void CElasticHole::Explode()
{
	new CGrowingExplosion(GameServer(), m_Pos, vec2(0.0, 0.0), GetOwner(), (int)(m_MaxRadius / 32 * 7), EDamageType::ELASTIC_HOLE);
	GameServer()->CreateSound(m_Pos, SOUND_GRENADE_EXPLODE);

	GameWorld()->DestroyEntity(this);
}

void CElasticHole::Tick()
{
	if(m_Radius > m_MaxRadius)
	{
		m_Radius = m_MaxRadius;
	}
	else
	{
		m_Radius += 2;
	}

	m_LifeSpan--;

	for(TEntityPtr<CIcCharacter> pChr = GameWorld()->FindFirst<CIcCharacter>(); pChr; ++pChr)
	{
		if(pChr->IsHuman())
			continue;
		float Len = distance(pChr->GetPos(), m_Pos);
		if(Len < pChr->GetProximityRadius() + m_Radius)
		{
			vec2 Vel = normalize(pChr->GetPos() - m_Pos);
			pChr->SetVelocity(pChr->Velocity() + Vel * 8.0f);
		}
	}

	if(m_LifeSpan <= 0 || m_Radius >= m_MaxRadius)
	{
		m_Radius -= 2;
		if(m_Radius < 0)
		{
			if(m_IsExplode)
			{
				Explode();
			}
			else
			{
				GameController()->CreateExplosion(m_Pos, GetOwner(), EDamageType::ELASTIC_HOLE);
				GameServer()->CreateSound(m_Pos, SOUND_GRENADE_EXPLODE);
				GameWorld()->DestroyEntity(this);
			}
		}
	}
}

void CElasticHole::TickPaused()
{
	++m_StartTick;
}

void CElasticHole::Snap(int SnappingClient)
{
	if(NetworkClipped(SnappingClient, m_Pos))
		return;

	const CIcPlayer *pPlayer = GameController()->GetPlayer(SnappingClient);
	const bool AntiPing = pPlayer && pPlayer->GetAntiPingEnabled();

	int Degrees = 0;

	for(int i = 0; i < NUM_IDS; i++)
	{
		vec2 StartPos = m_Pos + (direction(Degrees * pi / 180) * m_Radius);
		Degrees += 360 / NUM_IDS;
		vec2 EndPos = m_Pos + (direction(Degrees * pi / 180) * m_Radius);
		int SnappingClientVersion = GameServer()->GetClientVersion(SnappingClient);
		CSnapContext Context(SnappingClientVersion);
		GameServer()->SnapLaserObject(Context, m_Ids[i], EndPos, StartPos, Server()->Tick());
	}

	if(!AntiPing)
	{
		for(int i = 0; i < NUM_PARTICLES; i++)
		{
			float RandomRadius = random_float() * (m_Radius - 4.0f);
			float RandomAngle = 2.0f * pi * random_float();
			vec2 ParticlePos = m_Pos + vec2(RandomRadius * cos(RandomAngle), RandomRadius * sin(RandomAngle));

			CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_ParticleIds[i]);
			if(pObj)
			{
				pObj->m_X = (int)ParticlePos.x;
				pObj->m_Y = (int)ParticlePos.y;
				pObj->m_VelX = 0;
				pObj->m_VelY = 0;
				pObj->m_StartTick = Server()->Tick();
				pObj->m_Type = WEAPON_HAMMER;
			}
		}

		CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_AmmoIds[4]);
		if(pObj)
		{
			pObj->m_X = (int)m_Pos.x;
			pObj->m_Y = (int)m_Pos.y;
			pObj->m_VelX = 0;
			pObj->m_VelY = 0;
			pObj->m_StartTick = Server()->Tick() - 1;
			pObj->m_Type = WEAPON_GRENADE;
		}

		int Angle = 0;
		for(int i = 0; i < 4; i++)
		{
			vec2 Pos = m_Pos + (direction(Angle * pi / 180) * m_Radius);
			CNetObj_Projectile *pAmmo = Server()->SnapNewItem<CNetObj_Projectile>(m_AmmoIds[i]);
			if(pAmmo)
			{
				pAmmo->m_X = (int)Pos.x;
				pAmmo->m_Y = (int)Pos.y;
				pAmmo->m_VelX = 0;
				pAmmo->m_VelY = 0;
				pAmmo->m_StartTick = Server()->Tick() - 1;
				pAmmo->m_Type = WEAPON_GRENADE;
			}
			Angle += 90;
		}
	}
}
