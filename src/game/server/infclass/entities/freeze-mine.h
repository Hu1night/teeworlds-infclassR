
#ifndef GAME_SERVER_INFCLASS_ENTITIES_FREEZE_MINE_H
#define GAME_SERVER_INFCLASS_ENTITIES_FREEZE_MINE_H

#include "ic_entity.h"

class CFreezeMine : public CIcEntity
{
public:
	static int EntityId;

	CFreezeMine(CGameContext *pGameContext, vec2 Pos, int Owner, float Radius = 96.0f);

	void Tick() override;
	void Snap(int SnappingClient) override;

	void Explode();

private:
	int m_StartTick;
	int m_Radius;
	vec2 m_ActualPos;
	int m_Ids[9];
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_FREEZE_MINE_H
