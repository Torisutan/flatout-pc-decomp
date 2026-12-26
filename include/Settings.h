// The options of the game: saved in SaveGame/options.cfg, read and set by the menu scripts.
// File name: string ("Settings" is the script table that 0x439d20 makes).
#ifndef SETTINGS_H
#define SETTINGS_H

#include "Controller.h"
#include "LuaScript.h"

enum
{
	SETTINGS_VERSION = 10	// name: string - entry "Version", 0x4398c0 writes older files again
};

// name: string - "Settings". Members are named after the entries of the table 0x68b7e8.
class Settings
{
public:
	void Reset();
	void RegisterScript(lua_State *L);
	void Load(const char *fileName);		// 0x004398c0
	void Save(const char *fileName);		// 0x00439940

	int m_version;						// +0x00
	int m_unk4;							// +0x04
	int m_unk8;							// +0x08
	int m_language;						// +0x0C, 0x4384b0 copies it from the device settings
	int m_productVersion;				// +0x10, name: string - "ProductVersion" of version.ini, read in 0x4384b0
	int m_imperialUnits;				// +0x14
	int m_overlayGauges;				// +0x18
	int m_ingameMap;					// +0x1C
	int m_ragdoll;						// +0x20
	int m_unk24;						// +0x24
	int m_unk28;						// +0x28, laps of a level that does not say it, see 0x4404a0
	int m_numPlayers;					// +0x2C, name: string - "NumPlayers" in 0x43d550
	int m_numCars;						// +0x30, name: script - "GetNumCars" 0x441f50 returns it
	int m_camera;						// +0x34
	float m_unk38;						// +0x38
	float m_unk3C;						// +0x3C
	float m_unk40;						// +0x40
	int m_unk44;						// +0x44
	char m_defaultPlayerName[16];		// +0x48
	SelectedController *m_controller;	// +0x58
	int m_alphaBlend;					// +0x5C
	int m_unk60;						// +0x60
	int m_sunFlare;						// +0x64
	int m_textureQuality;				// +0x68
	int m_trackDetail;					// +0x6C
	int m_ps2MotionBlurIngame;			// +0x70
	int m_visibility;					// +0x74
	int m_interfaceMusicVolume;			// +0x78
	int m_interfaceSfxVolume;			// +0x7C
	int m_ingameMusicVolume;			// +0x80
	int m_ingameAmbientVolume;			// +0x84
	int m_ingameSfxVolume;				// +0x88
	int m_dopplerEffects;				// +0x8C
	int m_unk90;						// +0x90
	int m_port;							// +0x94
	int m_broadcastPort;				// +0x98
	int m_frameSendInterval;			// +0x9C
	int m_damageSendInterval;			// +0xA0
	int m_updateDelayAfterCollision;	// +0xA4
	int m_forceUpdateAfter;				// +0xA8
	int m_pingInterval;					// +0xAC
	int m_deadReckonTimestep;			// +0xB0
	int m_ghostModeLatency;				// +0xB4
	int m_trafficRelaying;				// +0xB8
	int m_firewallCheck;				// +0xBC
	int m_changed;						// +0xC0, set by the scripts, cleared by Load and Save
};

extern Settings g_settings;	// 0x006c0268

// name: inferred - how the value of an entry is stored, see the switch in 0x439940
enum SettingType
{
	SETTING_INT,
	SETTING_BOOL,
	SETTING_FLOAT,
	SETTING_STRING
};

// name: inferred - one option that scripts and the options file know by name
struct SettingEntry
{
	const char *m_category;	// +0x00, 0 ends the table
	const char *m_name;		// +0x04
	void *m_value;			// +0x08
	int m_type;				// +0x0C, SettingType
	float m_min;			// +0x10
	float m_max;			// +0x14
};

extern SettingEntry g_settingEntries[];	// 0x0068b7e8

#endif
