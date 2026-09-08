
#include "heal-boom.h"

#include <base/math.h>
#include <base/vmath.h>
#include <engine/shared/config.h>
#include <game/generated/protocol.h>
#include <game/infclass/damage_type.h>
#include <game/server/gamecontext.h>
#include <game/server/infclass/entities/ic_character.h>
#include <game/server/infclass/ic_gamecontroller.h>
#include <game/server/infclass/ic_player.h>

int CHealBoom::EntityId{};

CHealBoom::CHealBoom(CGameContext *pGameContext, vec2 CenterPos, int OwnerClientID) :
	CIcEntity(pGameContext, EntityId, CenterPos, OwnerClientID)
{
	GameWorld()->InsertEntity(this);
	m_StartTick = Server()->Tick();
	m_MaxRadius = Config()->m_InfHealBoomRadius;
	m_Radius = 0;
	m_LifeSpan = Config()->m_InfHealBoomLifeSpan * Server()->TickSpeed();
	m_HealNum = 0;
	for(int i = 0; i < NUM_LASERS; i++)
	{
		m_Ids[i] = Server()->SnapNewId().value();
	}
}

CHealBoom::~CHealBoom()
{
	for(int i = 0; i < NUM_LASERS; i++)
	{
		Server()->SnapFreeId(m_Ids[i]);
	}
}

void CHealBoom::Tick()
{
	CIcCharacter *pOwnerChar = GetOwnerCharacter();
	if(!pOwnerChar || pOwnerChar->IsHuman() == false)
	{
		GameWorld()->DestroyEntity(this);
		return;
	}

	if(m_Radius > m_MaxRadius)
	{
		m_Radius = m_MaxRadius;
	}
	else
	{
		m_Radius += 2;
	}

	if(m_LifeSpan <= 0)
	{
		m_Radius -= 2;
	}
	else
	{
		m_LifeSpan--;
	}

	int ZombieCount = GameController()->GetInfectedCount();
	for(TEntityPtr<CIcCharacter> pChr = GameWorld()->FindFirst<CIcCharacter>(); pChr; ++pChr)
	{
		if(pChr->IsHuman())
			continue;
		if(!pChr->CanDie())
			continue;

		float Len = distance(pChr->GetPos(), m_Pos);
		if(Len < pChr->GetProximityRadius() + m_Radius && ZombieCount > 5)
		{
			EPlayerClass PreviousClass = pChr->GetPlayer()->GetPreviousHumanClass();
			if(PreviousClass == EPlayerClass::Invalid)
				PreviousClass = EPlayerClass::Medic;
			pChr->GetPlayer()->SetClass(PreviousClass);
			if(pChr->GetPlayer()->GetCharacter())
			{
				pChr->GetPlayer()->GetCharacter()->SetHealthArmor(1, 0);
				pChr->TryUnfreeze();
				GameServer()->SendChatTarget_Localization(-1, CHATCATEGORY_DEFAULT, _("Reviver {str:ReviverName}'s heal boom revived {str:PlayerName}"),
					"ReviverName", Server()->ClientName(GetOwner()),
					"PlayerName", Server()->ClientName(pChr->GetCid()));
				m_HealNum++;
			}
		}
		if(m_HealNum == Config()->m_InfHealBoomMaxHeal || ZombieCount < 5)
		{
			break;
		}
	}

	if(m_Radius < 0 || m_HealNum == Config()->m_InfHealBoomMaxHeal || ZombieCount < 5)
	{
		GameController()->CreateExplosion(m_Pos, GetOwner(), EDamageType::HEAL_BOOM);
		GameServer()->CreateSound(m_Pos, SOUND_GRENADE_EXPLODE);
		GameWorld()->DestroyEntity(this);
	}
}

void CHealBoom::TickPaused()
{
	++m_StartTick;
}

void CHealBoom::Snap(int SnappingClient)
{
	if(NetworkClipped(SnappingClient, m_Pos))
		return;

	for(int i = 0; i < NUM_LASERS; i++)
	{
		float RandomRadius = random_float() * (m_Radius - 4.0f);
		float RandomAngle = 2.0f * pi * random_float();
		vec2 LaserPos = m_Pos + vec2(RandomRadius * cos(RandomAngle), RandomRadius * sin(RandomAngle));
		GameController()->SendHammerDot(LaserPos, m_Ids[i]);
	}
}
