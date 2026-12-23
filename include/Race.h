// The running race with its drivers.
// File name: inferred (class with vtable 0x6605f8, global object 0x68b7c0).
#ifndef RACE_H
#define RACE_H

#include "Car.h"
#include "TrackMap.h"
#include "LuaTable.h"
#include "Memory.h"
#include "Player.h"
#include "RingQueue.h"

// name: inferred - part of the screen that shows one player, 0x44aa30 sets the rectangles and 0x4519c0 looks up the one of a player
struct RaceViewport
{
	int m_x;		// +0x00
	int m_y;		// +0x04
	int m_width;	// +0x08
	int m_height;	// +0x0C
	Player *m_player;	// +0x10
};

// name: inferred - 0x454000 counts a lap after all of them
struct RaceCheckpoint
{
	// name: inferred - expanded in 0x447f30, which subtracts the position twice
	bool Contains(const Vector3 &point) const { return (point - m_position).LengthSquared() <= m_radius * m_radius; }
	float GetSide(const Vector3 &point) const { return (point - m_position).Dot(m_normal); }

	char m_pad0[0x18];		// +0x00
	Vector3 m_position;		// +0x18
	Vector3 m_normal;		// +0x24
	float m_radius;			// +0x30
	float m_distance;		// +0x34, from the start of the track
	int m_unk38;			// +0x38
};

// name: inferred - where a car stands at the start, 0x4688d0 fills eight of them before it reads the file of the track
struct StartPlace
{
	float m_position[4];	// +0x00
	float m_matrix[4][4];	// +0x10
};

class TrackObjects;

// name: inferred - the race owns it, incomplete. Its constructor makes it the g_scene
class RaceTrack
{
public:
	RaceTrack(int a, int b, int c, int d, LoadingScreen *screen);	// 0x004688d0
	virtual ~RaceTrack();

	char m_pad4[0x18];						// +0x0004
	void *m_unk1C;							// +0x001C, both are given to the objects of the track
	void *m_unk20;							// +0x0020
	char m_pad24[0x18C];					// +0x0024
	RaceWorld *m_world;						// +0x01B0
	int m_unk1B4;							// +0x01B4
	char m_pad1B8[0xB4C];					// +0x01B8
	TrackObjects *m_objects;				// +0x0D04
	char m_padD08[0x68];					// +0x0D08
	float m_unkD70[4];						// +0x0D70
	char m_padD80[0x3B8];					// +0x0D80
	String m_path;							// +0x1138, see 0x402320
	char m_pad1154[0x14];					// +0x1154
	RaceCheckpoint m_checkpoints[64];		// +0x1168
	int m_numCheckpoints;					// +0x2068
	int m_unk206C;							// +0x206C
	StartPlace m_startPlaces[8];			// +0x2070
	char m_pad22F0[0x3C0];					// +0x22F0
	LoadingScreen *m_loadingScreen;			// +0x26B0
	int m_unk26B4;							// +0x26B4
	TrackMap *m_map;						// +0x26B8
	int m_unk26BC;							// +0x26BC
};

class CameraView;

// name: string - keys of the tables "Racing", "Airborne" and "OffTrack" in data/scripts/handicap.bed. The two numbers of a range are
// distances to the player: from the first one on the handicap grows, at the second one it is complete.
struct HandicapSettings
{
	// name: inferred - expanded three times in 0x44ad00
	void Load(const LuaValue &table)
	{
		m_throttleMax = table.GetVector2("ThrottleMax");
		m_throttleRange = table.GetVector2("ThrottleRange");
		m_turnRange = table.GetVector2("TurnRange");
		m_turboRangeAhead = table.GetVector2("TurboRangeAhead");
		m_turboRangeBehind = table.GetVector2("TurboRangeBehind");
		m_throttleReduction = table.GetFloat("ThrottleReduction");
		m_turnScale = table.GetFloat("TurnScale");
		m_turboAdjustAhead = table.GetFloat("TurboAdjustAhead");
		m_turboAdjustBehind = table.GetFloat("TurboAdjustBehind");
	}

	Vector2 m_throttleMax;		// +0x00
	Vector2 m_throttleRange;	// +0x08
	Vector2 m_turnRange;		// +0x10
	Vector2 m_turboRangeAhead;	// +0x18
	Vector2 m_turboRangeBehind;	// +0x20
	float m_throttleReduction;	// +0x28
	float m_turnScale;			// +0x2C
	float m_turboAdjustAhead;	// +0x30
	float m_turboAdjustBehind;	// +0x34
};

// name: inferred
// VTABLE: FLATOUT 0x006605f8
class Race
{
public:
	Race();									// 0x0044a810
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
	void StartSounds();						// 0x0044b910
	void StopSounds();						// 0x0044b990
	void UpdateSounds(int numViews, const CameraView *const *views, int time);	// 0x0044ba20
	void Simulate(int time, int duration, int isStarting);	// 0x0044bc20
	void UpdateQueues();					// 0x0044c150
	void AddToQueue1(Player *player);		// 0x0044c350
	void AddToQueue2(Player *player);		// 0x0044c4e0
	// name: inferred - expanded four times in 0x43efc0
	void AddPlayer(Player *player)
	{
		m_players.Add(player);
		if (player->m_unk320 && player->m_unk328 != 4)
		{
			m_viewports[m_localPlayers.GetCount()].m_player = player;
			m_localPlayers.Add(player);
		}
	}
	void SetNumViewports(int count);		// 0x0044aa30
	void LoadPlayers(RaceTrack *track);		// 0x0044abd0
	void Load(LoadingScreen *screen, int a);	// 0x0044ad00, the second argument is not read
	void PlacePlayer(Player *player, int a);

	char m_pad4[0xC];						// +0x04
	LoadingScreen *m_loadingScreen;			// +0x10, name: inferred - 0x44abd0 shows the progress on it
	PointerList<Player *> m_players;		// +0x14
	PointerList<Player *> m_localPlayers;	// +0x20
	int m_numViewports;						// +0x2C
	RaceViewport m_viewports[4];			// +0x30
	RaceWorld m_world;						// +0x80, 0x44bc20 passes it to the drivers
	char m_pad1E1CC[4];						// +0x1E1CC
	int m_unk1E1D0;							// +0x1E1D0
	int m_unk1E1D4;							// +0x1E1D4
	Vector3 m_unk1E1D8[8];					// +0x1E1D8, places of the cars, 0x44c570 keeps them there after the end
	int m_unk1E238;							// +0x1E238
	int m_unk1E23C;							// +0x1E23C
	int m_unk1E240;							// +0x1E240
	int m_unk1E244;							// +0x1E244
	RaceTrack *m_unk1E248;					// +0x1E248
	int m_unk1E24C;							// +0x1E24C
	int m_unk1E250;							// +0x1E250
	int m_unk1E254;							// +0x1E254
	int m_unk1E258;							// +0x1E258
	int m_unk1E25C;							// +0x1E25C
	int m_unk1E260;							// +0x1E260
	int m_unk1E264[2];						// +0x1E264
	HandicapSettings m_handicapAirborne;	// +0x1E26C, name: string - "Airborne"
	HandicapSettings m_handicapOffTrack;	// +0x1E2A4, name: string - "OffTrack"
	HandicapSettings m_handicapRacing;		// +0x1E2DC, name: string - "Racing"
	float m_handicapLimitDistance;			// +0x1E314, name: string - "HandicapLimitDistance"
	int m_airborneTime;						// +0x1E318, name: inferred - goes down from m_airborneDelay
	int m_airborneDelay;					// +0x1E31C, name: string - "AirborneDelayMs"
	RingQueue<Player *, 8> m_queue1;		// +0x1E320, drivers whose car waits with m_unk3780 set
	RingQueue<Player *, 8> m_queue2;		// +0x1E364, the same with m_unk3788
	char m_pad1E3A8[0xC];					// +0x1E3A8
	bool m_isHost;							// +0x1E3B4, name: inferred - set in 0x43ed70 when the game mode is HOST
	char m_pad1E3B5[0xB];					// +0x1E3B5
};

// name: inferred - a race on this machine, made by StartLevel
// INSTANCE: FLATOUT 0x004574e0 ??_GLocalRace@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00660ed4
class LocalRace : public Race
{
public:
	LocalRace();
	virtual ~LocalRace() {}
	virtual void Update(int timeStep);		// 0x00457510
	virtual void Unk10(int a);				// 0x00457520
	virtual void Unk14();					// 0x00457610
	virtual void Restart(int a);			// 0x00457530
};

extern Race *g_race;	// 0x0068b7c0
extern float g_unk6C0AA0[4];	// 0x006c0aa0, Race::LoadPlayers copies RaceTrack::m_unkD70

// name: inferred - a race with other machines, made by StartLevel in the game modes HOST and JOIN
// VTABLE: FLATOUT 0x006632cc
class NetworkRace : public Race
{
public:
	NetworkRace();							// 0x0048fd40
	virtual ~NetworkRace();					// 0x0048fda0
	virtual void Update(int timeStep);		// 0x0048fe00
	virtual void Unk10(int a);				// 0x0048fe40
	virtual void Unk14();					// 0x00490190
	virtual void Restart(int a);			// 0x004900c0
	virtual void Unk28();					// 0x00490760
	virtual int Unk2C();					// 0x004907f0
	virtual void Unk30();					// 0x00490390

	bool m_unk1E3C0;						// +0x1E3C0
	int m_unk1E3C4[6];						// +0x1E3C4
	int m_unk1E3DC[5];						// +0x1E3DC
};

// name: inferred - gives a copy of the viewport of the player, cut to the size of the screen
int GetScreenArea(const Player *player, RaceViewport *area);	// 0x004519c0

// name: inferred - how the time of a race runs, the buttons of the replay set it (0x45d590)
enum RaceSpeed
{
	RACESPEED_NORMAL = 1,
	RACESPEED_STOPPED,
	RACESPEED_SLOW,
	RACESPEED_FAST
};

// name: inferred - expanded two times in 0x44b5b0, puts the car of the player on its place at the start
inline void Race::PlacePlayer(Player *player, int a)
{
	Car *car = player->m_car;
	car->m_world = (PhysicsWorld *)&m_world;
	car->Unk42c400(1);
	car->m_unk3780 = 0;
	car->m_unk3788 = 0;
	car->SetRecorderState(RECORDER_OFF);
	if (!a)
	{
		player->Unk8();
		m_unk1E258 = 0;
	}
	else
	{
		car->SetRecorderState(RECORDER_PLAY);
		m_unk1E258 = 0;
	}
	player->UnkC();
	const StartPlace &place = m_unk1E248->m_startPlaces[player->m_unk32C - 1];
	car->Unk41ab90((const Vector3 &)place.m_position, (const Matrix &)place.m_matrix);
	player->m_unk4A0 = 3;
}

extern int g_raceSpeed;	// 0x0068b7c8, RaceSpeed

// name: inferred - expanded in 0x43ed70
inline LocalRace::LocalRace()
{
	g_race = this;
}

#endif
