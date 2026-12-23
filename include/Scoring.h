// Results of the drivers while a race, derby or stunt event is running.
// File name: inferred (classes with the vtables 0x660d10, 0x660d68 and 0x660dbc).
#ifndef SCORING_H
#define SCORING_H

class Material;
class Player;
struct RaceWorld;

// INSTANCE: FLATOUT 0x00453c60 ??_GDriverResult@@UAEPAXI@Z
// name: inferred - result of one driver
// VTABLE: FLATOUT 0x00660ce4
class DriverResult
{
public:
	DriverResult(int index) : m_index(index) {}
	virtual ~DriverResult() {}
	virtual void Update(Player *player, RaceWorld *world, int time) = 0;
	virtual void Reset() = 0;
	virtual bool IsFinished() = 0;
	virtual bool IsOut() = 0;
	virtual int GetEndTime() = 0;
	virtual bool Unk18() { return false; }				// asked like IsFinished in 0x4544a0
	virtual float GetDistance() = 0;
	virtual int GetNumLaps() = 0;
	virtual int IsBetterThan(DriverResult *other) = 0;
	virtual int IsEqualTo(DriverResult *other) = 0;

	int m_index;				// +0x04
};

// name: inferred - result of a driver on this machine
// VTABLE: FLATOUT 0x00660dbc
class LocalDriverResult : public DriverResult
{
public:
	LocalDriverResult(int index) : DriverResult(index), m_round(-1) { Reset(); }
	virtual void Update(Player *player, RaceWorld *world, int time);	// 0x00454000
	virtual void Reset();
	virtual bool IsFinished();
	virtual bool IsOut();
	virtual int GetEndTime();
	virtual float GetDistance();
	virtual int GetNumLaps();
	virtual int IsBetterThan(DriverResult *other);
	virtual int IsEqualTo(DriverResult *other);

	int GetUnk38Sum() const { return m_unk38[0] + m_unk38[1] + m_unk38[2]; }
	int GetUnk4CSum() const { return m_unk4C[0] + m_unk4C[1] + m_unk4C[2]; }

	int m_position;				// +0x08, counted from 1
	int m_unkC;					// +0x0C
	int m_unk10;				// +0x10
	int m_unk14;				// +0x14
	bool m_finished;			// +0x18
	bool m_out;					// +0x19, of a derby
	int m_unk1C;				// +0x1C
	int m_unk20;				// +0x20
	float m_unk24;				// +0x24
	float m_unk28;				// +0x28
	int m_unk2C;				// +0x2C
	float m_lapDistance;		// +0x30
	float m_distance;			// +0x34, laps times the length of the track and m_lapDistance
	int m_unk38[3];				// +0x38, one for each round
	int m_unk44;				// +0x44, sum of m_unk38
	int m_unk48;				// +0x48, sum of m_unk4C
	int m_unk4C[3];				// +0x4C, one for each round
	int m_numLaps;				// +0x58
	int m_round;				// +0x5C
	int m_numLapTimes;			// +0x60
	int m_unk64;				// +0x64
	int m_lapTimes[10];			// +0x68
	int m_time;					// +0x90
	int m_endTime;				// +0x94
};

// INSTANCE: FLATOUT 0x00453d30 ??_GScoring@@UAEPAXI@Z
// name: inferred - results of all drivers
// VTABLE: FLATOUT 0x00660d10
class Scoring
{
public:
	Scoring()
	{
		m_lastSortTime = -500;
		m_numResults = 0;
		m_numRounds = 0;
		m_unk1C = 0;
	}
	virtual ~Scoring() {}
	virtual void Start(int numResults, int numRounds, int takeTurns) = 0;
	virtual void Update(int time) = 0;
	virtual void Sort() = 0;
	virtual void Unk10() {}
	virtual void EnterHighScore() = 0;
	virtual void Reset() = 0;
	virtual int Unk1C() = 0;							// 0x00456da0 in LocalScoring
	virtual void Free() = 0;
	virtual void Unk24() = 0;							// 0x00454af0 in LocalScoring, draws the time
	virtual void Unk28() {}								// 0x004545d0 in LocalScoring, loads pictures
	virtual void Unk2C() {}								// 0x004546e0 in LocalScoring, frees them
	virtual int IsPlayerLeft() { return 0; }
	virtual int IsRoundLeft() { return 0; }
	virtual int GetCurrentPlayer() { return 0; }
	virtual int GetCurrentRound() { return 0; }
	virtual void Draw(Player *player) = 0;
	virtual DriverResult *GetResult(int number) = 0;
	virtual DriverResult **GetResults() = 0;
	virtual int IsHighScore() { return 0; }
	virtual int Unk50() { return 1; }

	int m_running;				// +0x04
	int m_numResults;			// +0x08
	int m_numRounds;			// +0x0C
	int m_lastSortTime;			// +0x10
	int m_takeTurns;			// +0x14, stunt event
	int m_unk18;				// +0x18
	int m_unk1C;				// +0x1C
};

// INSTANCE: FLATOUT 0x004545a0 ??_GLocalScoring@@UAEPAXI@Z
// name: inferred - results of a race on this machine
// VTABLE: FLATOUT 0x00660d68
class LocalScoring : public Scoring
{
public:
	LocalScoring()
	{
		m_results = 0;
		m_currentPlayer = -1;
		m_currentRound = -1;
	}
	virtual ~LocalScoring() { Free(); }
	virtual void Start(int numResults, int numRounds, int takeTurns);
	virtual void Update(int time);
	virtual void Sort();
	virtual void EnterHighScore();
	virtual void Reset();
	virtual int Unk1C();								// 0x00456da0
	virtual void Free();
	virtual void Unk24();								// 0x00454af0
	virtual void Unk28();								// 0x004545d0
	virtual void Unk2C();								// 0x004546e0
	virtual int IsPlayerLeft();
	virtual int IsRoundLeft();
	virtual int GetCurrentPlayer() { return m_currentPlayer; }
	virtual int GetCurrentRound() { return m_currentRound; }
	virtual void Draw(Player *player);					// 0x00454d00
	virtual DriverResult *GetResult(int number);
	virtual DriverResult **GetResults();
	virtual int IsHighScore() { return m_isHighScore; }

	int m_isHighScore;			// +0x20
	int m_currentPlayer;		// +0x24
	int m_currentRound;			// +0x28
	char m_pad2C[0x40];			// +0x2C
	Material *m_unk6C;			// +0x6C, picture made by 0x4545d0
	Material *m_unk70;			// +0x70, picture made by 0x4545d0
	LocalDriverResult **m_results;	// +0x74
};

// name: inferred - results of a network game, 0x492ae0 frees the table. The own functions of these classes are not written yet
class NetworkScoring : public Scoring
{
public:
	virtual void Reset();								// 0x00492a70
	virtual int Unk1C();								// 0x00493980
	virtual void Free();								// 0x00492ae0
	virtual DriverResult *GetResult(int number);		// 0x00494620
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
	virtual void EnterHighScore() {}
	virtual void Unk24();								// 0x00492b20
	virtual void Draw(Player *player);					// 0x00492cc0

	int m_unk24;				// +0x24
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
	virtual void EnterHighScore() {}
	virtual void Unk24();								// 0x00493cc0
	virtual void Draw(Player *player);					// 0x004939c0

	int m_unk24;				// +0x24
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
	virtual void EnterHighScore() {}
	virtual void Unk24();								// 0x00494260
	virtual void Draw(Player *player);					// 0x004943e0
};

// name: inferred - holds the results object that fits the game mode
class ScoringManager
{
public:
	void Start(int numResults, int numRounds, int takeTurns);
	int IsEveryoneFinished() const;
	int AreLocalPlayersFinished() const;

	Scoring *m_scoring;			// +0x00
};

extern ScoringManager *g_scoringManager;	// 0x006c5238

#endif
