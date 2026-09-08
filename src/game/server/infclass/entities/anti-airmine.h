
#ifndef GAME_SERVER_INFCLASS_ENTITIES_ANTI_AIRMINE_H
#define GAME_SERVER_INFCLASS_ENTITIES_ANTI_AIRMINE_H

#include "ic_entity.h"

class CAntiAirMine : public CIcEntity
{
public:
	enum
	{
		NUM_LASERS = 6,
		NUM_AMMOS = NUM_LASERS,
	};

public:
	static int EntityId;

	CAntiAirMine(CGameContext *pGameContext, vec2 Pos, int Owner);
	~CAntiAirMine() override;

	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

	void Explode();
	bool IsAttackNow() const { return m_AttackNow; }

private:
	void MovePlayer();

	int m_StartTick;
	int m_LifeSpan;
	int m_Angle;
	bool m_AttackNow;
	vec2 m_LaserPos[NUM_LASERS];
	int m_LaserIds[NUM_LASERS];
	int m_AmmoIds[NUM_AMMOS];
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_ANTI_AIRMINE_H
