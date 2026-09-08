
#ifndef GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_HOLE_H
#define GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_HOLE_H

#include "ic_entity.h"

class CElasticHole : public CIcEntity
{
public:
	enum
	{
		NUM_IDS = 8,
		NUM_PARTICLES = 4,
		NUM_AMMO = 5,
	};

public:
	static int EntityId;

	CElasticHole(CGameContext *pGameContext, vec2 CenterPos, int OwnerClientID, bool IsExplode, float MaxRadius = 150.0f);
	~CElasticHole() override;

	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

	void Explode();

private:
	int m_StartTick;
	int m_LifeSpan;
	float m_Radius;
	float m_MaxRadius;
	bool m_IsExplode;
	int m_Ids[NUM_IDS];
	int m_ParticleIds[NUM_PARTICLES];
	int m_AmmoIds[NUM_AMMO];
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_HOLE_H
