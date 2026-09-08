
#ifndef GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_ENTITY_H
#define GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_ENTITY_H

#include "ic_entity.h"

class CElasticEntity : public CIcEntity
{
public:
	enum
	{
		NUM_PARTICLES = 4,
		NUM_IDS = 8,
	};

public:
	static int EntityId;

	CElasticEntity(CGameContext *pGameContext, vec2 CenterPos, vec2 Dir, int OwnerClientID);
	~CElasticEntity() override;

	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

	void Collision(bool Down = true);
	void Explode();

private:
	vec2 GetPos(float Time);

	int m_ParticleIds[NUM_PARTICLES];
	int m_Ids[NUM_IDS];

	vec2 m_ActualPos;
	vec2 m_LastPos;
	vec2 m_ActualDir;
	int m_StartTick;
	float m_DetectionRadius;
	vec2 m_Direction;
	int m_CollisionNum;
	int m_Damage;
	int m_LifeSpan;
	int m_StartGrowingTick;
	float m_Radius;
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_ELASTIC_ENTITY_H
