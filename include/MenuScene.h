// The 3D scene behind the menu: a car, a camera and a fade, controlled by the menu scripts.
// File name: string - "MenuScene" 0x661eb8 is the name under which 0x464f90 registers the class for Lua.
#ifndef MENUSCENE_H
#define MENUSCENE_H

#include "LuaScript.h"

// name: string - "MenuScene" 0x661eb8, registered in 0x464f90
// Incomplete: only members used by written functions have names. The scripts set a value with a flag beside it, the scene takes it over later.
class MenuScene
{
public:
	static const char *s_className;	// 0x006c5264

	void StartFadeOff();
	void StartFadeOn();

	int m_unk0[5];					// +0x0000
	float m_fade;					// +0x0014
	int m_fading;					// +0x0018
	int m_unk1C[1965];				// +0x001C
	float m_fadeSpeed;				// +0x1ED0
	float m_fadeStart;				// +0x1ED4
	float m_fadeTarget;				// +0x1ED8
	int m_unk1EDC;					// +0x1EDC
	int m_fadeOnRequested;			// +0x1EE0
	int m_unk1EE4;					// +0x1EE4
	int m_loaded;					// +0x1EE8
	int m_unk1EEC[128];				// +0x1EEC
	int m_setCameraFov;				// +0x20EC
	float m_newCameraFov;			// +0x20F0
	float m_cameraFov;				// +0x20F4
	int m_moveCameraFov;			// +0x20F8
	float m_moveFovStart;			// +0x20FC
	float m_moveFovEnd;				// +0x2100
	float m_moveFovTime;			// +0x2104
	int m_unk2108[17];				// +0x2108
	int m_setCoordinateMode;		// +0x214C
	unsigned int m_newCoordinateMode;	// +0x2150
	int m_coordinateMode;			// +0x2154
	int m_setSmoke;					// +0x2158
	int m_newSmoke;					// +0x215C
	int m_smoke;					// +0x2160
};

// name: inferred - passed to luaL_openlib in 0x464f90
extern const luaL_reg g_menuSceneFunctions[];	// 0x00659b70

#endif
