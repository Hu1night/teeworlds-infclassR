#include "ic_gamecontroller.h"

#include <game/server/infclass/entities/anti-airmine.h>
#include <game/server/infclass/entities/artillery-grenade.h>
#include <game/server/infclass/entities/artillery-laser.h>
#include <game/server/infclass/entities/biologist-mine.h>
#include <game/server/infclass/entities/bouncing-bullet.h>
#include <game/server/infclass/entities/control-point.h>
#include <game/server/infclass/entities/elastic-entity.h>
#include <game/server/infclass/entities/elastic-grenade.h>
#include <game/server/infclass/entities/elastic-hole.h>
#include <game/server/infclass/entities/engineer-wall.h>
#include <game/server/infclass/entities/flyingpoint.h>
#include <game/server/infclass/entities/freeze-mine.h>
#include <game/server/infclass/entities/growingexplosion.h>
#include <game/server/infclass/entities/heal-boom.h>
#include <game/server/infclass/entities/healing_particle.h>
#include <game/server/infclass/entities/hero-flag.h>
#include <game/server/infclass/entities/ic_door.h>
#include <game/server/infclass/entities/ic_projectile.h>
#include <game/server/infclass/entities/laser-teleport.h>
#include <game/server/infclass/entities/looper-wall.h>
#include <game/server/infclass/entities/merc-bomb.h>
#include <game/server/infclass/entities/plasma.h>
#include <game/server/infclass/entities/police-shield.h>
#include <game/server/infclass/entities/portal.h>
#include <game/server/infclass/entities/reviver-grenade.h>
#include <game/server/infclass/entities/scatter-grenade.h>
#include <game/server/infclass/entities/scientist-mine.h>
#include <game/server/infclass/entities/sciogist-grenade.h>
#include <game/server/infclass/entities/slime-entity.h>
#include <game/server/infclass/entities/slug-slime.h>
#include <game/server/infclass/entities/soldier-bomb.h>
#include <game/server/infclass/entities/superweapon-indicator.h>
#include <game/server/infclass/entities/turret.h>
#include <game/server/infclass/entities/white-hole.h>

void CIcGameController::RegisterEntityTypes()
{
	GameWorld()->RegisterEntityType<CAntiAirMine>();
	GameWorld()->RegisterEntityType<CArtilleryGrenade>();
	GameWorld()->RegisterEntityType<CArtilleryLaser>();
	GameWorld()->RegisterEntityType<CBiologistMine>();
	GameWorld()->RegisterEntityType<CBouncingBullet>();
	GameWorld()->RegisterEntityType<CControlPoint>();
	GameWorld()->RegisterEntityType<CDoor>();
	GameWorld()->RegisterEntityType<CElasticEntity>();
	GameWorld()->RegisterEntityType<CElasticGrenade>();
	GameWorld()->RegisterEntityType<CElasticHole>();
	GameWorld()->RegisterEntityType<CEngineerWall>();
	GameWorld()->RegisterEntityType<CFlyingPoint>();
	GameWorld()->RegisterEntityType<CFreezeMine>();
	GameWorld()->RegisterEntityType<CGrowingExplosion>();
	GameWorld()->RegisterEntityType<CHealBoom>();
	GameWorld()->RegisterEntityType<CHealingParticle>();
	GameWorld()->RegisterEntityType<CHeroFlag>();
	GameWorld()->RegisterEntityType<CIcProjectile>();
	GameWorld()->RegisterEntityType<CLaserTeleport>();
	GameWorld()->RegisterEntityType<CLooperWall>();
	GameWorld()->RegisterEntityType<CMercenaryBomb>();
	GameWorld()->RegisterEntityType<CPlasma>();
	GameWorld()->RegisterEntityType<CPoliceShield>();
	GameWorld()->RegisterEntityType<CPortal>();
	GameWorld()->RegisterEntityType<CReviverGrenade>();
	GameWorld()->RegisterEntityType<CScatterGrenade>();
	GameWorld()->RegisterEntityType<CScientistMine>();
	GameWorld()->RegisterEntityType<CSciogistGrenade>();
	GameWorld()->RegisterEntityType<CSlimeEntity>();
	GameWorld()->RegisterEntityType<CSlugSlime>();
	GameWorld()->RegisterEntityType<CSoldierBomb>();
	GameWorld()->RegisterEntityType<CSuperWeaponIndicator>();
	GameWorld()->RegisterEntityType<CTurret>();
	GameWorld()->RegisterEntityType<CWhiteHole>();
}

void CIcGameController::DestroyChildEntities(int OwnerId)
{
	const bool KeepWhatPossible = (GetRoundType() == ERoundType::Survival) && HardMode();

	const int InfCEntities[] = {
		CGameWorld::ENTTYPE_PICKUP,
		CGameWorld::ENTTYPE_LASER,

		CAntiAirMine::EntityId,
		CArtilleryLaser::EntityId,
		CArtilleryGrenade::EntityId,
		CBiologistMine::EntityId,
		CBouncingBullet::EntityId,
		CElasticEntity::EntityId,
		CElasticGrenade::EntityId,
		CElasticHole::EntityId,
		CEngineerWall::EntityId,
		CFlyingPoint::EntityId,
		CFreezeMine::EntityId,
		CGrowingExplosion::EntityId,
		CHealBoom::EntityId,
		CHealingParticle::EntityId,
		CHeroFlag::EntityId,
		CIcProjectile::EntityId,
		CLaserTeleport::EntityId,
		CLooperWall::EntityId,
		CMercenaryBomb::EntityId,
		CPlasma::EntityId,
		CPoliceShield::EntityId,
		CPortal::EntityId,
		CReviverGrenade::EntityId,
		CScatterGrenade::EntityId,
		CScientistMine::EntityId,
		CSciogistGrenade::EntityId,
		CSlimeEntity::EntityId,
		CSlugSlime::EntityId,
		CSoldierBomb::EntityId,
		CSuperWeaponIndicator::EntityId,
		CTurret::EntityId,
		CWhiteHole::EntityId,
	};

	const icArray<int, 32> aKeepTypes = {
		CBiologistMine::EntityId,
		CBouncingBullet::EntityId,
		CEngineerWall::EntityId,
		CGrowingExplosion::EntityId,
		CHealingParticle::EntityId,
		CLooperWall::EntityId,
		CMercenaryBomb::EntityId,
		CPortal::EntityId,
		CScientistMine::EntityId,
		CSlugSlime::EntityId,
		CTurret::EntityId,
		CWhiteHole::EntityId,
	};

	for(const auto EntityType : InfCEntities)
	{
		if(KeepWhatPossible && aKeepTypes.Contains(EntityType))
			continue;

		for(CIcEntity *p = (CIcEntity *)GameWorld()->FindFirst(EntityType); p; p = (CIcEntity *)p->TypeNext())
		{
			if(p->GetOwner() != OwnerId)
				continue;

			GameServer()->m_World.DestroyEntity(p);
		}
	}
}
