// Picture with a progress bar that is shown while a race or the menu is loaded.
// File name: inferred (0x4c0420..0x4c08ff are neighbours and share this class).
#ifndef LOADING_SCREEN_H
#define LOADING_SCREEN_H

#include "Bfs.h"
#include "Font.h"
#include "FullScreenImage.h"
#include "Material.h"
#include "Timer.h"

enum
{
	MAX_LOADING_PARTS = 16,		// name: inferred - room between the two tables of 0x4c0490
	LOADING_DRAW_INTERVAL = 40	// name: inferred - milliseconds, 0x4c0610 and 0x4c0690 do not draw more often
};

// name: inferred - the file names in 0x4c0490 are "loading_pc.tga" and "loading_bar.tga"
class LoadingScreen;

extern LoadingScreen *g_loadingScreen;	// 0x006c0050

class LoadingScreen
{
public:
	LoadingScreen();
	void Start(int numParts, Font *font, const wchar_t *text, void (*drawCallback)());	// 0x004c0490
	// name: inferred - expanded in 0x462150 and 0x465320
	void EndPart()
	{
		m_lastDraw = 0;
		AddProgress(1.0f);
		m_progress = 0.0f;
		m_part++;
	}
	// name: inferred - expanded in 0x451ba0 and 0x462150, frees what Start has loaded
	void End()
	{
		m_isActive = 0;
		g_readCallback = NULL;
		g_loadingScreen = NULL;
		if (m_image)
		{
			delete m_image;
			m_image = NULL;
		}
		if (m_bar.m_texture)
		{
			m_bar.m_texture->Release();
			m_bar.m_texture = NULL;
		}
	}
	void AddProgress(float progress);
	void Update();
	void Draw(int time, float progress);

	// name: inferred - expanded in 0x4c0610 and 0x4c0690, position on the whole bar
	float GetBarPosition() const { return m_partSizes[m_part] * m_progress + m_partStarts[m_part]; }

	int m_isActive;							// +0x000
	int m_numParts;							// +0x004
	int m_part;								// +0x008
	float m_partStarts[MAX_LOADING_PARTS];	// +0x00C
	float m_partSizes[MAX_LOADING_PARTS];	// +0x04C
	float m_progress;						// +0x08C, of the part, from 0 to 1
	FullScreenImage *m_image;				// +0x090
	int m_unk94[3];							// +0x094
	Material m_bar;							// +0x0A0
	Timer m_timer;							// +0x140
	Font *m_font;							// +0x160
	const wchar_t *m_text;					// +0x164
	unsigned int m_lastDraw;				// +0x168
	void (*m_drawCallback)();				// +0x16C, 0x4c06e0 calls it before the picture is shown
};

void UpdateLoadingScreen();

#endif
