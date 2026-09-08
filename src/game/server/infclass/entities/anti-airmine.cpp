
#include "anti-airmine.h"

#include <base/math.h>
#include <base/vmath.h>
#include <engine/shared/config.h>
#include <game/generated/protocol.h>
#include <game/infclass/damage_type.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/classes/ic_playerclass.h>
#include <game/server/infclass/classes/humans/human.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/ic_gamecontroller.h>
#include <game/server/infclass/ic_player.h>

int CAntiAirMine::EntityId{};

CAntiAirMine::CAntiAirMine(CGameContext *pGameContext, vec2 Pos, int Owner) :
	CIcEntity(pGameContext, EntityId, Pos, Owner)
{
	GameWorld()->InsertEntity(this);
	m_StartTick = Server()->Tick();
	m_AttackNow = false;
	m_LifeSpan = Config()->m_InfAntiAirMineLifeSpan;
	m_Angle = 0;

	for(int i = 0; i < NUM_LASERS; i++)
	{
		m_LaserIds[i] = Server()->SnapNewId().value();
	}
	for(int i = 0; i < NUM_AMMOS; i++)
	{
		m_AmmoIds[i] = Server()->SnapNewId().value();
	}
}

CAntiAirMine::~CAntiAirMine()
{
	for(int i = 0; i < NUM_LASERS; i++)
	{
		Server()->SnapFreeId(m_LaserIds[i]);
	}
	for(int i = 0; i < NUM_AMMOS; i++)
	{
		Server()->SnapFreeId(m_AmmoIds[i]);
	}
}

void CAntiAirMine::Explode()
{
	float Radius = Config()->m_InfAntiAirMineRadius;
	GameController()->CreateExplosionDisk(m_Pos, Radius, Radius, Config()->m_InfAntiAirMineDamage,
		32.0f, GetOwner(), EDamageType::SCIOGIST_ANTI_AIRMINE);

	CIcCharacter *pOwnerChar = GetOwnerCharacter();
	if(pOwnerChar && pOwnerChar->GetPlayerClass() == EPlayerClass::Sciogist)
	{
		CInfClassHuman *pHuman = CInfClassHuman::GetInstance(pOwnerChar);
		if(pHuman)
		{
			pHuman->OnAntiAirMineExploded();
		}
	}
	GameWorld()->DestroyEntity(this);
}

void CAntiAirMine::Snap(int SnappingClient)
{
	if(NetworkClipped(SnappingClient))
		return;

	float Radius = Config()->m_InfAntiAirMineRadius;
	float Angle = m_Angle;

	const CIcPlayer *pPlayer = GameController()->GetPlayer(SnappingClient);
	const bool AntiPing = pPlayer && pPlayer->GetAntiPingEnabled();

	for(int i = 0; i < NUM_LASERS; i++)
	{
		vec2 EndPos = m_Pos + (direction(Angle * pi / 180) * Radius);

		int SnappingClientVersion = GameServer()->GetClientVersion(SnappingClient);
		CSnapContext Context(SnappingClientVersion);
		GameServer()->SnapLaserObject(Context, m_LaserIds[i], EndPos, m_Pos, 0, GetOwner(), -1);

		m_LaserPos[i] = EndPos;

		if(!AntiPing)
		{
			vec2 AmmoPos = m_Pos + (direction((Angle + 180 / NUM_LASERS) * pi / 180) * Radius);
			CNetObj_Projectile *pObj = Server()->SnapNewItem<CNetObj_Projectile>(m_AmmoIds[i]);
			if(pObj)
			{
				pObj->m_X = (int)AmmoPos.x;
				pObj->m_Y = (int)AmmoPos.y;
				pObj->m_VelX = 0;
				pObj->m_VelY = 0;
				pObj->m_StartTick = Server()->Tick() - 1;
				pObj->m_Type = WEAPON_SHOTGUN;
			}
		}
		Angle += 360 / NUM_LASERS;
	}
}

void CAntiAirMine::Tick()
{
	if(!m_AttackNow)
	{
		for(TEntityPtr<CIcCharacter> p = GameWorld()->FindFirst<CIcCharacter>(); p; ++p)
		{
			if(p->IsHuman())
				continue;
			if(!p->CanDie())
				continue;

			float Len = distance(p->GetPos(), m_Pos);
			if(Len < p->GetProximityRadius() + Config()->m_InfAntiAirMineRadius)
			{
				m_AttackNow = true;
			}
		}
	}
	else
	{
		for(TEntityPtr<CIcCharacter> p = GameWorld()->FindFirst<CIcCharacter>(); p; ++p)
		{
			if(p->IsHuman() && p->GetCid() != GetOwner())
				continue;
			if(!p->CanDie())
				continue;

			for(int i = 0; i < NUM_LASERS; i++)
			{
				vec2 IntersectPos;
				closest_point_on_line(m_Pos, m_LaserPos[i], p->GetPos(), IntersectPos);
				float Len = distance(p->GetPos(), IntersectPos);

				if(Len < p->GetProximityRadius())
				{
					float Radius = Config()->m_InfAntiAirMineRadius;
					int Damage = Config()->m_InfAntiAirMineDamage;
					GameController()->CreateExplosionDisk(m_Pos, Radius, Radius,
						Damage,
						0.0f, GetOwner(), EDamageType::SCIOGIST_ANTI_AIRMINE);
				}
			}
		}

		MovePlayer();
		m_Angle += Config()->m_InfAntiAirMineSpeed;
		m_LifeSpan--;
	}

	if(m_LifeSpan <= 0)
	{
		Explode();
	}
}

void CAntiAirMine::MovePlayer()
{
	for(TEntityPtr<CIcCharacter> p = GameWorld()->FindFirst<CIcCharacter>(); p; ++p)
	{
		if(p->IsHuman())
			continue;
		int Len = distance(p->GetPos(), m_Pos);
		if(Len < p->GetProximityRadius() + Config()->m_InfAntiAirMineRadius)
		{
			vec2 Dir = normalize(m_Pos - p->GetPos());
			p->SaturateVelocity(Dir * 8.0f, 100.0f);
		}
	}
}

void CAntiAirMine::TickPaused()
{
	++m_StartTick;
}
