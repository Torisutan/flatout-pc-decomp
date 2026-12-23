// Part of the screen that belongs to a player.
// File name: inferred (0x4519c0).
#include "Race.h"
#include "RenderDevice.h"
#include "Session.h"

// FUNCTION: FLATOUT 0x004519c0
// name: inferred - looks up the viewport of the player, cut to the size of the screen
int GetScreenArea(const Player *player, RaceViewport *area)
{
	float width = (float)g_renderDevice->m_width;
	float height = (float)g_renderDevice->m_height;
	for (int i = 0; i < g_race->m_numViewports; i++)
	{
		if (g_race->m_viewports[i].m_player == player)
		{
			const RaceViewport &viewport = g_race->m_viewports[i];
			area->m_x = viewport.m_x;
			area->m_width = viewport.m_width;
			if (area->m_x < 0)
			{
				area->m_x = 0;
				area->m_width = viewport.m_width;	// the exe stores it a second time here
			}
			if ((float)(area->m_x + area->m_width) > width)
				area->m_width = (int)(width - (float)area->m_x);
			area->m_y = viewport.m_y;
			area->m_height = viewport.m_height;
			if (area->m_y < 0)
			{
				area->m_y = 0;
				area->m_height = viewport.m_height;
			}
			if ((float)(area->m_y + area->m_height) > height)
				area->m_height = (int)(height - (float)area->m_y);
			return 1;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00451ab0
// name: inferred - both flags are set
bool Session::Unk451ab0() const
{
	return m_raceStarted == true && m_unk91 == true;
}
