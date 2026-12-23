// Start and end of the program.
// File name: inferred (see Startup.h).
#define _WIN32_DCOM		// objbase.h declares CoInitializeEx only with it
#include "Startup.h"
#include <objbase.h>
#include <stdlib.h>
#include <string.h>
#include "Application.h"
#include "CommandLine.h"
#include "Controller.h"
#include "FontManager.h"
#include "Inventory.h"
#include "Phrases.h"
#include "SaveDevice.h"
#include "Scoring.h"
#include "ScriptHost.h"
#include "Settings.h"

HINSTANCE g_instance;
int g_setupOnly;
int g_resetSettings;
int g_unk6BD924;
int g_unk6BD928;
bool g_unk6BD92D;
CommandLine *g_commandLine;
unsigned int g_numControllerManagerUsers;
unsigned int g_numScriptHostUsers;
unsigned int g_numFontManagerUsers;
unsigned int g_numScoringManagerUsers;
unsigned int g_numPlayerInventoryUsers;

// FUNCTION: FLATOUT 0x004a6be0
// name: inferred - compares the version of DirectX in the registry with the wanted one
bool IsDirectXInstalled(const char *version)
{
	HKEY key;
	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\DirectX", 0, KEY_QUERY_VALUE, &key) < 0)
		return false;
	char installed[32];
	DWORD size = sizeof(installed);
	LONG result = RegQueryValueEx(key, "Version", NULL, NULL, (BYTE *)installed, &size);
	RegCloseKey(key);
	if (result >= 0 && size <= sizeof(installed))
	{
		if (strcmp(installed, version) < 0)
			return false;
		return true;
	}
	return false;
}

// FUNCTION: FLATOUT 0x004a6ca0
// name: inferred - the dialog 0x83 about a missing version of DirectX, 0x4a6f30 ends the program when it returns 1
INT_PTR CALLBACK DirectXDialogProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_COMMAND)
	{
		if (LOWORD(wParam) == IDOK)
		{
			EndDialog(window, IDOK);
			return TRUE;
		}
		if (LOWORD(wParam) == IDCANCEL)
		{
			EndDialog(window, IDCANCEL);
			return TRUE;
		}
	}
	return FALSE;
}

// FUNCTION: FLATOUT 0x004a6d60
// name: inferred - the four films at the start
void PlayIntroVideos()
{
	PlayVideoFile("data/video/empire.avi");
	PlayVideoFile("data/video/bugbear.avi");
	PlayVideoFile("data/video/nvidia.avi");
	PlayVideoFile("data/video/intro.avi");
}

// FUNCTION: FLATOUT 0x004a6d90
// name: inferred - opens the window and runs the game, returns 0 if it did not start
int RunProgram()
{
	g_unk6BD924 = 0;
	g_unk6BD928 = 0;
	g_unk6BD92D = false;
	if (((GameApplication *)g_application)->Start(g_instance, 0, g_setupOnly) == 1 && !g_setupOnly && InitGame())
	{
		if (g_resetSettings)
			g_settings.Reset();
		g_settings.Save("SaveGame/options.cfg");
		bool showVideos = !(g_commandLine && (g_commandLine->Find("-join") != -1 || g_commandLine->Find("-host") != -1));
		if (showVideos)
			PlayIntroVideos();
		RunMenu(g_unk6BD928, g_unk6BD924);
		return 1;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004a6ec0
// name: inferred - makes the folder of the exe the current one
void SetProgramDirectory()
{
	char path[4096];
	path[0] = 0;
	int i;
	for (i = GetModuleFileName(NULL, path, sizeof(path)) - 1; i > 0; i--)
	{
		if (path[i] == '/' || path[i] == '\\')
			break;
	}
	if (i > 0)
		path[i] = 0;
	SetCurrentDirectory(path);
}

// FUNCTION: FLATOUT 0x004a6f30
// name: sdk - entry point of a Windows program
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previousInstance, LPSTR commandLine, int showCommand)
{
	g_instance = instance;
	srand(timeGetTime());
	SetProgramDirectory();
	g_setupOnly = 0;
	if (commandLine && (!stricmp(commandLine, "setup") || !stricmp(commandLine, "-setup")))
		g_setupOnly = 1;
	CoInitializeEx(NULL, 0);
	if (!IsDirectXInstalled("4.09.00.0904"))
	{
		if (DialogBoxParam(instance, MAKEINTRESOURCE(0x83), NULL, DirectXDialogProc, 0) == 1)
			return -1;
	}
	Unk501B90();
	CreateScriptHost();
	g_scriptHost->Init();
	g_settings.m_controller = &g_selectedController;
	g_settings.Reset();
	g_settings.RegisterScript(g_scriptHost->m_lua->m_state);
	OpenArchives("filesystem.ini");
	OpenArchives("patch.ini");
	LoadLanguageNames();
	g_saveDevice = new DiskSaveDevice;
	g_commandLine = new CommandLine(commandLine);
	g_settings.Load("SaveGame/options.cfg");
	if (RunProgram())
		ShutdownGame();
	CoUninitialize();
	delete g_commandLine;
	ReleaseScriptHost();
	return 0;
}

// FUNCTION: FLATOUT 0x004a75b0
// name: inferred - makes the object unless it exists, and counts
void CreateControllerManager()
{
	if (!g_controllerManager && g_numControllerManagerUsers == 0)
		g_controllerManager = new ControllerManager;
	g_numControllerManagerUsers++;
}

// FUNCTION: FLATOUT 0x004a7620
// name: inferred - see 0x4a75b0
void CreateScriptHost()
{
	if (!g_scriptHost && g_numScriptHostUsers == 0)
		g_scriptHost = new ScriptHost;
	g_numScriptHostUsers++;
}

// FUNCTION: FLATOUT 0x004a7670
// name: inferred - deletes the object with the last call
void ReleaseScriptHost()
{
	if (g_numScriptHostUsers > 0)
		g_numScriptHostUsers--;
	if (g_scriptHost && g_numScriptHostUsers == 0)
	{
		delete g_scriptHost;
		g_scriptHost = NULL;
	}
}

// FUNCTION: FLATOUT 0x004a7790
// name: inferred - see 0x4a75b0
void CreatePlayerInventory()
{
	if (!g_playerInventory && g_numPlayerInventoryUsers == 0)
		g_playerInventory = new PlayerInventory;
	g_numPlayerInventoryUsers++;
}

// FUNCTION: FLATOUT 0x004a7840
// name: inferred - see 0x4a75b0
void CreateScoringManager()
{
	if (!g_scoringManager && g_numScoringManagerUsers == 0)
		g_scoringManager = new ScoringManager;
	g_numScoringManagerUsers++;
}

// FUNCTION: FLATOUT 0x004a7890
// name: inferred - see 0x4a75b0
void CreateFontManager()
{
	if (!g_fontManager && g_numFontManagerUsers == 0)
		g_fontManager = new FontManager;
	g_numFontManagerUsers++;
}
