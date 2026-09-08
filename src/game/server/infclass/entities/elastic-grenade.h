
#ifndef GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_GRENADE_H
#define GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_GRENADE_H

#include "ic_entity.h"

class CElasticGrenade : public CIcEntity
{
public:
	static int EntityId;

	CElasticGrenade(CGameContext *pGameContext, int Owner, int Weapon, vec2 Pos, vec2 Dir);

	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

	void Explode();

private:
	vec2 GetPos(float Time);
	void FillInfo(CNetObj_Projectile *pProj);

	vec2 m_ActualPos;
	vec2 m_ActualDir;
	vec2 m_Direction;
	int m_Weapon;
	int m_StartTick;
	int m_LifeSpan;
	int m_CollisionNum;
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_GRENADE_H
