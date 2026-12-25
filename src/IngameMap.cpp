// Map of the track on the screen, shown when Settings::m_ingameMap is set.
// File name: inferred (0x477e10 to 0x477ef0).
#include <math.h>
#include "IngameMap.h"
#include "Car.h"
#include "Game.h"
#include "Race.h"
#include "RenderDevice.h"
#include "Scoring.h"
#include "Settings.h"

// FUNCTION: FLATOUT 0x00477e10
// name: inferred - constructor, the textures and the places are set by the constructor of the track
IngameMap::IngameMap()
{
	m_map.m_unk14 = 1;
	m_map.m_unk18 = 1;
	m_map.m_flags = 0x43;
	m_icons.m_unk14 = 1;
	m_icons.m_unk18 = 1;
	m_icons.m_flags = 0x43;
}

// FUNCTION: FLATOUT 0x00477ef0
// name: inferred - the map, a blinking mark for each player on this machine and a point for each car
void IngameMap::Draw(Race *race)
{
	if (g_scoringManager->m_scoring->m_unk18 || !g_settings.m_ingameMap || g_game->m_raceLoop.m_unkD4)
		return;
	RenderDevice *device = g_renderDevice;
	Vector2 scale;
	scale.x = device->m_width * (1.0f / 640.0f);
	scale.y = device->m_height * (1.0f / 480.0f);
	device->Unk40();
	device->SetMaterial(&m_map);

	Vector2 position;
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN)
	{
		position.x = race->GetNumPlayers() == 2 ? 0.0f : 320.0f - m_screenSize.x * 0.5f;
		position.y = 240.0f - m_screenSize.y * 0.5f;
	}
	else
		position = m_screenPos;
	Vector2 size = m_screenSize;
	position.x *= scale.x;
	position.y *= scale.y;
	size.x *= scale.x;
	size.y *= scale.y;

	Quad quad;
	quad.m_left = position.x;
	quad.m_top = position.y;
	quad.m_right = size.x + position.x;
	quad.m_bottom = size.y + position.y;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	quad.m_color.m_value = 0xFFFFFFFF;
	device->DrawQuad(quad);

	device->SetMaterial(&m_icons);
	Vector2 worldScale = m_worldBottomRight;
	worldScale.x -= m_worldTopLeft.x;
	worldScale.y -= m_worldTopLeft.y;
	worldScale.x = 1.0f / worldScale.x;
	worldScale.y = 1.0f / worldScale.y;
	for (int i = 0, numLocalPlayers = race->GetNumLocalPlayers(); i < numLocalPlayers; i++)
	{
		if (!race->GetLocalPlayer(i)->m_unk34C)
			continue;
		Player *player = race->GetLocalPlayer(i);
		int alpha = (int)(cosf((race->m_unk1E24C & 0x3FF) * (3.1415927f / 1024.0f) - 1.5707964f) * 255.0f);
		quad.m_sourceLeft = 0.0f;
		quad.m_sourceTop = 0.5f;
		quad.m_sourceRight = 0.5f;
		quad.m_sourceBottom = 1.0f;
		quad.m_color.m_value = (alpha << 24) | (quad.m_color.m_value & 0xFFFFFF);
		Vector2 point(player->m_unk360.x, player->m_unk360.z);
		point.x -= m_worldTopLeft.x;
		point.y -= m_worldTopLeft.y;
		point.x *= worldScale.x;
		point.y *= worldScale.y;
		point.x *= size.x;
		point.y *= size.y;
		point += position;
		float iconWidth = scale.x * 8.0f;
		float iconHeight = scale.y * 8.0f;
		quad.m_left = point.x - iconWidth;
		quad.m_top = point.y - iconHeight;
		quad.m_right = point.x + iconWidth;
		quad.m_bottom = point.y + iconHeight;
		device->DrawQuad(quad);
	}
	for (int i = race->GetNumPlayers() - 1; i >= 0; i--)
	{
		Player *player = race->GetPlayer(i);
		Car *car = player->m_car;
		if (!car)
			continue;
		quad.m_color.m_value = 0xFFFFFFFF;
		if (player->m_unk328 == 1)
		{
			quad.m_sourceLeft = 0.0f;
			quad.m_sourceTop = 0.0f;
			quad.m_sourceRight = 0.5f;
			quad.m_sourceBottom = 0.5f;
		}
		else
		{
			quad.m_sourceLeft = 0.5f;
			quad.m_sourceTop = 0.0f;
			quad.m_sourceRight = 1.0f;
			quad.m_sourceBottom = 0.5f;
			if (g_game->m_eventType == EVENTTYPE_DERBY && player->m_unk338)
				quad.m_color.m_value = 0xFF000000;
		}
		const float *place = car->m_rootNode->m_matrix.m[3];
		Vector2 point(place[0], place[2]);
		point.x -= m_worldTopLeft.x;
		point.y -= m_worldTopLeft.y;
		point.x *= worldScale.x;
		point.y *= worldScale.y;
		point.x *= size.x;
		point.y *= size.y;
		point += position;
		float iconWidth = scale.x * 8.0f;
		float iconHeight = scale.y * 8.0f;
		quad.m_left = point.x - iconWidth;
		quad.m_top = point.y - iconHeight;
		quad.m_right = point.x + iconWidth;
		quad.m_bottom = point.y + iconHeight;
		device->DrawQuad(quad);
	}
	device->Unk44();
}
