// The running race with its drivers.
// File name: inferred (class with vtable 0x6605f8, global object 0x68b7c0).
#ifndef RACE_H
#define RACE_H

#include "Car.h"
#include "DynamicObject.h"
#include "IngameMap.h"
#include "TrackMap.h"
#include "LuaTable.h"
#include "Memory.h"
#include "Player.h"
#include "RingBuffer.h"
#include "Water.h"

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

	Vector3 m_left;			// +0x00
	Vector3 m_right;		// +0x0C
	Vector3 m_position;		// +0x18
	Vector3 m_normal;		// +0x24
	float m_radius;			// +0x30
	float m_distance;		// +0x34, from the start of the track
	int m_unk38;			// +0x38, TrackSection::m_unk98 of its section
};

// name: inferred - where a car stands at the start, 0x4688d0 fills eight of them before it reads the file of the track
struct StartPlace
{
	Vector3 m_position;		// +0x00
	int m_unkC;				// +0x0C
	Matrix m_matrix;		// +0x10
};

class TrackObjects;

// name: inferred - the race owns it, incomplete. Its constructor makes it the g_scene
// VTABLE: FLATOUT 0x0066213c
// INSTANCE: FLATOUT 0x00469640 ??_GRaceTrack@@UAEPAXI@Z
class RaceTrack : public Scene
{
public:
	RaceTrack(int a, int b, int c, int d, LoadingScreen *screen);	// 0x004688d0
	// name: inferred - expanded in the deleting destructor 0x469640
	virtual ~RaceTrack()
	{
		delete m_ingameMap;
		delete m_map;
	}
	void LoadCheckpoints();	// 0x004696a0

	int m_level;							// +0x1160, name: inferred - 0x4688d0 passes it to GetLevelStagePath
	int m_stage;							// +0x1164, name: string - number in "%sdata/stage%d.ini"
	RaceCheckpoint m_checkpoints[64];		// +0x1168
	int m_numCheckpoints;					// +0x2068
	int m_unk206C;							// +0x206C
	StartPlace m_startPlaces[8];			// +0x2070
	char m_pad22F0[0x3C0];					// +0x22F0
	LoadingScreen *m_loadingScreen;			// +0x26B0
	IngameMap *m_ingameMap;					// +0x26B4
	TrackMap *m_map;						// +0x26B8
	int m_unk26BC;							// +0x26BC
};

class CameraView;
class NetworkManager;

// name: string - keys of the tables "Racing", "Airborne" and "OffTrack" in data/scripts/handicap.bed. The two numbers of a range are
// distances to the player: from the first one on the handicap grows, at the second one it is complete.
struct HandicapSettings
{
	// name: inferred - expanded three times in 0x44ad00
	// evidence: 0x0044ad00 expands it three times, far above the size the compiler expands
	__forceinline void Load(const LuaValue &table)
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
	// INSTANCE: FLATOUT 0x0044b590 ?Unk24@Race@@UAEHH@Z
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
	int GetTime() const { return m_unk1E24C; }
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
	void LoadPlayers(RaceTrack *track, int a);		// 0x0044abd0
	void Load(LoadingScreen *screen, int a);	// 0x0044ad00, the exe never reads the second argument, the only caller gives 0
	void PlacePlayer(Player *player, int a);
	void DrawNames(CameraView *view, Player *player, int maxCount, float maxDistance, float fadeDistance);	// 0x0044cc60

	LoadingScreen *m_loadingScreen;			// +0x10, name: inferred - 0x44abd0 shows the progress on it
	PointerList<Player *> m_players;		// +0x14
	PointerList<Player *> m_localPlayers;	// +0x20
	int m_numViewports;						// +0x2C
	RaceViewport m_viewports[4];			// +0x30
	PhysicsWorld m_world;					// +0x80, 0x44bc20 passes it to the drivers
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
	RingBuffer<Player *, 8> m_queue1;		// +0x1E320, drivers whose car waits with m_unk3780 set
	RingBuffer<Player *, 8> m_queue2;		// +0x1E364, the same with m_unk3788
	char m_pad1E3A8[0xC];					// +0x1E3A8
	bool m_isHost;							// +0x1E3B4, name: inferred - set in 0x43ed70 when the game mode is HOST
	NetworkManager *m_network;				// +0x1E3B8, only set by NetworkRace
	int m_damageTime;						// +0x1E3BC, name: inferred - m_unk1E24C when 0x490430 last sent the damage of a car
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
extern Vector4 g_unk6C0AA0;	// 0x006c0aa0, Race::LoadPlayers copies RaceTrack::m_unkD70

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
// evidence: 0x0044b5b0 expands it twice, far above the limit of the compiler. Only likely: a plain form that matches replaces it
__forceinline void Race::PlacePlayer(Player *player, int a)
{
	Car *car = player->m_car;
	car->m_world = &m_world;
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
	car->Unk41ab90(m_unk1E248->m_startPlaces[player->m_unk32C - 1].m_position, m_unk1E248->m_startPlaces[player->m_unk32C - 1].m_matrix);
	player->m_unk4A0 = 3;
}

extern int g_raceSpeed;	// 0x0068b7c8, RaceSpeed

// name: inferred - expanded in 0x43ed70
inline LocalRace::LocalRace()
{
	g_race = this;
}

#endif
