// Results of the drivers while a race, derby or stunt event is running.
// File name: inferred (classes with the vtables 0x660d10, 0x660d68 and 0x660dbc).
#ifndef SCORING_H
#define SCORING_H

class IngameMenu;
class Material;
class Player;
class RaceTrack;
struct TrackSection;

// INSTANCE: FLATOUT 0x00453c60 ??_GDriverResult@@UAEPAXI@Z
// name: inferred - result of one driver
// VTABLE: FLATOUT 0x00660ce4
class DriverResult
{
public:
	DriverResult(int index) : m_index(index) {}
	virtual ~DriverResult() {}
	virtual void Update(Player *player, RaceTrack *track, int time) = 0;
	virtual void Reset() = 0;
	virtual bool IsFinished() = 0;
	virtual bool IsOut() = 0;
	virtual int GetEndTime() = 0;
	virtual bool Unk18() { return false; }				// asked like IsFinished in 0x4544a0
	virtual float GetDistance() = 0;
	virtual int GetNumLaps() = 0;
	virtual bool IsBetterThan(DriverResult *other) = 0;
	virtual bool IsEqualTo(DriverResult *other) = 0;

	int m_index;				// +0x04
	int m_position;				// +0x08, counted from 1
};

// name: inferred - result of a driver on this machine
// VTABLE: FLATOUT 0x00660dbc
class LocalDriverResult : public DriverResult
{
public:
	LocalDriverResult(int index) : DriverResult(index), m_round(-1) { Reset(); }
	virtual void Update(Player *player, RaceTrack *track, int time);	// 0x00454000
	virtual void Reset();
	virtual bool IsFinished();
	virtual bool IsOut();
	virtual int GetEndTime();
	virtual float GetDistance();
	virtual int GetNumLaps();
	virtual bool IsBetterThan(DriverResult *other);
	virtual bool IsEqualTo(DriverResult *other);

	int GetUnk38Sum() const { return m_unk38[0] + m_unk38[1] + m_unk38[2]; }
	int GetUnk4CSum() const { return m_unk4C[0] + m_unk4C[1] + m_unk4C[2]; }

	int m_unkC;					// +0x0C
	int m_unk10;				// +0x10
	int m_unk14;				// +0x14
	bool m_finished;			// +0x18
	bool m_out;					// +0x19, of a derby
	int m_unk1C;				// +0x1C
	int m_unk20;				// +0x20
	float m_unk24;				// +0x24
	float m_unk28;				// +0x28
	TrackSection *m_section;	// +0x2C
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
		m_ingameMenu = 0;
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
	IngameMenu *m_ingameMenu;	// +0x1C, draws the finish of a driver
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

	void DrawRace(Player *player);						// 0x00454d40
	void DrawStunt(Player *player);						// 0x00455860
	void DrawLongJump(LocalDriverResult *result, Player *player);	// 0x00455a40
	void DrawDarts(LocalDriverResult *result, Player *player);		// 0x00455d20
	void DrawBowling(LocalDriverResult *result, Player *player);	// 0x00455fe0
	void DrawHighJump(LocalDriverResult *result, Player *player);	// 0x004562a0
	void DrawCurling(LocalDriverResult *result, Player *player);	// 0x004566f0
	void DrawClown(LocalDriverResult *result, Player *player);		// 0x004569e0

	int m_isHighScore;			// +0x20
	int m_currentPlayer;		// +0x24
	int m_currentRound;			// +0x28
	char m_pad2C[0x40];			// +0x2C
	Material *m_unk6C;			// +0x6C, picture made by 0x4545d0
	Material *m_unk70;			// +0x70, picture made by 0x4545d0
	LocalDriverResult **m_results;	// +0x74
};

// name: inferred - holds the results object that fits the game mode
class ScoringManager
{
public:
	ScoringManager() { m_scoring = NULL; }	// expanded in 0x4a7840
	~ScoringManager() { delete m_scoring; }	// expanded in 0x4a7340
	void Start(int numResults, int numRounds, int takeTurns);
	// name: inferred - expanded in 0x452470
	DriverResult *GetResult(int number) const { return m_scoring->GetResult(number); }
	int IsEveryoneFinished() const;
	int AreLocalPlayersFinished() const;

	Scoring *m_scoring;			// +0x00
};

extern float g_smashMoney[10];	// 0x006bd968, name: inferred - money for one smash of each kind, see LocalDriverResult::Update
extern float g_smashNitro[10];	// 0x006bd990, name: inferred - nitro for the same, see Player::Unk28
extern int g_smashObjects[10];	// 0x006bd9b8, name: inferred - 0x449a50 adds them and takes three quarters
extern ScoringManager *g_scoringManager;	// 0x006c5238

#endif
