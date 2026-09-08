
#ifndef GAME_SERVER_INFCLASS_ENTITIES_POLICE_SHIELD_H
#define GAME_SERVER_INFCLASS_ENTITIES_POLICE_SHIELD_H

#include "ic_placed_object.h"

class CPoliceShield : public CPlacedObject
{
public:
	enum
	{
		NUM_IDS = 2,
	};

public:
	static int EntityId;

	CPoliceShield(CGameContext *pGameContext, vec2 Pos, int Owner);
	~CPoliceShield() override;

	void Tick() override;
	void Snap(int SnappingClient) override;

	int GetHealth() const { return m_Health; }
	void SetHealth(int Health) { m_Health = Health; }

private:
	int m_Health;
	int m_GrenadeIds[NUM_IDS];
	int m_EndPointId;
};

#endif // GAME_SERVER_INFCLASS_ENTITIES_POLICE_SHIELD_H
