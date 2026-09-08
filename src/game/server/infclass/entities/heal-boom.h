
#ifndef GAME_SERVER_INFCLASS_ENTITIES_HEAL_BOOM_H
#define GAME_SERVER_INFCLASS_ENTITIES_HEAL_BOOM_H

#include "ic_entity.h"

class CHealBoom : public CIcEntity
{
public:
	enum
	{
		NUM_LASERS = 8,
	};

public:
	static int EntityId;

	CHealBoom(CGameContext *pGameContext, vec2 CenterPos, int OwnerClientID);
	~CHealBoom() override;

	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

private:
	int m_StartTick;
	int m_Radius;
	int m_MaxRadius;
	int m_LifeSpan;
	int m_HealNum;
	int m_Ids[NUM_LASERS];
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_HEAL_BOOM_H
