
#ifndef GAME_SERVER_INFCLASS_ENTITIES_SCIOGIST_GRENADE_H
#define GAME_SERVER_INFCLASS_ENTITIES_SCIOGIST_GRENADE_H

#include "ic_entity.h"

class CSciogistGrenade : public CIcEntity
{
public:
	static int EntityId;

	CSciogistGrenade(CGameContext *pGameContext, int Owner, vec2 Pos, vec2 Dir);

	void Tick() override;
	void TickPaused() override;
	void Snap(int SnappingClient) override;

	void Explode();

protected:
	bool HitCharacter(vec2 From, vec2 To);
	vec2 GetPos(float Time);

private:
	vec2 m_From;
	vec2 m_Direction;
	vec2 m_ActualDir;
	int m_StartTick;
	vec2 m_ActualPos;
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_SCIOGIST_GRENADE_H
