// The game object: chosen event, level and players, set by the menu scripts.
// File name: inferred (script table "GameFlow" works on the object at 0x6a7ce0).
#ifndef GAME_H
#define GAME_H

#include "Array.h"
#include "DynamicObject.h"
#include "HighScores.h"
#include "Player.h"
#include "PlayerProfile.h"
#include "RaceLoop.h"
#include "SaveDevice.h"

class GUI;
class Race;

// name: string - the names in the script table "EventType" (0x43d770)
enum EventType
{
	EVENTTYPE_RACE,
	EVENTTYPE_DERBY,
	EVENTTYPE_STUNT
};

// name: string - the names in the script table "SubEventType" (0x43d770)
enum SubEventType
{
	SUBEVENTTYPE_NONE,
	SUBEVENTTYPE_RACE_NORMAL,
	SUBEVENTTYPE_RACE_CAREER,
	SUBEVENTTYPE_RACE_TIMETRIAL,
	SUBEVENTTYPE_RACE_SMASHYSMASH,
	SUBEVENTTYPE_RACE_DOUBLESMASH,
	SUBEVENTTYPE_RACE_TAG,
	SUBEVENTTYPE_DERBY_LASTMANSTANDING,
	SUBEVENTTYPE_STUNT_LONGJUMP,
	SUBEVENTTYPE_STUNT_HIGHJUMP,
	SUBEVENTTYPE_STUNT_DARTS,
	SUBEVENTTYPE_STUNT_CLOWN,
	SUBEVENTTYPE_STUNT_CURLING,
	SUBEVENTTYPE_STUNT_BOWLING
};

// name: string - SetGameMode 0x4412b0 stores these numbers for these names
enum GameMode
{
	GAMEMODE_SINGLEPLAYER = 1,
	GAMEMODE_HOST,
	GAMEMODE_JOIN,
	GAMEMODE_SPLITSCREEN
};

// name: inferred - choices of one split screen player, members named by the script functions that set them (0x4421c0..0x4422f2)
struct SplitScreenPlayer
{
	int m_car;				// +0x00
	int m_skin;				// +0x04
	int m_controller;		// +0x08
	int m_autoTransmission;	// +0x0C
};

// name: inferred - what the save menu shows about one slot
struct SaveGameInfo
{
	int m_unk0;				// +0x00
	int m_unk4;				// +0x04
	wchar_t m_name[32];		// +0x08, length not proven. From here on named after the keys in GetSaveGameInfo 0x4458c0
	int m_money;			// +0x48
	int m_car;				// +0x4C
	int m_unk50;			// +0x50, not 0 when the slot holds a game
	int m_difficulty;		// +0x54
	int m_careerCarSelected;	// +0x58
	int m_racesCompleted;	// +0x5C
	int m_slot;				// +0x60
};

// name: inferred - what belongs to one event, 0x4565c0 is its copy constructor. There the positions are copied one by one, not as a block.
// INSTANCE: FLATOUT 0x004565c0 ??0EventInfo@@QAE@ABU0@@Z
struct EventInfo
{
	// name: inferred - both expanded in 0x456da0, the first one when more is better, the second one for times
	// evidence: 0x00456da0 expands it, where the place of the call is above the limit of the compiler. Only likely: a plain form that matches replaces it
	__forceinline int GetPrize(int result) const
	{
		int place = 0;
		while (result < m_unk464[place] && place < 6)
			place++;
		if (m_unk464[place] == 0)
			return 0;
		return m_unk480[place];
	}
	int GetTimePrize(int time) const
	{
		int place = 0;
		while (time >= m_unk464[place] && place < 6)
			place++;
		if (m_unk464[place] == 0)
			return 0;
		return m_unk480[place];
	}

	int m_unk0;						// +0x000
	Vector3 m_positions[40];		// +0x004, the first one is the target of the curling and the bar of the high jump
	RigidBody *m_bodies[78];		// +0x1E4, 0x440f60 looks whether the first ten, the pins of the bowling, have fallen
	int m_hits[78];					// +0x31C, by the bonus type of the bodies counted from 100
	int m_unk454;					// +0x454, 0x440f60 does nothing more when it is set
	Array<Contact> m_contacts;		// +0x458
	int m_unk464[7];				// +0x464, 0x45e510 shows them as times or points for the first seven places
	int m_unk480[7];				// +0x480, 0x45e510 shows them as money for the same places, 0x4569e0 as points of the rings
};

// name: inferred - members named by the script functions that read and set them
class Game
{
public:
	Game();										// 0x0043d250
	~Game();									// 0x0043d4c0
	void Init();								// 0x0043d550
	int Run(int level, int playerCar);			// 0x0043e8c0
	int LoadLevel();							// 0x0043efc0
	void RegisterScript();						// 0x0043d770
	int GetNumLaps() const;						// 0x004404a0
	int GetAIHandicapLevel() const;				// 0x00440560
	int GetAIUpgradeLevel() const;				// 0x00440650
	const char *GetLevelGfxSetPath(int level) const;	// 0x00440720
	const char *GetLevelTrackPath(int level) const;	// 0x004407e0
	const char *GetLevelStagePath(int level) const;	// 0x004408a0
	int IsLevelUnlocked(int level) const;		// 0x00440960
	const char *GetLevelName(int level) const;	// 0x004409f0
	int StartLevel(int level);					// 0x0043ed70
	int UpdateSaveState();
	int ReadSystemData();
	void FinishReadSystemData();				// 0x00443f60
	int WriteSystemData();
	void FinishReadPlayerData();
	int WritePlayerData(int slot);
	int FinishWritePlayerData();
	int AdvanceSaveFlow();
	int AdvanceGetSaveInfo();					// 0x004443b0
	int AdvanceLoadPlayerProfile();				// 0x00444450
	int AdvanceSavePlayerProfile();				// 0x00444620
	int AdvanceCheckSaveDevice();				// 0x00444c10
	int AdvanceLoadOptions();					// 0x00444fb0
	int AdvanceSaveOptions();					// 0x00445260

	int UpdateDeviceStatus();					// 0x00444240
	void ClearDeviceChanged();					// 0x004442f0
	void StartSavePlayerProfile(int slot);		// 0x00444310
	void StartLoadOptions(int afterProfile);	// 0x00444350
	void StartSaveOptions(int afterProfile);	// 0x00444380
	void ReadSaveGameInfo();					// 0x004455a0

	void ClearSaveGameInfo(int slot)
	{
		m_saveGameInfo[slot].m_unk50 = 0;
		m_saveGameInfo[slot].m_unk0 = 0;
		m_saveGameInfoValid = 0;
	}
	bool IsSaveGameInfoValid() const { return m_saveGameInfoValid != 0; }

	// name: inferred - several players on one machine do a stunt event one after the other
	bool IsTakingTurns() const { return m_gameMode == GAMEMODE_SPLITSCREEN && m_eventType == EVENTTYPE_STUNT; }
	// name: inferred - expanded in 0x414580, 0x45b430 and 0x45b670. As one condition it decides there that GetPhrase is expanded and 0x451ab0 is called;
	// 0x43bd20, 0x43ed70 and 0x44c570 have the comparison written out
	bool IsNetworkGame() const { return m_gameMode == GAMEMODE_HOST || m_gameMode == GAMEMODE_JOIN; }

	void LoadStuntData();			// 0x00440aa0
	void Unk440e40();				// 0x00440e40
	void UpdateStuntHits();			// 0x00440f60
	void SetStuntModePlayerName(int player, const wchar_t *name);	// 0x00440f20
	bool IsLevelSelected() const { return m_levelSelected != 0; }
	void SelectLevel(int level)
	{
		m_currentLevel = level;
		m_levelSelected = 1;
	}

	int m_unk0;					// +0x000
	int m_unk4;					// +0x004
	int m_quit;					// +0x008
	int m_scriptsLoaded;		// +0x00C
	int m_unk10;				// +0x010
	int m_saveState;			// +0x014, SaveState
	SaveFile *m_saveFile;		// +0x018
	unsigned int m_lastSaveSlot;	// +0x01C
	int m_currentLevel;			// +0x020
	int m_unk24;				// +0x024
	int m_levelSelected;		// +0x028
	int m_unk2C;				// +0x02C, number of players who take turns
	int m_unk30;				// +0x030, the one whose turn it is
	wchar_t m_stuntModePlayerNames[4][15];		// +0x034
	SplitScreenPlayer m_splitScreenPlayers[4];	// +0x0AC
	Player *m_unkEC[4];			// +0x0EC, 0x458130 reads Player::m_unk2B0 of the first m_unk2C when players take turns
	int m_winnings[8];			// +0x0FC, name: string - "Winnings" of the level
	int m_unk11C[4];			// +0x11C, -1 at the start of Run
	int m_numSplitScreenPlayers;	// +0x12C
	int m_unk130;				// +0x130, the level that was loaded last
	int m_playerClass;			// +0x134
	int m_playerCar;			// +0x138
	int m_playerCarSkin;		// +0x13C
	const char *m_unk140;		// +0x140, 0x43efc0 sets it to an empty text
	int m_gameMode;				// +0x144
	int m_careerMode;			// +0x148
	int m_arenaMode;			// +0x14C
	int m_autoTransmission;		// +0x150
	int m_eventType;			// +0x154
	int m_subEventType;			// +0x158
	EventInfo m_eventInfo;		// +0x15C
	PlayerProfile m_profile;	// +0x5F8
	HighScores m_highScores;	// +0x780
	char m_pad2804[0xC];		// +0x2804
	RaceLoop m_raceLoop;		// +0x2810
	GUI *m_gui;					// +0x28F0, exists while the menu scripts run
	Player *m_localPlayer;		// +0x28F4
	bool m_localPlayerIsAI;		// +0x28F8
	void *m_unk28FC;			// +0x28FC, only its release in 0x43d4c0 is known
	Race *m_race;				// +0x2900
	int m_unk2904;				// +0x2904
	int m_unk2908;				// +0x2908
	Array<Player *> m_unk290C;	// +0x290C, 0x43efc0 adds the drivers it makes
	int m_unk2918;				// +0x2918, read by SaveOptions
	int m_unk291C;				// +0x291C
	int m_unk2920;				// +0x2920
	int m_unk2924;				// +0x2924
	int m_unk2928;				// +0x2928
	int m_unk292C;				// +0x292C
	int m_unk2930;				// +0x2930
	int m_saveFlowSlot;			// +0x2934, argument of LoadPlayerProfile and SavePlayerProfile
	int m_unk2938;				// +0x2938
	int m_unk293C;				// +0x293C
	int m_saveFlowResult;		// +0x2940, SaveFlowResult
	int m_unk2944;				// +0x2944
	int m_unk2948;				// +0x2948
	int m_unk294C;				// +0x294C
	int m_unk2950;				// +0x2950
	int m_unk2954;				// +0x2954
	int m_saveGameInfoValid;	// +0x2958
	SaveGameInfo m_saveGameInfo[8];	// +0x295C
	int m_unk2C7C;				// +0x2C7C
	int m_saveFlowDeviceStatus;	// +0x2C80, SaveFlowDeviceStatus
	int m_unk2C84;				// +0x2C84, copy of the device status
	int m_saveFlowState;		// +0x2C88, SaveFlowState
	int m_saveFlowStep;			// +0x2C8C
	int m_unk2C90;				// +0x2C90, not 0 when SaveOptions goes back to the two values below
	int m_unk2C94;				// +0x2C94, saved m_saveFlowState
	int m_unk2C98;				// +0x2C98, saved m_saveFlowStep
};

extern Game *g_game;	// 0x006a7ce0
extern const wchar_t *g_driverNames[7];	// 0x0068bc38
extern int g_unk6BFFD0;	// 0x006bffd0, last result of a level or of the menu ("MainResult"), a negative one ends Run

// name: string - values of the same names in data/settings/game.ini and data/settings/cars.cfg, see 0x43d550
extern float g_resetTimeAir;		// 0x0068b7d4
extern float g_resetTimeJam;		// 0x0068b7d8
extern float g_resetTimeOutOfTrack;	// 0x0068b7dc
extern float g_resetTimeIllegal1;	// 0x0068b7e0
extern float g_resetTimeIllegal2;	// 0x0068b7e4
extern int g_numPlayers;			// 0x006c0294
extern int g_numCars;				// 0x006c0298

// name: inferred - inline access to the global; some script functions load it before they read their arguments
inline Game *GetGame() { return g_game; }

// name: string - read by the script function "GetPaletteColor", number of entries not proven
extern unsigned int g_palette[256];	// 0x006c44e8

#endif
