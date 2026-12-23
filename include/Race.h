// The running race with its drivers.
// File name: inferred (class with vtable 0x6605f8, global object 0x68b7c0).
#ifndef RACE_H
#define RACE_H

#include "Array.h"
#include "Player.h"

// name: inferred - incomplete, the vtable has 15 slots and only the destructor is declared
class Race
{
public:
	virtual ~Race();						// 0x0044a9b0

	int GetNumLocalPlayers() const;
	Player *GetLocalPlayer(int index) const;
	int GetNumPlayers() const;
	Player *GetPlayer(int index) const;

	char m_pad4[0x10];						// +0x04
	Array<Player *> m_players;				// +0x14
	Array<Player *> m_localPlayers;			// +0x20
	char m_pad2C[0x54];						// +0x2C
	RaceWorld m_world;						// +0x80, 0x44bc20 passes it to the drivers
	char m_pad1E1AC[0xA0];					// +0x1E1AC
	int m_unk1E24C;							// +0x1E24C
	int m_unk1E250;							// +0x1E250
	int m_unk1E254;							// +0x1E254
};

extern Race *g_race;	// 0x0068b7c0

#endif
