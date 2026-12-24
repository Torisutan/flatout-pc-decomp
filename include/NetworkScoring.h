// Results of the drivers in a network game.
// File name: inferred (functions 0x492110..0x494620, the network counterpart of Scoring.h).
#ifndef NETWORKSCORING_H
#define NETWORKSCORING_H

#include "Network.h"
#include "Scoring.h"

// INSTANCE: FLATOUT 0x00492250 ??_GNetworkRaceResult@@UAEPAXI@Z
// name: inferred - result of a driver in a race
// VTABLE: FLATOUT 0x0066362c
class NetworkRaceResult : public DriverResult
{
public:
	NetworkRaceResult(int index) : DriverResult(index), m_local(index)
	{
		m_gone = false;
		m_unkE5 = false;
		m_timeLimit = 0;
	}
	virtual void Update(Player *player, RaceTrack *track, int time);	// 0x00492280
	virtual void Reset();				// 0x00492400
	virtual bool IsFinished();			// 0x00492490
	virtual bool IsOut();				// 0x004924a0
	virtual int GetEndTime();			// 0x004924c0
	virtual bool Unk18();				// 0x00492110
	virtual float GetDistance();		// 0x004924d0
	virtual int GetNumLaps();			// 0x004924f0
	virtual bool IsBetterThan(DriverResult *other);	// 0x00492120
	virtual bool IsEqualTo(DriverResult *other);		// 0x00492150

	int m_nextSendTime;			// +0x0C, name: inferred - 0x492280 sends the distance every 500 units of time
	LocalDriverResult m_local;	// +0x10
	int m_numLaps;				// +0xA8
	bool m_finished;			// +0xAC
	int m_endTime;				// +0xB0
	float m_lapDistance;		// +0xB4
	int m_numLapTimes;			// +0xB8
	int m_lapTimes[10];			// +0xBC
	bool m_gone;				// +0xE4, name: inferred - the machine of the driver is not connected any more
	bool m_unkE5;				// +0xE5
	int m_timeLimit;			// +0xE8, name: inferred - 60000 after the first driver has finished, 0x492770
	bool m_timeLimitSent;		// +0xEC
};

// name: inferred - result of a driver in a derby
// VTABLE: FLATOUT 0x006636ac
class NetworkDerbyResult : public DriverResult
{
public:
	NetworkDerbyResult(int index) : DriverResult(index) { m_gone = false; }
	virtual void Update(Player *player, RaceTrack *track, int time);	// 0x00493310
	virtual void Reset();				// 0x00493420
	virtual bool IsFinished();			// 0x00493440
	virtual bool IsOut();				// 0x00493450
	virtual int GetEndTime();			// 0x00493460
	virtual bool Unk18();				// 0x00492180
	virtual float GetDistance() { return 0.0f; }
	virtual int GetNumLaps() { return 0; }
	virtual bool IsBetterThan(DriverResult *other);	// 0x00492190
	virtual bool IsEqualTo(DriverResult *other);		// 0x004921c0

	bool m_finished;			// +0x0C
	bool m_out;					// +0x0D
	int m_outTime;				// +0x10
	float m_sentValue;			// +0x14
	float m_value;				// +0x18, compared by 0x493470
	bool m_outSent;				// +0x1C
	bool m_gone;				// +0x1D
	int m_timeLimit;			// +0x20
	bool m_timeLimitSent;		// +0x24
	int m_endTime;				// +0x28
};

// name: inferred - result of a driver in the event RACE_DOUBLESMASH
// VTABLE: FLATOUT 0x006635ac
class NetworkDoubleSmashResult : public DriverResult
{
public:
	NetworkDoubleSmashResult(int index) : DriverResult(index) {}
	virtual void Update(Player *player, RaceTrack *track, int time);	// 0x00493ea0
	virtual void Reset();				// 0x00493f20
	virtual bool IsFinished() { return m_finished; }
	virtual bool IsOut() { return m_out; }
	virtual int GetEndTime() { return 0; }
	virtual float GetDistance() { return 0.0f; }
	virtual int GetNumLaps() { return 0; }
	virtual bool IsBetterThan(DriverResult *other);	// 0x004921f0
	virtual bool IsEqualTo(DriverResult *other);		// 0x00492220

	bool m_out;					// +0x0C
	bool m_finished;			// +0x0D
	int m_endTime;				// +0x10
	float m_sentValue;			// +0x14
	float m_value;				// +0x18, 0.99 of 1 is enough to finish, 0x494070
};

// name: inferred - results of a network game, 0x492ae0 frees the table
class NetworkScoring : public Scoring
{
public:
	virtual void EnterHighScore();						// 0x00492a70
	virtual void Reset();								// 0x00493980
	virtual int Unk1C() { return 1; }
	virtual void Free();								// 0x00492ae0
	virtual DriverResult *GetResult(int number);		// 0x00494620
	// INSTANCE: FLATOUT 0x00493300 ?GetResults@NetworkScoring@@UAEPAPAVDriverResult@@XZ
	virtual DriverResult **GetResults() { return m_results; }

	DriverResult **m_results;	// +0x20
};

// INSTANCE: FLATOUT 0x00492600 ??_GNetworkRaceScoring@@UAEPAXI@Z
// name: inferred - made by 0x454360 for the event type race
// VTABLE: FLATOUT 0x006635d8
class NetworkRaceScoring : public NetworkScoring
{
public:
	NetworkRaceScoring() { m_results = 0; }
	virtual ~NetworkRaceScoring() { Free(); }
	virtual void Start(int numResults, int numRounds, int takeTurns);	// 0x00492630
	virtual void Update(int time);						// 0x00492770
	virtual void Sort();								// 0x00492a00
	virtual void Unk24();								// 0x00492b20
	virtual void Draw(Player *player);					// 0x00492cc0

	int m_firstEndTime;			// +0x24, name: inferred - of the first driver that has finished, 0x492770
};

// INSTANCE: FLATOUT 0x00493510 ??_GNetworkDerbyScoring@@UAEPAXI@Z
// name: inferred - made by 0x454360 for the event type derby
// VTABLE: FLATOUT 0x00663658
class NetworkDerbyScoring : public NetworkScoring
{
public:
	NetworkDerbyScoring() { m_results = 0; }
	virtual ~NetworkDerbyScoring() { Free(); }
	virtual void Start(int numResults, int numRounds, int takeTurns);	// 0x00493540
	virtual void Update(int time);						// 0x004936b0
	virtual void Sort();								// 0x00493910
	virtual void Unk24();								// 0x00493cc0
	virtual void Draw(Player *player);					// 0x004939c0

	int m_timeLimit;			// +0x24, name: inferred - minutes from the session info
};

// INSTANCE: FLATOUT 0x00493fc0 ??_GNetworkDoubleSmashScoring@@UAEPAXI@Z
// name: inferred - made by 0x454360 for the event RACE_DOUBLESMASH
// VTABLE: FLATOUT 0x00663558
class NetworkDoubleSmashScoring : public NetworkScoring
{
public:
	NetworkDoubleSmashScoring() { m_results = 0; }
	virtual ~NetworkDoubleSmashScoring() { Free(); }
	virtual void Start(int numResults, int numRounds, int takeTurns);	// 0x00493ff0
	virtual void Update(int time);						// 0x00494070
	virtual void Sort();								// 0x004941f0
	virtual void Unk24();								// 0x00494260
	virtual void Draw(Player *player);					// 0x004943e0
};

#endif
