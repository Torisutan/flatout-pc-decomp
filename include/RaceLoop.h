// The loop that loads and runs a race.
// File name: inferred (0x451ba0 loads a race and 0x452470 draws and updates it until it is over).
#ifndef RACELOOP_H
#define RACELOOP_H

#include "Array.h"
#include "Material.h"
#include "Player.h"

class IngameMenu;
class PlayerPart;
class Race;

// name: inferred - which player and which of the cameras a part of the screen shows, incomplete
class CameraSelection
{
public:
	void Next();			// 0x00484860
	// name: inferred - expanded in 0x484860, a number that is too high gives the last camera
	void Select(int index)
	{
		if (index >= m_player->GetNumCameras())
			index = m_player->GetNumCameras() - 1;
		m_index = index;
		m_current = m_player->m_unk10[index];
	}

	char m_pad0[8];			// +0x00
	Player *m_player;		// +0x08
	char m_padC[0xC];		// +0x0C
	PlayerPart *m_current;	// +0x18, one of Player::m_unk10
	char m_pad1C[4];		// +0x1C
	int m_index;			// +0x20
};

// name: inferred - incomplete
struct RaceScreen
{
	char m_pad0[0x340];				// +0x000
	CameraSelection *m_unk340;		// +0x340, the one in use
	CameraSelection *m_unk344;		// +0x344
	CameraSelection *m_unk348;		// +0x348
};

// name: inferred - incomplete
struct RaceScreens
{
	void Update(float time);		// 0x00487430

	int m_unk0;						// +0x00
	Array<RaceScreen *> m_screens;	// +0x04, one for each part of the screen
};

extern RaceScreens *g_raceScreens;	// 0x006c5230
extern int g_unk6C029C;				// 0x006c029c, the camera that the player has chosen

// name: inferred - time of the frames, on the stack of 0x452470
class RaceClock
{
public:
	void Reset();			// 0x00451ad0

	int m_unk0;				// +0x00, time of the network clock
	int m_unk4;				// +0x04, the same
	int m_unk8[3];			// +0x08
	int m_unk14[12];		// +0x14
};

// name: inferred - 0x43ed70 has it inside the game, incomplete
class RaceLoop
{
public:
	void LoadSongPicture();						// 0x00451b50
	void DrawSong(int time, int duration);		// 0x00453910
	void UpdateCameraButtons();					// 0x00453ad0

	char m_pad0[0x18];		// +0x00
	Race *m_race;			// +0x18
	int m_unk1C;			// +0x1C
	IngameMenu *m_menu;		// +0x20
	char m_pad24[0xC];		// +0x24
	Material m_songMaterial;	// +0x30
	int m_watchedPlayer;	// +0xD0, an action of the keyboard goes to the next one
};

#endif
