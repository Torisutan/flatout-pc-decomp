// The player of the career: money, car, progress.
// File name: string ("PlayerProfile" is the name of the script class, 0x44d880).
#ifndef PLAYERPROFILE_H
#define PLAYERPROFILE_H

#include <string.h>
#include "GameString.h"
#include "LuaScript.h"

// name: inferred - the part that is written to the saved game, 0xFC bytes. Members are named after the script functions that use them.
struct PlayerProfileData
{
	unsigned char m_version;			// +0x00, 0x12
	wchar_t m_name[17];					// +0x02, length not proven, also the name of the saved game
	unsigned int m_money;				// +0x24
	int m_carType;						// +0x28
	int m_carClass;						// +0x2C
	int m_carSkin;						// +0x30
	int m_characterType;				// +0x34
	int m_carPrice;						// +0x38
	int m_careerModeCarSelected;		// +0x3C
	int m_autoTransmission;				// +0x40
	int m_easyDifficulty;				// +0x44
	int m_currentClass;					// +0x48
	int m_careerStarted;				// +0x4C
	int m_autosaveEnabled;				// +0x50
	int m_autosaveSlot;					// +0x54
	unsigned int m_totalKilometers;		// +0x58
	int m_unk5C;						// +0x5C
	int m_unk60;						// +0x60
	unsigned int m_totalMoneyCollected;	// +0x64
	unsigned int m_unk68;				// +0x68, sum of what SubtractMoney took
	int m_unk6C;						// +0x6C
	unsigned char m_levelCompleted[8];	// +0x70, one bit for each level
	unsigned char m_levelPosition[64];	// +0x78, 0xFF without a result
	int m_classEnabled[4];				// +0xB8
	unsigned char m_upgrades[40];		// +0xC8
	int m_numUpgrades;					// +0xF0
	int m_finishedClass;				// +0xF4
	int m_unkF8;						// +0xF8, missing in saved games older than version 0x12
};

// name: inferred - see GetLastRaceSmashScore
struct SmashScore
{
	int m_unk0;							// +0x00
	int m_money;						// +0x04
};

// name: string - "PlayerProfile"
class PlayerProfile
{
public:
	PlayerProfile();
	~PlayerProfile();					// 0x0044d7f0
	void Reset();
	void RegisterScript();
	void RegisterObject(lua_State *L, const char *name, PlayerProfile *object);
	void SetLevelCompleted(int level);
	unsigned int AddMoney(int money);
	int GetLevelPosition(int level) const;
	void StartCareer();
	int Save(unsigned char *data);
	int Load(const unsigned char *data);

	// name: inferred - inlined in the script functions of the same names
	unsigned int SubtractMoney(int money)
	{
		m_data.m_money -= money;
		m_data.m_unk68 += money;
		return m_data.m_money;
	}
	void SetName(const wchar_t *name)
	{
		int i = 0;
		while (name[i])
		{
			m_data.m_name[i] = name[i];
			i++;
		}
		m_data.m_name[i] = 0;
	}
	bool IsLevelCompleted(int level) const
	{
		bool completed = false;
		if (level > 0)
			completed = (m_data.m_levelCompleted[level >> 3] >> (level & 7)) & 1;
		return completed;
	}
	void SetLevelPosition(int level, int position)
	{
		if (level > 0)
			m_data.m_levelPosition[level] = position;
	}
	unsigned char GetUpgrade(int index) const
	{
		if (m_data.m_numUpgrades == 0)
			return 0;
		return m_data.m_upgrades[index];
	}
	int FindUpgrade(unsigned char upgrade) const
	{
		for (int i = 0; i < m_data.m_numUpgrades; i++)
		{
			if (m_data.m_upgrades[i] == upgrade)
				return i;
		}
		return -1;
	}
	void ResetUpgrades()
	{
		memset(m_data.m_upgrades, 0, sizeof(m_data.m_upgrades));
		m_data.m_numUpgrades = 0;
	}
	int GetSmashTotalMoney() const
	{
		int money = 0;
		for (int i = 0; i < 10; i++)
			money += m_smashScores[i].m_money;
		return money;
	}

	static const char *s_className;		// 0x006c5250

	SmashScore m_smashScores[10];		// +0x000
	PlayerProfileData m_data;			// +0x050
	int m_lastRacePosition;				// +0x14C
	unsigned int m_lastRaceWinning;		// +0x150
	int m_lastRaceFinished;				// +0x154
	WideString m_lastStuntScore;		// +0x158
	unsigned int m_classCompletionPrize;	// +0x174
	int m_possibleToFinishClass;		// +0x178
	int m_unlockAllClasses;				// +0x17C, set by 0x44d760, StartCareer enables the classes
	int m_unk180;						// +0x180, set by 0x44d760, StartCareer sets the money to 40000
	int m_unk184;						// +0x184, set by 0x44d760, StartCareer sets m_unkF8
};

// name: inferred - purpose not proven, takes one constant twice; the money is taken away when it returns something else than 0. It reads the
// time stamp counter with inline assembly further down, so it is not written.
int Unk44F330(int a, int b);	// 0x0044f330

typedef void (*ProfileUnlockFunction)(int);
extern ProfileUnlockFunction g_unk6C0064;	// 0x006c0064, the constructor of the profile sets it
extern const luaL_reg g_playerProfileFunctions[];	// 0x006598c0

#endif
