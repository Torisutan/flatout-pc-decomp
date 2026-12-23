// The running race with its drivers.
// File name: inferred (class with vtable 0x6605f8, global object 0x68b7c0).
#ifndef RACE_H
#define RACE_H

#include "Array.h"
#include "Player.h"

// name: inferred - part of the screen that shows one player, 0x44aa30 sets the rectangles and 0x4519c0 looks up the one of a player
struct RaceViewport
{
	int m_x;		// +0x00
	int m_y;		// +0x04
	int m_width;	// +0x08
	int m_height;	// +0x0C
	Player *m_player;	// +0x10
};

// name: inferred - the race owns it, only the virtual destructor is known
class RaceTrack
{
public:
	virtual ~RaceTrack();
};

// name: inferred
// VTABLE: FLATOUT 0x006605f8
class Race
{
public:
	virtual ~Race();						// 0x0044a9b0
	virtual void Update(int timeStep);		// 0x0044c570
	virtual void Unk8() {}
	virtual void UnkC() {}
	virtual void Unk10(int a);				// 0x0044b5b0
	virtual void Unk14() = 0;
	virtual void Restart(int a) = 0;
	virtual void Unk1C(int a) {}
	virtual int Unk20(Player *player);		// 0x0044b560
	virtual int Unk24(int a) { return 1; }
	virtual void Unk28() {}
	virtual int Unk2C() { return 1; }
	virtual void Unk30();					// 0x0044b4d0
	virtual void Unk34(int a) {}
	virtual void Unk38() {}

	int GetNumLocalPlayers() const;
	Player *GetLocalPlayer(int index) const;
	int GetNumPlayers() const;
	Player *GetPlayer(int index) const;

	char m_pad4[0x10];						// +0x04
	Array<Player *> m_players;				// +0x14
	Array<Player *> m_localPlayers;			// +0x20
	int m_numViewports;						// +0x2C
	RaceViewport m_viewports[4];			// +0x30
	RaceWorld m_world;						// +0x80, 0x44bc20 passes it to the drivers
	char m_pad1E1AC[0x24];					// +0x1E1AC
	int m_unk1E1D0;							// +0x1E1D0
	int m_unk1E1D4;							// +0x1E1D4
	char m_pad1E1D8[0x70];					// +0x1E1D8
	RaceTrack *m_unk1E248;					// +0x1E248
	int m_unk1E24C;							// +0x1E24C
	int m_unk1E250;							// +0x1E250
	int m_unk1E254;							// +0x1E254
	int m_unk1E258;							// +0x1E258
	int m_unk1E25C;							// +0x1E25C
	int m_unk1E260;							// +0x1E260
	char m_pad1E264[0x15C];					// +0x1E264
};

// name: inferred - a race on this machine, made by StartLevel
// VTABLE: FLATOUT 0x00660ed4
class LocalRace : public Race
{
public:
	virtual ~LocalRace() {}
	virtual void Update(int timeStep);		// 0x00457510
	virtual void Unk10(int a);				// 0x00457520
	virtual void Unk14();					// 0x00457610
	virtual void Restart(int a);			// 0x00457530
};

extern Race *g_race;	// 0x0068b7c0

#endif
