
#include "sciogist-grenade.h"

#include <base/math.h>
#include <base/vmath.h>
#include <engine/shared/config.h>
#include <game/generated/protocol.h>
#include <game/infclass/damage_type.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/classes/humans/human.h>
#include <game/server/infclass/entities/elastic-hole.h>
#include <game/server/infclass/entities/growingexplosion.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/ic_gamecontroller.h>

int CSciogistGrenade::EntityId{};

CSciogistGrenade::CSciogistGrenade(CGameContext *pGameContext, int Owner, vec2 Pos, vec2 Dir) :
	CIcEntity(pGameContext, EntityId, Pos, Owner)
{
	m_Direction = Dir;
	m_ActualDir = Dir;
	m_StartTick = Server()->Tick();
	GameWorld()->InsertEntity(this);
}

void CSciogistGrenade::Explode()
{
	GameController()->CreateExplosion(m_ActualPos, GetOwner(), EDamageType::SCIOGIST_GRENADE);
	GameServer()->CreateSound(m_ActualPos, SOUND_GRENADE_EXPLODE);

	CInfClassHuman *pOwnerHuman = CInfClassHuman::GetInstance(GetOwnerCharacter());
	if(pOwnerHuman && pOwnerHuman->GetPlayerClass() == EPlayerClass::Sciogist)
	{
		pOwnerHuman->OnSciogistGrenadeExploded(m_ActualPos);
	}
	GameWorld()->DestroyEntity(this);
}

void CSciogistGrenade::Tick()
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

	CIcCharacter *pOwnerChar = GetOwnerCharacter();
	const bool IsInfected = pOwnerChar && pOwnerChar->IsInfected();
	CharacterFilter OnlyOtherTeamFilter = IsInfected ? CIcCharacter::GetHumansFilter() : CIcCharacter::GetInfectedFilter();
	CIcCharacter *pTargetChr = CIcCharacter::GetInstance(GameWorld()->IntersectCharacter(PrevPos, CurPos, 6.0f, CurPos, OnlyOtherTeamFilter));
	vec2 LastPos;
	int Collide = GameServer()->Collision()->IntersectLine(PrevPos, CurPos, nullptr, &LastPos);
	if(pTargetChr || Collide)
	{
		Explode();
	}
}

void CSciogistGrenade::TickPaused()
{
	m_StartTick++;
}

vec2 CSciogistGrenade::GetPos(float Time)
{
	float Curvature = 7.0f;
	float Speed = 1000.0f;

	return CalcPos(m_Pos, m_Direction, Curvature, Speed, Time);
}

void CSciogistGrenade::Snap(int SnappingClient)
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
}
