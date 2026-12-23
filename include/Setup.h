// Choice of the display mode, sound output and language, kept in Savegame/device.cfg and changed in a dialog at the start.
// File name: inferred (functions 0x436d50..0x4384b0).
#ifndef SETUP_H
#define SETUP_H

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "Array.h"
#include "FMOD.h"
#include "BlockList.h"
#include "RenderDevice.h"

enum
{
	DEVICE_CONFIG_VERSION = 0x20041013,	// name: inferred - looks like a date, files with another value are not used
	MAX_LANGUAGES = 256
};

// name: inferred - content of device.cfg
struct DeviceConfig
{
	int m_version;				// +0x00
	int m_soundOutput;			// +0x04, number of the FMOD output
	int m_soundDriver;			// +0x08
	char m_soundDriverName[80];	// +0x0C
	int m_speakerMode;			// +0x5C, one of the texts 928 to 933
	int m_unk60;				// +0x60, check box 1102
	int m_mixRate;				// +0x64, 11, 22, 44 or 48 kHz
	GUID m_adapter;				// +0x68
	int m_width;				// +0x78
	int m_height;				// +0x7C
	int m_colorDepth;			// +0x80
	int m_refreshRate;			// +0x84
	int m_multisample;			// +0x88
	int m_anisotropy;			// +0x8C
	int m_unk90;				// +0x90
	int m_unk94;				// +0x94, check box 1003
	int m_unk98;				// +0x98
	int m_language;				// +0x9C
	int m_unkA0;				// +0xA0
};

// name: inferred - an adapter with the choice made for it
struct DisplayDevice
{
	RenderDevice *m_adapter;	// +0x00
	DisplayMode *m_mode;		// +0x04
	int m_modeIndex;			// +0x08
	int m_refreshRate;			// +0x0C
	int m_multisample;			// +0x10
	int m_anisotropy;			// +0x14
	AdapterCaps m_caps;			// +0x18
};

// name: inferred - inlined in 0x438320, 0 is the best class of display adapter. The meaning of the bits is not known
inline int GetAdapterClass(const AdapterCaps &caps)
{
	if ((caps.m_flags & 0x18) == 0x18)
		return 0;
	if ((caps.m_flags & 0x12) == 0x12)
		return 1;
	if (caps.m_flags & 0x10)
		return 2;
	return 3;
}

// name: inferred - 0x4384b0 makes it, holds one device for every adapter Direct3D reports. Its nodes come from blocks of its own
class RenderDeviceList : public BlockList<RenderDevice *>
{
public:
	RenderDeviceList() { AddDevices(); }
	~RenderDeviceList() { RemoveDevices(); }
	void AddDevices();		// 0x00504c70
	void RemoveDevices();
};

extern DeviceConfig g_deviceConfig;			// 0x006b0d10

// name: inferred - inlined in 0x436e20 and 0x436f80
inline void SetDefaultSoundOutput()
{
	FSOUND_SetOutput(-1);
	g_deviceConfig.m_soundOutput = FSOUND_GetOutput();
	g_deviceConfig.m_soundDriver = 0;
	FSOUND_SetOutput(g_deviceConfig.m_soundOutput);
	strcpy(g_deviceConfig.m_soundDriverName, FSOUND_GetDriverName(0));
}

extern int g_languages[MAX_LANGUAGES];		// 0x006b0460
extern int g_languageIds[MAX_LANGUAGES];	// 0x006b0860, Windows language of each one
extern HANDLE g_dialogPicture;				// 0x006b0c60
extern DeviceConfig g_startConfig;			// 0x006b0c68, copy made after reading
extern RenderDeviceList *g_renderDevices;		// 0x006bff9c
extern HICON g_icon;						// 0x006bffa0
extern int g_displayDevice;					// 0x006bffa4
extern int g_numLanguages;					// 0x006bffa8
extern int g_defaultLanguage;				// 0x006bffac
extern RenderDevice *g_displayAdapter;			// 0x006bffb0, the chosen one
extern int g_unk6C0018;						// 0x006c0018
extern float g_screenScaleX;				// 0x006c025c, width of the screen for a picture of 1024 x 768
extern float g_screenScaleY;				// 0x006c0260
extern unsigned int g_numTextureUsers;				// 0x006c523c, counted up when the texture manager is made
extern int g_mixRates[4];					// 0x0068b784, by DeviceConfig::m_mixRate
extern int g_speakerModes[6];				// 0x0068b794, by DeviceConfig::m_speakerMode, FMOD numbers
extern char g_dialogText[1024];				// 0x006c5438
extern int g_wideMessages;					// 0x0068b7ac, -1 before the Windows version was looked at
extern Array<DisplayDevice> g_displayDevices;	// 0x006c0220

extern "C" size_t wcstombs(char *destination, const wchar_t *source, size_t size);	// 0x005e6b87

int ReadDeviceConfig(const char *fileName);		// 0x00436e20
int CheckDeviceConfig();						// 0x00436f80
BOOL CALLBACK SetupDialogProc(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam);	// 0x00437a30
void SetDefaultConfig(RenderDevice *adapter);	// 0x00438320
void LoadPalette(const char *fileName, unsigned int *palette);	// 0x004f0490

#endif
