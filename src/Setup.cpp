// Choice of the display mode, sound output and language, kept in Savegame/device.cfg and changed in a dialog at the start.
// File name: inferred (functions 0x436d50..0x4384b0). The numbers of the dialog items are those of the dialog 101 in the exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <time.h>
#include "Application.h"
#include "Controller.h"
#include "File.h"
#include "FMOD.h"
#include "Game.h"
#include "LuaTable.h"
#include "Music.h"
#include "Phrases.h"
#include "Random.h"
#include "Settings.h"
#include "Setup.h"
#include "Sound.h"
#include "Texture.h"
#include "VectorMath.h"

int g_languages[MAX_LANGUAGES];
int g_languageIds[MAX_LANGUAGES];
HANDLE g_dialogPicture;
DeviceConfig g_startConfig;
DeviceConfig g_deviceConfig;
RenderDeviceList *g_renderDevices;
HICON g_icon;
int g_displayDevice;
int g_numLanguages;
int g_defaultLanguage;
Array<DisplayDevice> g_displayDevices;

RenderDevice *g_displayAdapter;
int g_unk6C0018;
float g_screenScaleX;
float g_screenScaleY;
unsigned int g_numTextureUsers;
int g_mixRates[4] = { 11025, 22050, 44100, 48000 };
int g_speakerModes[6] = { 2, 4, 1, 3, 5, 0 };
int g_wideMessages = -1;
char g_dialogText[1024];

// FUNCTION: FLATOUT 0x00436d50
// name: inferred - sends a text to a dialog item, as wide characters from Windows 2000 on
static LRESULT SendDlgItemText(HWND dialog, int item, UINT message, WPARAM wParam, const wchar_t *text)
{
	if (g_wideMessages == -1)
	{
		OSVERSIONINFOA version;
		g_wideMessages = 0;
		version.dwOSVersionInfoSize = sizeof(version);
		if (GetVersionExA(&version))
		{
			if (version.dwPlatformId == VER_PLATFORM_WIN32_NT && version.dwMajorVersion >= 5)
				g_wideMessages = 1;
			else
				g_wideMessages = 0;
		}
	}
	if (g_wideMessages)
		return SendDlgItemMessageW(dialog, item, message, wParam, (LPARAM)text);
	wcstombs(g_dialogText, text, sizeof(g_dialogText));
	return SendDlgItemMessageA(dialog, item, message, wParam, (LPARAM)g_dialogText);
}

// FUNCTION: FLATOUT 0x00436e20
// name: inferred - returns 0 when there is no usable file, then the defaults are set
int ReadDeviceConfig(const char *fileName)
{
	int found = 0;
	if (FileExists(fileName, FILE_NOT_IN_ARCHIVE))
	{
		File file;
		file.Open(fileName, FILE_NOT_IN_ARCHIVE | FILE_UNK8 | STREAM_READ);
		int size = file.GetSize();
		if (size == sizeof(g_deviceConfig))
		{
			file.Read(&g_deviceConfig, size);
			if (g_deviceConfig.m_version == DEVICE_CONFIG_VERSION)
				found = 1;
		}
		file.Close();
	}
	if (!found)
	{
		memset(&g_deviceConfig, 0, sizeof(g_deviceConfig));
		g_deviceConfig.m_version = DEVICE_CONFIG_VERSION;
		g_deviceConfig.m_width = 1024;
		g_deviceConfig.m_height = 768;
		g_deviceConfig.m_colorDepth = 16;
		g_deviceConfig.m_unk94 = 1;
		g_deviceConfig.m_anisotropy = 1;
		g_deviceConfig.m_unk90 = 2;
		g_deviceConfig.m_unk98 = 0;
		g_deviceConfig.m_language = g_defaultLanguage;
		FSOUND_SetOutput(-1);
		g_deviceConfig.m_soundOutput = FSOUND_GetOutput();
		g_deviceConfig.m_soundDriver = 0;
		FSOUND_SetOutput(g_deviceConfig.m_soundOutput);
		strcpy(g_deviceConfig.m_soundDriverName, FSOUND_GetDriverName(0));
		g_deviceConfig.m_mixRate = 1;
		g_deviceConfig.m_unk60 = 0;
		g_deviceConfig.m_speakerMode = 1;
	}
	g_startConfig = g_deviceConfig;
	return found;
}

// FUNCTION: FLATOUT 0x00436f80
// name: inferred - looks up the language, sound driver and display mode of the settings, 0 when one of them does not exist any more
int CheckDeviceConfig()
{
	for (int i = 0; i < g_numLanguages; i++)
	{
		if (g_deviceConfig.m_language == g_languages[i])
		{
			FSOUND_SetOutput(g_deviceConfig.m_soundOutput);
			bool valid = g_deviceConfig.m_soundDriver < FSOUND_GetNumDrivers()
				&& strcmp(g_deviceConfig.m_soundDriverName, FSOUND_GetDriverName(g_deviceConfig.m_soundDriver)) == 0;
			if (!valid)
			{
				FSOUND_SetOutput(-1);
				g_deviceConfig.m_soundOutput = FSOUND_GetOutput();
				g_deviceConfig.m_soundDriver = 0;
				FSOUND_SetOutput(g_deviceConfig.m_soundOutput);
				strcpy(g_deviceConfig.m_soundDriverName, FSOUND_GetDriverName(0));
				return 0;
			}
			for (unsigned int device = 0; device < g_displayDevices.GetCount(); device++)
			{
				if (g_displayDevices[device].m_adapter->m_identifier == g_deviceConfig.m_adapter)
				{
					g_displayDevice = device;
					Array<DisplayMode *> &modes = g_displayDevices[device].m_adapter->m_modes;
					for (unsigned int j = 0; j < modes.GetCount(); j++)
					{
						DisplayMode *mode = modes[j];
						if (mode->m_width == g_deviceConfig.m_width && mode->m_height == g_deviceConfig.m_height
							&& mode->m_colorDepth == g_deviceConfig.m_colorDepth)
						{
							for (int k = 0; k < mode->m_numRefreshRates; k++)
							{
								if (mode->m_refreshRates[k] == g_deviceConfig.m_refreshRate
									&& (g_deviceConfig.m_multisample == 0 || (mode->m_multisampleTypes & (1 << g_deviceConfig.m_multisample))))
									return 1;
							}
						}
					}
					return 0;
				}
			}
			return 0;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00437160
// name: inferred - loads the texts of the chosen language and writes them into the dialog
static void UpdateDialogTexts(HWND dialog)
{
	LoadPhrases(g_deviceConfig.m_language);
	SendDlgItemText(dialog, 1037, WM_SETTEXT, 0, GetPhrase(909));
	SendDlgItemText(dialog, IDOK, WM_SETTEXT, 0, GetPhrase(937));
	SendDlgItemText(dialog, IDCANCEL, WM_SETTEXT, 0, GetPhrase(938));
	SendDlgItemText(dialog, 1113, WM_SETTEXT, 0, GetPhrase(910));
	SendDlgItemText(dialog, 1114, WM_SETTEXT, 0, GetPhrase(911));
	SendDlgItemText(dialog, 1115, WM_SETTEXT, 0, GetPhrase(912));
	SendDlgItemText(dialog, 1116, WM_SETTEXT, 0, GetPhrase(913));
	SendDlgItemText(dialog, 1027, WM_SETTEXT, 0, GetPhrase(914));
	SendDlgItemText(dialog, 1026, WM_SETTEXT, 0, GetPhrase(920));
	SendDlgItemText(dialog, 1118, WM_SETTEXT, 0, GetPhrase(924));
	SendDlgItemText(dialog, 1119, WM_SETTEXT, 0, GetPhrase(927));
	SendDlgItemText(dialog, 1033, WM_SETTEXT, 0, GetPhrase(934));
	SendDlgItemText(dialog, 1120, WM_SETTEXT, 0, GetPhrase(935));
	SendDlgItemText(dialog, 1121, WM_SETTEXT, 0, GetPhrase(925));
	SendDlgItemText(dialog, 1003, WM_SETTEXT, 0, GetPhrase(922));
	SendDlgItemText(dialog, 1102, WM_SETTEXT, 0, GetPhrase(936));
	SendDlgItemMessageA(dialog, 1014, CB_RESETCONTENT, 0, 0);
	for (unsigned int i = 0; i < 6; i++)
	{
		LRESULT index = SendDlgItemText(dialog, 1014, CB_ADDSTRING, 0, GetPhrase(928 + i));
		SendDlgItemMessageA(dialog, 1014, CB_SETITEMDATA, index, i);
	}
	SendDlgItemMessageA(dialog, 1014, CB_SETCURSEL, g_deviceConfig.m_speakerMode, 0);
}

static void FillRefreshRates(HWND dialog);

// FUNCTION: FLATOUT 0x00437560
// name: inferred - lists the display modes of the chosen adapter
static void FillDisplayModes(HWND dialog)
{
	SendDlgItemMessageA(dialog, 1001, CB_RESETCONTENT, 0, 0);
	Array<DisplayMode *> &modes = g_displayDevices[g_displayDevice].m_adapter->m_modes;
	for (unsigned int i = 0; i < modes.GetCount(); i++)
	{
		char text[80];
		DisplayMode *mode = modes[i];
		sprintf(text, "%ld x %ld x %ld", mode->m_width, mode->m_height, mode->m_colorDepth);
		LRESULT index = SendDlgItemMessageA(dialog, 1001, CB_ADDSTRING, 0, (LPARAM)text);
		SendDlgItemMessageA(dialog, 1001, CB_SETITEMDATA, index, i);
		if (mode == g_displayDevices[g_displayDevice].m_mode)
			SendDlgItemMessageA(dialog, 1001, CB_SETCURSEL, index, 0);
	}
	SendDlgItemMessageA(dialog, 1085, TBM_SETRANGE, FALSE, MAKELONG(1, g_displayDevices[g_displayDevice].m_caps.m_maxAnisotropy));
	SendDlgItemMessageA(dialog, 1085, TBM_SETPOS, TRUE, g_displayDevices[g_displayDevice].m_anisotropy);
	g_deviceConfig.m_anisotropy = g_displayDevices[g_displayDevice].m_anisotropy;
	FillRefreshRates(dialog);
}

// FUNCTION: FLATOUT 0x004376c0
// name: inferred - lists the sound drivers of the chosen output
static void FillSoundDrivers(HWND dialog)
{
	SendDlgItemMessageA(dialog, 1101, CB_RESETCONTENT, 0, 0);
	int selected = 0;
	FSOUND_SetOutput(g_deviceConfig.m_soundOutput);
	int count = FSOUND_GetNumDrivers();
	int first = 0;
	for (int i = 0; i < count; i++)
	{
		LRESULT index = SendDlgItemMessageA(dialog, 1101, CB_ADDSTRING, 0, (LPARAM)FSOUND_GetDriverName(i));
		SendDlgItemMessageA(dialog, 1101, CB_SETITEMDATA, index, i);
		if (i == g_deviceConfig.m_soundDriver)
		{
			SendDlgItemMessageA(dialog, 1101, CB_SETCURSEL, index, 0);
			selected = 1;
		}
		else if (i == 0)
			first = index;
	}
	if (!selected)
		SendDlgItemMessageA(dialog, 1101, CB_SETCURSEL, first, 0);
}

// FUNCTION: FLATOUT 0x00437780
// name: inferred - lists the refresh rates and the kinds of multisampling of the chosen mode
static void FillRefreshRates(HWND dialog)
{
	wchar_t text[80];
	SendDlgItemMessageA(dialog, 1012, CB_RESETCONTENT, 0, 0);
	SendDlgItemMessageA(dialog, 1013, CB_RESETCONTENT, 0, 0);
	DisplayMode *mode = g_displayDevices[g_displayDevice].m_mode;
	int oldRefreshRate = g_displayDevices[g_displayDevice].m_refreshRate;
	int oldMultisample = g_displayDevices[g_displayDevice].m_multisample;
	int refreshRate = 0;
	int multisample = 0;
	int selected = 0;
	int count = mode->m_numRefreshRates;
	for (int i = 0; i < count; i++)
	{
		if (mode->m_refreshRates[i] == 0)
			swprintf(text, L"%s", GetPhrase(921));
		else
			swprintf(text, L"%i Hz", mode->m_refreshRates[i]);
		LRESULT index = SendDlgItemText(dialog, 1012, CB_ADDSTRING, 0, text);
		int rate = mode->m_refreshRates[i];
		SendDlgItemMessageA(dialog, 1012, CB_SETITEMDATA, index, rate);
		if (!selected)
		{
			SendDlgItemMessageA(dialog, 1012, CB_SETCURSEL, index, 0);
			selected = 1;
		}
		if (oldRefreshRate == rate)
		{
			SendDlgItemMessageA(dialog, 1012, CB_SETCURSEL, index, 0);
			refreshRate = rate;
			selected = 1;
		}
	}
	LRESULT index = SendDlgItemText(dialog, 1013, CB_ADDSTRING, 0, GetPhrase(915));
	SendDlgItemMessageA(dialog, 1013, CB_SETITEMDATA, index, 0);
	SendDlgItemMessageA(dialog, 1013, CB_SETCURSEL, index, 0);
	int samples = 2;
	int types = mode->m_multisampleTypes;
	for (; samples <= 16; samples++)
	{
		if (types & (1 << samples))
		{
			swprintf(text, L"%i %s", samples, GetPhrase(916));
			index = SendDlgItemText(dialog, 1013, CB_ADDSTRING, 0, text);
			SendDlgItemMessageA(dialog, 1013, CB_SETITEMDATA, index, samples);
			if (oldMultisample == samples)
			{
				SendDlgItemMessageA(dialog, 1013, CB_SETCURSEL, index, 0);
				multisample = samples;
			}
		}
	}
	DisplayDevice &device = g_displayDevices[g_displayDevice];
	device.m_refreshRate = refreshRate;
	g_deviceConfig.m_refreshRate = refreshRate;
	device.m_multisample = multisample;
	g_deviceConfig.m_multisample = multisample;
}

// FUNCTION: FLATOUT 0x00437a30
// name: inferred - procedure of the dialog
BOOL CALLBACK SetupDialogProc(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_INITDIALOG)
	{
		SendDlgItemMessageA(dialog, 1000, CB_RESETCONTENT, 0, 0);
		int outputs[4] = { 2, 1, 7, 0 };
		const char *outputNames[4] = { "Direct Sound", "Windows Multimedia Waveout", "ASIO", "NoSound" };
		int selectedOutput = 0;
		for (unsigned int i = 0; i < 4; i++)
		{
			FSOUND_SetOutput(outputs[i]);
			if (FSOUND_GetNumDrivers())
			{
				LRESULT index = SendDlgItemMessageA(dialog, 1010, CB_ADDSTRING, 0, (LPARAM)outputNames[i]);
				SendDlgItemMessageA(dialog, 1010, CB_SETITEMDATA, index, outputs[i]);
				if (outputs[i] == g_deviceConfig.m_soundOutput)
					selectedOutput = index;
			}
		}
		for (unsigned int j = 0; j < g_displayDevices.GetCount(); j++)
		{
			LRESULT index = SendDlgItemMessageA(dialog, 1000, CB_ADDSTRING, 0, (LPARAM)g_displayDevices[j].m_adapter->GetName());
			SendDlgItemMessageA(dialog, 1000, CB_SETITEMDATA, index, j);
			if (g_displayDevices[j].m_adapter->m_identifier == g_deviceConfig.m_adapter)
				g_displayDevice = j;
		}
		SendDlgItemMessageA(dialog, 1000, CB_SETCURSEL, g_displayDevice, 0);
		SendDlgItemMessageA(dialog, 1010, CB_SETCURSEL, selectedOutput, 0);
		SendDlgItemMessageA(dialog, 1003, BM_SETCHECK, g_deviceConfig.m_unk94 ? BST_CHECKED : BST_UNCHECKED, 0);
		EnableWindow(GetDlgItem(dialog, 1061), FALSE);
		SendDlgItemMessageA(dialog, 1061, BM_SETCHECK, BST_UNCHECKED, 0);
		for (unsigned int k = 0; k < 6; k++)
		{
			LRESULT index = SendDlgItemText(dialog, 1014, CB_ADDSTRING, 0, GetPhrase(928 + k));
			SendDlgItemMessageA(dialog, 1014, CB_SETITEMDATA, index, k);
		}
		SendDlgItemMessageA(dialog, 1014, CB_SETCURSEL, g_deviceConfig.m_speakerMode, 0);
		LRESULT rate = SendDlgItemMessageA(dialog, 1028, CB_ADDSTRING, 0, (LPARAM)"11 khz");
		SendDlgItemMessageA(dialog, 1028, CB_SETITEMDATA, rate, 0);
		rate = SendDlgItemMessageA(dialog, 1028, CB_ADDSTRING, 0, (LPARAM)"22 khz");
		SendDlgItemMessageA(dialog, 1028, CB_SETITEMDATA, rate, 1);
		rate = SendDlgItemMessageA(dialog, 1028, CB_ADDSTRING, 0, (LPARAM)"44 khz");
		SendDlgItemMessageA(dialog, 1028, CB_SETITEMDATA, rate, 2);
		rate = SendDlgItemMessageA(dialog, 1028, CB_ADDSTRING, 0, (LPARAM)"48 khz");
		SendDlgItemMessageA(dialog, 1028, CB_SETITEMDATA, rate, 3);
		SendDlgItemMessageA(dialog, 1028, CB_SETCURSEL, g_deviceConfig.m_mixRate, 0);
		SendDlgItemMessageA(dialog, 1102, BM_SETCHECK, g_deviceConfig.m_unk60 ? BST_CHECKED : BST_UNCHECKED, 0);
		for (int m = 0; m < g_numLanguages; m++)
		{
			int language = g_languages[m];
			const wchar_t *name = g_missingPhrase;
			if (g_languageNames)
				name = g_languageNames->m_names[language];
			LRESULT index = SendDlgItemText(dialog, 1011, CB_ADDSTRING, 0, name);
			SendDlgItemMessageA(dialog, 1011, CB_SETITEMDATA, index, language);
		}
		SendDlgItemText(dialog, 1011, CB_SELECTSTRING, (WPARAM)-1,
			!g_languageNames ? g_missingPhrase : g_languageNames->m_names[g_deviceConfig.m_language]);
		if (g_numLanguages <= 1)
		{
			EnableWindow(GetDlgItem(dialog, 1011), FALSE);
			EnableWindow(GetDlgItem(dialog, 1037), FALSE);
		}
		SendMessageA(dialog, WM_SETICON, ICON_BIG, (LPARAM)g_icon);
		SendMessageA(dialog, WM_SETICON, ICON_SMALL, (LPARAM)g_icon);
		SendDlgItemMessageA(dialog, 1020, BM_SETIMAGE, IMAGE_BITMAP, (LPARAM)g_dialogPicture);
		FillDisplayModes(dialog);
		FillSoundDrivers(dialog);
		UpdateDialogTexts(dialog);
		return TRUE;
	}
	if (message == WM_NOTIFY)
	{
		if (((NMHDR *)lParam)->idFrom == 1085)
		{
			if (((NMHDR *)lParam)->code == NM_RELEASEDCAPTURE)
			{
				int anisotropy = SendDlgItemMessageA(dialog, 1085, TBM_GETPOS, 0, 0);
				g_deviceConfig.m_anisotropy = g_displayDevices[g_displayDevice].m_anisotropy = anisotropy;
			}
			return TRUE;
		}
	}
	else if (message == WM_COMMAND)
	{
		if (LOWORD(wParam) == IDOK)
		{
			g_deviceConfig.m_unk94 = SendDlgItemMessageA(dialog, 1003, BM_GETCHECK, 0, 0) == BST_CHECKED;
			g_deviceConfig.m_unk60 = SendDlgItemMessageA(dialog, 1102, BM_GETCHECK, 0, 0) == BST_CHECKED;
			g_deviceConfig.m_adapter = g_displayDevices[g_displayDevice].m_adapter->m_identifier;
			g_deviceConfig.m_width = g_displayDevices[g_displayDevice].m_mode->m_width;
			g_deviceConfig.m_height = g_displayDevices[g_displayDevice].m_mode->m_height;
			g_deviceConfig.m_colorDepth = g_displayDevices[g_displayDevice].m_mode->m_colorDepth;
			EndDialog(dialog, 1);
			return TRUE;
		}
		if (LOWORD(wParam) == IDCANCEL)
		{
			EndDialog(dialog, 2);
			return TRUE;
		}
		if (LOWORD(wParam) == 1020)
		{
			if ((int)ShellExecuteA(dialog, "open", "http://www.flatoutgame.com/", NULL, NULL, SW_SHOWNORMAL) <= 32)
				ShellExecuteA(dialog, "open", "iexplore.exe", "http://www.flatoutgame.com/", NULL, SW_SHOWNORMAL);
			return TRUE;
		}
		if (HIWORD(wParam) == CBN_SELENDOK)
		{
			int index = SendMessageA((HWND)lParam, CB_GETCURSEL, 0, 0);
			int value = SendMessageA((HWND)lParam, CB_GETITEMDATA, index, 0);
			if (index != CB_ERR)
			{
				switch (LOWORD(wParam))
				{
				case 1000:
					if (value != g_displayDevice)
					{
						g_displayDevice = value;
						FillDisplayModes(dialog);
					}
					break;
				case 1010:
					if (g_deviceConfig.m_soundOutput != value)
					{
						g_deviceConfig.m_soundDriver = 0;
						FSOUND_SetOutput(value);
						strcpy(g_deviceConfig.m_soundDriverName, FSOUND_GetDriverName(0));
					}
					g_deviceConfig.m_soundOutput = value;
					FillSoundDrivers(dialog);
					break;
				case 1101:
					g_deviceConfig.m_soundDriver = value;
					FSOUND_SetOutput(g_deviceConfig.m_soundOutput);
					strcpy(g_deviceConfig.m_soundDriverName, FSOUND_GetDriverName(value));
					break;
				case 1014:
					g_deviceConfig.m_speakerMode = value;
					break;
				case 1001:
				{
					Array<DisplayMode *> &modes = g_displayDevices[g_displayDevice].m_adapter->m_modes;
					g_displayDevices[g_displayDevice].m_modeIndex = value;
					g_displayDevices[g_displayDevice].m_mode = modes[value];
					FillRefreshRates(dialog);
					break;
				}
				case 1012:
					g_displayDevices[g_displayDevice].m_refreshRate = value;
					g_deviceConfig.m_refreshRate = value;
					break;
				case 1013:
					g_displayDevices[g_displayDevice].m_multisample = value;
					g_deviceConfig.m_multisample = value;
					break;
				case 1011:
					g_deviceConfig.m_language = value;
					UpdateDialogTexts(dialog);
					FillRefreshRates(dialog);
					break;
				case 1028:
					g_deviceConfig.m_mixRate = value;
					break;
				}
			}
			return TRUE;
		}
	}
	return FALSE;
}

// FUNCTION: FLATOUT 0x00438320
// name: inferred - sets the language of Windows and options that fit the adapter, saves the options
void SetDefaultConfig(RenderDevice *adapter)
{
	g_deviceConfig.m_language = g_defaultLanguage;
	int language = PRIMARYLANGID(GetUserDefaultLangID());
	for (int i = 0; i < g_numLanguages; i++)
	{
		if (language == g_languageIds[i])
		{
			g_deviceConfig.m_language = g_languages[i];
			break;
		}
	}
	AdapterCaps caps = *adapter->GetCaps();
	switch (GetAdapterClass(caps))
	{
	case 0:
		g_settings.m_textureQuality = 4;
		g_settings.m_trackDetail = 2;
		g_settings.m_unk60 = 1;
		g_settings.m_alphaBlend = 1;
		g_settings.m_sunFlare = 1;
		g_deviceConfig.m_width = 1024;
		g_deviceConfig.m_height = 768;
		g_deviceConfig.m_colorDepth = 32;
		g_deviceConfig.m_unk94 = 1;
		break;
	case 1:
		g_settings.m_textureQuality = 3;
		g_settings.m_trackDetail = 2;
		g_settings.m_unk60 = 0;
		g_settings.m_alphaBlend = 0;
		g_settings.m_sunFlare = 1;
		g_deviceConfig.m_width = 800;
		g_deviceConfig.m_height = 600;
		g_deviceConfig.m_colorDepth = 16;
		g_deviceConfig.m_unk94 = 1;
		break;
	case 2:
		g_settings.m_textureQuality = 2;
		g_settings.m_trackDetail = 2;
		g_settings.m_unk60 = 0;
		g_settings.m_alphaBlend = 0;
		g_settings.m_sunFlare = 1;
		g_deviceConfig.m_width = 800;
		g_deviceConfig.m_height = 600;
		g_deviceConfig.m_colorDepth = 16;
		g_deviceConfig.m_unk94 = 1;
		break;
	case 3:
		g_settings.m_textureQuality = 0;
		g_settings.m_trackDetail = 1;
		g_settings.m_unk60 = 0;
		g_settings.m_alphaBlend = 0;
		g_settings.m_sunFlare = 0;
		g_deviceConfig.m_width = 640;
		g_deviceConfig.m_height = 480;
		g_deviceConfig.m_colorDepth = 16;
		g_deviceConfig.m_unk94 = 0;
		break;
	default:
		__assume(0);	// evidence: 0x4383ba jumps through the table without a range check
	}
	g_deviceConfig.m_unk90 = 2;
	g_settings.Save("SaveGame/options.cfg");
}

// FUNCTION: FLATOUT 0x004384b0
// name: inferred - reads the language settings and device.cfg, shows the dialog when it is needed or asked for, opens the window and
// the sound output. 0x501b90, which has inline assembly for the control word of the FPU, is expanded before the calls of SetState and
// after LoadShaders, here as in the exe. The exe expands the opening and closing of device.cfg as well, here they are calls.
int GameApplication::Start(HINSTANCE instance, int showDialog, int dialogOnly)
{
	m_instance = instance;
	{
		LuaState lua("unnamed");
		lua.RunFile("data/language/version.ini", 0);
		g_settings.m_productVersion = lua["ProductVersion"].ToInt();
		g_defaultLanguage = lua["DefaultLanguage"].ToInt();
		LuaValue languages = lua["Languages"];
		int count = luaL_getn(languages.m_state, languages.m_index);
		g_numLanguages = count;
		for (int i = 0; i < count; i++)
		{
			LuaStackGuard guard(lua.m_state);
			LuaValue language = languages[i + 1];
			g_languages[i] = language.GetInt("File");
			g_languageIds[i] = language.GetInt("Id");
		}
	}
	SeedRandom(time(NULL));
	int useDefaults = 0;
	if (!ReadDeviceConfig("Savegame/device.cfg"))
	{
		useDefaults = 1;
		showDialog = 1;
	}
	if (dialogOnly)
		showDialog = 1;
	g_renderDevices = new RenderDeviceList;
	if (g_renderDevices->m_count == 0)
		return -1;
	g_icon = LoadIconA(instance, MAKEINTRESOURCEA(102));
	RenderDeviceList *devices = g_renderDevices;
	if (useDefaults)
		SetDefaultConfig(devices->m_next->m_item);
	for (ListNode<RenderDevice *> *node = devices->m_next; node != devices; node = node->m_next)
	{
		DisplayDevice device;
		device.m_adapter = node->m_item;
		device.m_mode = NULL;
		device.m_modeIndex = 0;
		device.m_refreshRate = g_deviceConfig.m_refreshRate;
		device.m_multisample = g_deviceConfig.m_multisample;
		device.m_anisotropy = g_deviceConfig.m_anisotropy;
		device.m_caps = *device.m_adapter->GetCaps();
		if ((unsigned int)device.m_anisotropy > device.m_caps.m_maxAnisotropy)
			device.m_anisotropy = device.m_caps.m_maxAnisotropy;
		Array<DisplayMode *> &modes = device.m_adapter->m_modes;
		for (unsigned int i = 0; i < modes.GetCount(); i++)
		{
			if (modes[i]->m_width == g_deviceConfig.m_width && modes[i]->m_height == g_deviceConfig.m_height
				&& modes[i]->m_colorDepth == g_deviceConfig.m_colorDepth)
			{
				device.m_modeIndex = i;
				device.m_mode = modes[i];
				break;
			}
		}
		if (!device.m_mode && modes.GetCount() != 0)
			device.m_mode = modes[0];
		g_displayDevices.Add(device);
	}
	if (!CheckDeviceConfig())
	{
		SetDefaultConfig(devices->m_next->m_item);
		showDialog = 1;
	}
	LoadPhrases(g_deviceConfig.m_language);
	if (showDialog)
	{
		g_dialogPicture = LoadImageA(instance, MAKEINTRESOURCEA(130), IMAGE_BITMAP, 0, 0, 0);
		int result = DialogBoxParamA(instance, MAKEINTRESOURCEA(101), NULL, SetupDialogProc, 0);
		DeleteObject(g_dialogPicture);
		if (result == 0)
			return 0;
		if (result != 1)
			return 2;
		{
			File file("Savegame/device.cfg", FILE_NOT_IN_ARCHIVE | FILE_UNK8 | STREAM_WRITE);
			file.Write(&g_deviceConfig, sizeof(g_deviceConfig));
			file.Close();
		}
		if (dialogOnly)
			return 1;
	}
	LoadPhrases(g_deviceConfig.m_language);
	DisplayDevice &device = g_displayDevices[g_displayDevice];
	g_settings.m_language = g_deviceConfig.m_language;
	g_displayAdapter = device.m_adapter;
	HCURSOR cursor = LoadCursorA(NULL, IDC_ARROW);
	int flags = 0;
	if (g_deviceConfig.m_unk94)
		flags = 1;
	m_unk3C = 1;
	flags |= 0x10;
	if (device.m_caps.m_flags & 8)
	{
		flags |= 8;
		m_unk38 = 1;
	}
	g_window = device.m_adapter->Open(NULL, instance, "Flat-Out", g_icon, cursor, device.m_mode, g_deviceConfig.m_refreshRate,
		g_deviceConfig.m_multisample, flags);
	if (!g_window)
	{
		g_displayAdapter->Close();
		g_deviceConfig.m_unk94 = 0;
		flags &= ~1;
		g_window = device.m_adapter->Open(NULL, instance, "Flat-Out", g_icon, cursor, device.m_mode, g_deviceConfig.m_refreshRate,
			g_deviceConfig.m_multisample, flags);
		if (!g_window)
		{
			g_displayAdapter->Close();
			MessageBoxA(NULL, "Cannot open display mode", "Flat-Out error", MB_ICONINFORMATION);
			return 0;
		}
	}
	g_displayAdapter->SetTextureQuality(g_settings.m_textureQuality);
	SetFloatingPointMode();
	g_displayAdapter->SetState(6, g_deviceConfig.m_unk90);
	int filter = 1;
	if (g_deviceConfig.m_anisotropy > 1)
		filter = 2;
	g_displayAdapter->SetState(5, filter);
	g_displayAdapter->SetState(7, g_deviceConfig.m_anisotropy);
	g_screenScaleX = g_displayAdapter->m_width / 1024.0f;
	g_screenScaleY = g_displayAdapter->m_height / 768.0f;
	g_displayAdapter->SetState(2, 0);
	g_displayAdapter->SetState(3, 8);
	g_displayAdapter->Unk84(0);
	g_renderDevice->LoadShaders((device.m_caps.m_flags & 8) ? "data/shader/shaderlib_pro.ini" : "data/shader/shaderlib_emu.ini",
		"data/shader/");
	SetFloatingPointMode();
	if (!g_textureManager && !g_numTextureUsers)
		g_textureManager = new TextureManager;
	g_numTextureUsers++;
	InitSound(g_deviceConfig.m_soundOutput, g_deviceConfig.m_soundDriver, g_mixRates[g_deviceConfig.m_mixRate],
		g_speakerModes[g_deviceConfig.m_speakerMode], g_deviceConfig.m_unk60);
	g_useSoundVelocity = g_settings.m_dopplerEffects;
	LoadPalette("data/global/overlay/palette.act", g_palette);
	if (!g_unk6C0018)
		g_unk6C0018 = 1;
	return 1;
}

// FUNCTION: FLATOUT 0x00438e40
// name: inferred - closes what Start opened: the display, the texture manager, the music and the sound output
void GameApplication::Stop()
{
	if (g_unk6C0018)
		g_unk6C0018 = 0;
	if (g_displayAdapter)
	{
		g_displayAdapter->Close();
		g_displayAdapter = NULL;
	}
	if (g_renderDevices)
	{
		delete g_renderDevices;
		g_renderDevices = NULL;
	}
	if (g_numTextureUsers > 0)
		g_numTextureUsers--;
	if (g_textureManager && g_numTextureUsers == 0)
	{
		delete g_textureManager;
		g_textureManager = NULL;
	}
	if (g_unk6BFF4C)
	{
		CloseMusic();
		g_playlist.Clear();
	}
	FSOUND_Close();
}

// FUNCTION: FLATOUT 0x00438f00
// name: inferred - hands the messages of Windows to the window, waits for them while the window is minimized; 0 when the program ends
int GameApplication::PumpMessages(int wait)
{
	m_timer.Update();
	if (m_unk2C)
		return 0;
	MSG message;
	for (;;)
	{
		int result = PeekMessageA(&message, NULL, 0, 0, PM_REMOVE);
		if (result != 1 && !wait)
			break;
		if (result)
		{
			if (message.message == WM_QUIT)
			{
				m_unk2C = 1;
				break;
			}
			TranslateMessage(&message);
			DispatchMessageA(&message);
		}
		else if (wait)
		{
			if (m_unk34)
				break;
			WaitMessage();
		}
	}
	return m_unk2C == 0;
}

// FUNCTION: FLATOUT 0x00438fa0
// name: inferred - gets the messages of the main window
LRESULT GameApplication::HandleMessage(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_ACTIVATEAPP:
		m_unk30 = wParam;
		break;
	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;
	case WM_SIZE:
		if (wParam == SIZE_MAXHIDE || wParam == SIZE_MINIMIZED)
		{
			g_renderDevice->m_unk1C[0] = 0;
			m_unk34 = 0;
		}
		else
		{
			m_unk34 = 1;
			g_renderDevice->m_unk1C[0] = 1;
		}
		break;
	case WM_SETCURSOR:
		if (m_unk34 && !m_unk28 && g_renderDevice->m_unk1C[1])
		{
			SetCursor(NULL);
			return 1;
		}
		break;
	case WM_SYSCOMMAND:
		switch (wParam)
		{
		case SC_SIZE:
		case SC_MOVE:
		case SC_MAXIMIZE:
		case SC_KEYMENU:
		case SC_SCREENSAVE:
		case SC_MONITORPOWER:
			return 1;
		}
		break;
	case WM_NCHITTEST:
		if (!m_unk28)
			return 1;
		break;
	}
	return DefWindowProcA(window, message, wParam, lParam);
}
