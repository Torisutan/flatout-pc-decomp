// Start and end of the program.
// File name: inferred (functions 0x4a6be0..0x4a7890 in address order, 0x4a6f30 is WinMain).
#ifndef STARTUP_H
#define STARTUP_H

#include <windows.h>
#include "Controller.h"
#include "File.h"
#include "FontManager.h"
#include "Game.h"
#include "Inventory.h"
#include "LuaTable.h"
#include "Scoring.h"

// name: inferred - how often each of the global objects was created, the last release deletes it
extern unsigned int g_numControllerManagerUsers;	// 0x006c5294
extern unsigned int g_numScriptHostUsers;			// 0x006c5298
extern unsigned int g_numFontManagerUsers;			// 0x006c529c
extern unsigned int g_numScoringManagerUsers;		// 0x006c52a0
extern unsigned int g_numGameUsers;					// 0x006c52a4
extern unsigned int g_numPlayerInventoryUsers;		// 0x006c52a8
extern unsigned int g_numDriverListUsers;			// 0x006c52ac

extern HINSTANCE g_instance;		// 0x006bffb4, name: inferred - first argument of WinMain
extern int g_setupOnly;				// 0x006c0044, name: string - set by "setup" and "-setup"
extern int g_resetSettings;			// 0x006c0040, name: inferred - 0x4a6d90 then resets the settings
extern int g_unk6BD924;				// 0x006bd924
extern int g_unk6BD928;				// 0x006bd928
extern bool g_unk6BD92D;			// 0x006bd92d
extern int g_unk6BD930;				// 0x006bd930, GameMode at the start of the menu

bool IsDirectXInstalled(const char *version);	// 0x004a6be0
INT_PTR CALLBACK DirectXDialogProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);	// 0x004a6ca0
void PlayVideoFile(const char *fileName);	// 0x004a6cf0
void PlayIntroVideos();				// 0x004a6d60
int RunProgram();					// 0x004a6d90
void SetProgramDirectory();			// 0x004a6ec0
// name: inferred - opens the archives that a script lists, expanded twice in 0x4a6f30
inline void OpenArchives(const char *fileName)
{
	if (FileExists(fileName, FILE_NOT_IN_ARCHIVE))
	{
		LuaState lua("unnamed");
		lua.RunFile(fileName, FILE_NOT_IN_ARCHIVE);
		LuaValue archives = lua["Archives"];
		int count = archives.GetCount();
		for (int i = 0; i < count; i++)
			OpenBfsArchive(archives[i + 1].ToString());
	}
}

bool InitGame();					// 0x004a72b0
void ShutdownGame();				// 0x004a7340
void RunMenu(int level, int playerCar);	// 0x004a74c0
void CreateControllerManager();		// 0x004a75b0
void CreateScriptHost();			// 0x004a7620
void ReleaseScriptHost();			// 0x004a7670
void CreateDriverList();			// 0x004a76e0
void ReleaseDriverList();			// 0x004a7740
void CreatePlayerInventory();		// 0x004a7790
void CreateGame();					// 0x004a77e0
void CreateScoringManager();		// 0x004a7840
void CreateFontManager();			// 0x004a7890

// name: inferred - these five delete the object with the last call like ReleaseScriptHost, expanded in 0x4a7340
inline void ReleaseControllerManager()
{
	if (g_numControllerManagerUsers > 0)
		g_numControllerManagerUsers--;
	if (g_controllerManager && g_numControllerManagerUsers == 0)
	{
		delete g_controllerManager;
		g_controllerManager = NULL;
	}
}

inline void ReleaseScoringManager()
{
	if (g_numScoringManagerUsers > 0)
		g_numScoringManagerUsers--;
	if (g_scoringManager && g_numScoringManagerUsers == 0)
	{
		delete g_scoringManager;
		g_scoringManager = NULL;
	}
}

inline void ReleaseGame()
{
	if (g_numGameUsers > 0)
		g_numGameUsers--;
	if (g_game && g_numGameUsers == 0)
	{
		delete g_game;
		g_game = NULL;
	}
}

inline void ReleasePlayerInventory()
{
	if (g_numPlayerInventoryUsers > 0)
		g_numPlayerInventoryUsers--;
	if (g_playerInventory && g_numPlayerInventoryUsers == 0)
	{
		delete g_playerInventory;
		g_playerInventory = NULL;
	}
}

inline void ReleaseFontManager()
{
	if (g_numFontManagerUsers > 0)
		g_numFontManagerUsers--;
	if (g_fontManager && g_numFontManagerUsers == 0)
	{
		delete g_fontManager;
		g_fontManager = NULL;
	}
}

void Unk501B90();					// 0x00501b90, sets the control word of the FPU with inline assembly

#endif
