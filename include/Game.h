// The game object: chosen event, level and players, set by the menu scripts.
// File name: inferred (script table "GameFlow" works on the object at 0x6a7ce0).
#ifndef GAME_H
#define GAME_H

#include "HighScores.h"
#include "Player.h"
#include "PlayerProfile.h"
#include "SaveDevice.h"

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

// name: inferred - members named by the script functions that read and set them
class Game
{
public:
	void RegisterScript();						// 0x0043d770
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

	void ClearSaveGameInfo(int slot)
	{
		m_saveGameInfo[slot].m_unk50 = 0;
		m_saveGameInfo[slot].m_unk0 = 0;
		m_saveGameInfoValid = 0;
	}
	bool IsSaveGameInfoValid() const { return m_saveGameInfoValid != 0; }

	// name: inferred - several players on one machine do a stunt event one after the other
	bool IsTakingTurns() const { return m_gameMode == GAMEMODE_SPLITSCREEN && m_eventType == EVENTTYPE_STUNT; }

	void SetStuntModePlayerName(int player, const wchar_t *name);	// 0x00440f20
	bool IsLevelSelected() const { return m_levelSelected != 0; }
	void SelectLevel(int level)
	{
		m_currentLevel = level;
		m_levelSelected = 1;
	}

	char m_pad0[8];				// +0x000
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
	int m_unkEC[16];			// +0x0EC
	int m_numSplitScreenPlayers;	// +0x12C
	int m_unk130;				// +0x130
	int m_playerClass;			// +0x134
	int m_playerCar;			// +0x138
	int m_playerCarSkin;		// +0x13C
	int m_unk140;				// +0x140
	int m_gameMode;				// +0x144
	int m_careerMode;			// +0x148
	int m_arenaMode;			// +0x14C
	int m_autoTransmission;		// +0x150
	int m_eventType;			// +0x154
	int m_subEventType;			// +0x158
	char m_pad15C[0x49C];		// +0x15C
	PlayerProfile m_profile;	// +0x5F8
	HighScores m_highScores;	// +0x780
	char m_pad2804[0xF0];		// +0x2804
	Player *m_localPlayer;		// +0x28F4
	bool m_localPlayerIsAI;		// +0x28F8
	char m_pad28F9[0x1F];		// +0x28F9
	int m_unk2918;				// +0x2918, read by SaveOptions
	char m_pad291C[0x14];		// +0x291C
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
	int m_unk2C90;				// +0x2C90
};

extern Game *g_game;	// 0x006a7ce0

// name: inferred - inline access to the global; some script functions load it before they read their arguments
inline Game *GetGame() { return g_game; }

// name: string - read by the script function "GetPaletteColor", number of entries not proven
extern unsigned int g_palette[];	// 0x006c44e8

#endif
