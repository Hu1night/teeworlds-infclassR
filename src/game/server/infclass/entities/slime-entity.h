#ifndef GAME_SERVER_INFCLASS_ENTITIES_SLIME_ENTITY_H
#define GAME_SERVER_INFCLASS_ENTITIES_SLIME_ENTITY_H

#include "ic_entity.h"

class CSlimeEntity : public CIcEntity
{
public:
	static int EntityId;

	CSlimeEntity(CGameContext *pGameContext, int Owner, vec2 Pos, vec2 Dir);

	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

	void Explode();

private:
	vec2 GetPos(float Time);
	void Collision();

	vec2 m_ActualPos;
	vec2 m_LastPos;
	vec2 m_ActualDir;
	vec2 m_Direction;
	int m_StartTick;
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_SLIME_ENTITY_H
