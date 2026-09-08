#include "weapons.h"

#include <base/tl/ic_enum.h>

static const char *gs_aInfclassWeaponNames[] = {
	"none",
	"hammer",
	"gun",
	"shotgun",
	"grenade",
	"laser",
	"ninja",
	"engineer_laser",
	"survival_no_hook_gun",
	"sniper_rifle",
	"soldier_grenade",
	"teleport_gun",
	"explosive_laser",
	"healing_grenade",
	"reviving_laser",
	"medic_shotgun",
	"laser_turret",
	"plasma_turret",
	"hero_grenade",
	"hero_laser",
	"hero_shotgun",
	"ricochet_shotgun",
	"biologist_mine_las",
	"biologist_grenade",
	"looper_laser",
	"looper_grenade",
	"ninja_katana",
	"ninja_grenade",
	"mercenary_gun",
	"poison_grenade",
	"mercenary_upgrade_",
	"blinding_laser",
	"tranquilizer_rifle",
	"artillery_shotgun",
	"artillery_grenade",
	"artillery_laser",
	"sciogist_hammer",
	"sciogist_grenade",
	"sciogist_shotgun",
	"sciogist_laser",
	"catapult_pistol",
	"catapult_grenade",
	"catapult_laser",
	"police_hammer",
	"police_pistol",
	"police_laser",
	"reviver_hammer",
	"reviver_pistol",
	"reviver_grenade",
	"reviver_laser",
	"magician_hammer",
	"magician_pistol",
	"magician_shotgun",
	"magician_grenade",

	"jaws",
	"slime",
	"slime_hammer",
	"infected_hammer",
	"stunning_hammer",
	"boomer_explosion",
	"infected_grenade",

	"invalid",
};

const char *toString(EInfclassWeapon Weapon)
{
	return toStringImpl(Weapon, gs_aInfclassWeaponNames);
}

EWeaponClass GetWeaponClassById(EInfclassWeapon Weapon)
{
	switch(Weapon)
	{
	case EInfclassWeapon::HAMMER:
	case EInfclassWeapon::JAWS:
	case EInfclassWeapon::SLIME:
	case EInfclassWeapon::SLIME_HAMMER:
	case EInfclassWeapon::INFECTED_HAMMER:
	case EInfclassWeapon::STUNNING_HAMMER:
	case EInfclassWeapon::SCIOGIST_HAMMER:
	case EInfclassWeapon::POLICE_HAMMER:
	case EInfclassWeapon::REVIVER_HAMMER:
	case EInfclassWeapon::MAGICIAN_HAMMER:
		return EWeaponClass::HAMMER;
	case EInfclassWeapon::BOOMER_EXPLOSION:
		return EWeaponClass::SELF_EXPLOSION;
	case EInfclassWeapon::SOLDIER_GRENADE:
	case EInfclassWeapon::HERO_GRENADE:
	case EInfclassWeapon::BIOLOGIST_GRENADE:
	case EInfclassWeapon::LOOPER_GRENADE:
	case EInfclassWeapon::INFECTED_GRENADE:
	case EInfclassWeapon::ARTILLERY_GRENADE:
	case EInfclassWeapon::SCIOGIST_GRENADE:
	case EInfclassWeapon::CATAPULT_GRENADE:
	case EInfclassWeapon::REVIVER_GRENADE:
	case EInfclassWeapon::MAGICIAN_GRENADE:
		return EWeaponClass::GRENADE;
	case EInfclassWeapon::LASER:
	case EInfclassWeapon::SNIPER_RIFLE:
	case EInfclassWeapon::EXPLOSIVE_LASER:
	case EInfclassWeapon::HERO_LASER:
	case EInfclassWeapon::LOOPER_LASER:
	case EInfclassWeapon::ARTILLERY_LASER:
	case EInfclassWeapon::SCIOGIST_LASER:
	case EInfclassWeapon::CATAPULT_LASER:
	case EInfclassWeapon::POLICE_LASER:
	case EInfclassWeapon::REVIVER_LASER:
		return EWeaponClass::LASER;
	default:
		break;
	}

	return EWeaponClass::UNKNOWN;
}
