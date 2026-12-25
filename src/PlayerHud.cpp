// Gauges and messages that a race draws over the picture of a player.
// File name: inferred, see PlayerHud.h.
#include <math.h>
#include <stdio.h>
#include "Car.h"
#include "FloatToInt.h"
#include "FontManager.h"
#include "Game.h"
#include "IngameMenu.h"
#include "LineBatch.h"
#include "Memory.h"
#include "Phrases.h"
#include "Player.h"
#include "PlayerHud.h"
#include "Race.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "Scoring.h"
#include "Settings.h"
#include "Texture.h"

float g_gaugesX;
float g_gaugesY;
float g_needleX;
float g_needleY;
float g_speedX;
float g_speedY;
float g_speedUnitX;
float g_speedUnitY;
float g_gearX;
float g_gearY;
float g_nitroLightX;
float g_nitroLightY;
float g_messageX;
float g_messageY;
float g_messageWidth;
float g_messageHeight;
float g_messageTextX;
float g_messageTextY;
float g_messageRight;
float g_unk6C037C;
float g_needleWidth;
float g_needleLength;
float g_needleTail;
float g_gaugeMaxRpm;
ModelBuffer *g_arrowBuffers;
DrawCall *g_arrowUnk10;
Model *g_arrowModels;
ObjectNode *g_arrowNodes;
Material *g_arrowMaterial;

// FUNCTION: FLATOUT 0x0044f730
// name: inferred - places of the gauges and their pictures
void Player::LoadPictures()
{
	float screenWidth = (float)g_renderDevice->m_width;
	float screenHeight = (float)g_renderDevice->m_height;
	float scaleX = screenWidth * (1.0f / 640.0f);
	float scaleY = screenHeight * (1.0f / 480.0f);
	g_gaugesX = 497.0f;
	g_gaugesY = 337.0f;
	g_needleLength = 64.0f;
	g_needleTail = 18.0f;
	g_needleWidth = 8.0f;
	g_gaugeMaxRpm = 10000.0f;
	g_needleX = 72.0f;
	g_needleY = 62.0f;
	g_gearX = 104.0f;
	g_gearY = 104.0f;
	g_speedX = 52.0f;
	g_speedY = 105.0f;
	g_speedUnitX = 61.0f;
	g_speedUnitY = 105.0f;
	g_messageX = scaleX * 176.0f;
	g_messageY = 0.0f;
	g_messageWidth = scaleX * 310.0f;
	g_messageHeight = scaleY * 33.0f;
	g_messageTextX = scaleX * 184.0f;
	g_messageTextY = scaleY;
	g_messageRight = scaleX * 465.0f;
	g_unk6C037C = scaleY;
	LoadArrow();

	TextureManager *textures = GetTextureManager();
	TextureManager::SetDirectory("data/global/overlay");
	g_sharedTextureDirectory[0] = '\0';
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
	{
		m_unk170.m_texture = textures->Load("split_meters.tga", 2, 6);
		m_unk210.m_texture = textures->Load("split_meters_lit.tga", 2, 6);
		g_nitroLightX = 90.0f;
		g_nitroLightY = 91.0f;
		g_gearX = 106.0f;
		g_gearY = 40.0f;
	}
	else
	{
		if (g_game->m_eventType == EVENTTYPE_STUNT)
		{
			m_unk170.m_texture = textures->Load("meters_base.tga", 2, 6);
			m_unk210.m_texture = textures->Load("meters_base_lit.tga", 2, 6);
		}
		else if (g_game->m_eventType == EVENTTYPE_DERBY)
		{
			m_unk170.m_texture = textures->Load("meters_based.tga", 2, 6);
			m_unk210.m_texture = textures->Load("meters_based_lit.tga", 2, 6);
		}
		else
		{
			m_unk170.m_texture = textures->Load("meters_basen.tga", 2, 6);
			m_unk210.m_texture = textures->Load("meters_basen_lit.tga", 2, 6);
		}
		g_nitroLightX = 31.0f;
		g_nitroLightY = 2.0f;
	}
	m_unk170.m_unk14 = 1;
	m_unk170.m_unk18 = 1;
	m_unk170.m_flags = 0x42;
	m_unk170.m_shader = g_renderDevice->GetShader(SHADER_SPRITE);
	m_unk210.m_unk14 = 1;
	m_unk210.m_unk18 = 1;
	m_unk210.m_flags = 0x42;
	m_unk210.m_shader = g_renderDevice->GetShader(SHADER_SPRITE);

	Material *material = new Material("RpmIndicator");
	m_unk20 = material;
	material->m_texture = textures->Load("rpm_needle.tga", 2, 6);
	material->m_unk14 = 1;
	material->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	material->m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
	material->m_flags = 2;
	material = new Material("MatGears");
	m_unk24 = material;
	material->m_texture = textures->Load("overlayGearFonts.tga", 2, 6);
	material->m_unk14 = 1;
	material->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	material->m_unk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
	material->m_flags = 2;

	m_unk30.m_texture = textures->Load("nitro_light.tga", 2, 6);
	m_unk30.m_unk14 = 2;
	m_unk30.m_flags = 0xE;
	m_unkD0.m_texture = textures->Load("message_boxmaps.tga", 2, 4);
	m_unkD0.m_unk14 = 1;
	m_unkD0.m_flags = 2;
}

// FUNCTION: FLATOUT 0x0044fae0
// name: inferred - deletes two materials, the last call in it frees the ones that all players share
void Player::FreePictures()
{
	if (m_unk24)
	{
		delete m_unk24;
		m_unk24 = NULL;
	}
	if (m_unk20)
	{
		delete m_unk20;
		m_unk20 = NULL;
	}
	FreeSharedPictures();
}

// FUNCTION: FLATOUT 0x0044fb70
// name: inferred - the arrow has one material, made from the first description in its file
Material *MakeArrowMaterial(const MaterialRecord *record, void *object)
{
	Material *material = g_arrowMaterial;
	if (!material)
	{
		material = new Material("overlayarrow");
		material->m_unk14 = record->m_unk74;
		material->m_unk20.Set(record->m_unkA0[0], record->m_unkA0[1], record->m_unkA0[2], record->m_unkA0[3]);
		material->m_unk40.Set(record->m_unkB0[0], record->m_unkB0[1], record->m_unkB0[2], record->m_unkB0[3]);
		material->m_shader = g_renderDevice->GetShader(record->m_type);
		material->m_flags = record->m_flags;
		material->m_texture = g_textureManager->Load(record->m_textureName.c_str(), 2, 4);
		material->m_unk4 = (int)g_scene->m_unk4;
		g_arrowMaterial = material;
	}
	return material;
}

// FUNCTION: FLATOUT 0x0044fc50
// name: inferred - all players share the model of the arrow
void LoadArrow()
{
	if (!g_arrowNodes)
	{
		ModelFile file;
		TextureManager::SetDirectory("data/global/overlay");
		file.m_makeMaterial = MakeArrowMaterial;
		file.m_object = NULL;
		file.Load("data/global/overlay/overlayarrow.bgm");
		g_arrowNodes = file.m_nodes;
		g_arrowModels = file.m_models;
		g_arrowUnk10 = file.m_unk10;
		g_arrowBuffers = file.m_buffers;
	}
}

// FUNCTION: FLATOUT 0x0044fce0
// name: inferred - frees the arrow
void FreeSharedPictures()
{
	delete[] g_arrowNodes;
	delete[] g_arrowModels;
	delete[] g_arrowUnk10;
	delete[] g_arrowBuffers;
	delete g_arrowMaterial;
	g_arrowBuffers = NULL;
	g_arrowNodes = NULL;
	g_arrowModels = NULL;
	g_arrowUnk10 = NULL;
	g_arrowMaterial = NULL;
}

// FUNCTION: FLATOUT 0x0044fdc0
// name: inferred - corners of a needle that turns around the origin
void PlaceNeedle(NeedleVertex *vertices, float start, float range, float value, float halfWidth, float length, float tail)
{
	float angle = start + 3.1415927f - range * value;
	float x = cosf(angle);
	float y = -cosf(angle - 1.5707964f);
	float sideX = y * halfWidth;
	float tailX = tail * x;
	vertices[0].x = sideX - tailX;
	float tailY = y * tail;
	float sideY = halfWidth * x;
	vertices[0].y = -tailY - sideY;
	float tipX = x * length;
	vertices[1].x = tipX + sideX;
	float tipY = y * length;
	vertices[1].y = tipY - sideY;
	vertices[2].x = tipX - sideX;
	vertices[2].y = tipY + sideY;
	vertices[3].x = -tailX - sideX;
	vertices[3].y = sideY - tailY;
}

// FUNCTION: FLATOUT 0x0044fe70
// name: inferred - slot 12 of the vtable, draws everything over the picture
void Player::Unk30()
{
	if (g_scoringManager->m_scoring->m_unk18)
		return;
	DrawGauges();
	g_scoringManager->m_scoring->Draw(this);
	if (m_unk34C)
		Unk4505b0();
	if (m_unk33C || (g_game->m_eventType == EVENTTYPE_DERBY && m_unk35C))
		Unk450260();
	if (m_unk348)
		Unk44fef0();
	Unk54();
}

// FUNCTION: FLATOUT 0x0044fef0
// name: inferred - draws phrase 0x304, it pulses
// evidence: the exe keeps manyPlayers as a value (setg at 0x450014) although it is tested only once. 0x450260 and 0x4505b0 have the same block and use left,
// so the block was most likely copied
void Player::Unk44fef0()
{
	if (m_unk34C || m_unk340 >= 2000)
		return;
	int time = m_unk35C;
	if (!time || g_game->m_eventType != EVENTTYPE_RACE)
		return;
	RenderDevice *device = g_renderDevice;
	int width = device->m_width;
	float scaleX = width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN)
	{
		RaceViewport area;
		GetScreenArea(this, &area);
		Font *font = g_fontManager->GetFont("Ingame12");
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		unsigned int oldColor = font->m_color.m_value;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		int alpha = (int)(((cosf((g_race->m_unk1E24C & 0x3FF) * (6.2831853f / 1024.0f) - 1.5707964f) + 1.0f) * 0.25f + 0.5f) * 255.0f);
		font->m_color.m_value = (alpha << 24) | (g_palette[6] & 0xFFFFFF);
		int manyPlayers = g_game->m_numSplitScreenPlayers > 2;
		int left = area.m_x < 0 && manyPlayers;	// not used here
		float y;
		if (area.m_y >= 0 && !manyPlayers)
			y = scaleY * 22.0f + area.m_y;
		else
			y = scaleY * 2.0f + area.m_y;
		const wchar_t *text = GetPhrase(0x304);
		float textWidth = font->GetTextWidth(text);
		font->Draw(area.m_width * 0.5f + area.m_x - textWidth * 0.5f, y, text);
		font->m_color.m_value = oldColor;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
	else
	{
		float offset = (g_messageHeight + g_messageY) * cosf(time * (1.5707964f / 1000.0f) - 1.5707964f) - g_messageHeight;
		float bottom = g_messageHeight + offset;
		Quad quad;
		device->SetMaterial(&m_unkD0);
		quad.m_left = g_messageX;
		quad.m_top = offset;
		quad.m_right = g_messageWidth + g_messageX;
		quad.m_sourceLeft = 0.0f;
		quad.m_sourceTop = 0.0f;
		quad.m_sourceRight = 1.0f;
		quad.m_sourceBottom = 0.5f;
		quad.m_bottom = bottom;
		quad.m_color.m_value = g_palette[1];
		device->DrawQuad(quad);

		Font *font = g_fontManager->GetFont("Ingame24");
		unsigned int oldColor = font->m_color.m_value;
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		int alpha = (int)(((cosf((g_race->m_unk1E24C & 0x3FF) * (6.2831853f / 1024.0f) - 1.5707964f) + 1.0f) * 0.25f + 0.5f) * 255.0f);
		font->m_color.m_value = (alpha << 24) | (g_palette[6] & 0xFFFFFF);
		float textWidth = 0.0f;
		float textHeight = 0.0f;
		font->GetTextSize(GetPhrase(0x304), &textWidth, &textHeight, 0);
		const wchar_t *text = GetPhrase(0x304);
		font->Draw((width >> 1) - textWidth * 0.5f, g_messageTextY + offset - g_messageY, text);
		font->m_color.m_value = oldColor;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
}

// FUNCTION: FLATOUT 0x00450260
// name: inferred - draws phrase 0x305 with a button or phrase 0x3b5
void Player::Unk450260()
{
	if (m_unk34C)
		return;
	int time = m_unk35C;
	if (!time)
		return;
	if (g_game->m_eventType != EVENTTYPE_RACE && g_game->m_eventType != EVENTTYPE_DERBY)
		return;
	RenderDevice *device = g_renderDevice;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
	{
		RaceViewport area;
		GetScreenArea(this, &area);
		Font *font = g_fontManager->GetFont("Ingame12");
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		unsigned int oldColor = font->m_color.m_value;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = g_palette[1];
		int manyPlayers = g_game->m_numSplitScreenPlayers > 2;
		int left = area.m_x < 0 && manyPlayers;
		float x;
		float y;
		if (area.m_y >= 0 && !manyPlayers)
		{
			y = scaleY * 22.0f + area.m_y;
			x = scaleX * 217.0f + area.m_x;
		}
		else
		{
			y = scaleY * 2.0f + area.m_y;
			if (!manyPlayers)
				x = scaleX * 217.0f + area.m_x;
			else if (left)
				x = scaleX * 82.0f + area.m_x;
			else
				x = scaleX * 96.0f + area.m_x;
		}
		IngameMenu *menu = g_ingameMenu;
		float symbolHeight = menu->m_symbolSizes[9].y;
		float symbolWidth = menu->m_symbolSizes[9].x;
		font->Draw(symbolWidth * scaleX * 1.5f + x, y, 0, 0, GetPhrase(0x305));
		Color white;
		white.Set(255, 255, 255, 255);
		menu->DrawSymbol(9, white, x, scaleY * 2.0f + y, symbolWidth * scaleX, symbolHeight * scaleY);
		font->m_color.m_value = oldColor;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
	else
	{
		float offset = (g_messageHeight + g_messageY) * cosf(time * (1.5707964f / 1000.0f) - 1.5707964f) - g_messageHeight;
		float bottom = g_messageHeight + offset;
		Quad quad;
		device->SetMaterial(&m_unkD0);
		quad.m_left = g_messageX;
		quad.m_top = offset;
		quad.m_right = g_messageWidth + g_messageX;
		quad.m_sourceLeft = 0.0f;
		quad.m_sourceTop = 0.0f;
		quad.m_sourceRight = 1.0f;
		quad.m_sourceBottom = 0.5f;
		quad.m_bottom = bottom;
		quad.m_color.m_value = g_palette[1];
		device->DrawQuad(quad);

		float y = g_messageTextY + offset - g_messageY;
		float x = scaleX * 4.0f + g_messageTextX;
		Font *font = g_fontManager->GetFont("Ingame24");
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		unsigned int oldColor = font->m_color.m_value;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = 0xFFFFFFFF;
		font->Draw(x, y, 0, 0, GetPhrase(0x3B5));
		font->m_color.m_value = oldColor;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
}

// FUNCTION: FLATOUT 0x004505b0
// name: inferred - phrases 0x306 and 0x305 take turns, with the distance to a place
void Player::Unk4505b0()
{
	if (!m_unk34C)
		return;
	int messageTime = m_unk35C;
	if (!messageTime || g_game->m_eventType == EVENTTYPE_STUNT)
		return;
	RenderDevice *device = g_renderDevice;
	int time = g_race->m_unk1E24C & 0xFFF;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float first;
	float second;
	if (time >= 0 && time < 1024)
	{
		first = 1.0f;
		second = 0.0f;
	}
	else if (time < 2048)
	{
		float angle = (time - 1024) * (3.1415927f / 1024.0f);
		first = (cosf(angle) + 1.0f) * 0.5f;
		second = (cosf(angle + 3.1415927f) + 1.0f) * 0.5f;
	}
	else if (time < 3072)
	{
		first = 0.0f;
		second = 1.0f;
	}
	else
	{
		float angle = (time - 3072) * (3.1415927f / 1024.0f);
		second = (cosf(angle) + 1.0f) * 0.5f;
		first = (cosf(angle + 3.1415927f) + 1.0f) * 0.5f;
	}

	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN)
	{
		RaceViewport area;
		GetScreenArea(this, &area);
		Font *font = g_fontManager->GetFont("Ingame12");
		unsigned int oldColor = font->m_color.m_value;
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		font->m_color.m_value = g_palette[1];
		int manyPlayers = g_game->m_numSplitScreenPlayers > 2;
		int left = area.m_x < 0 && manyPlayers;
		float x;
		float y;
		if (area.m_y >= 0 && !manyPlayers)
		{
			y = scaleY * 22.0f + area.m_y;
			x = scaleX * 217.0f + area.m_x;
		}
		else
		{
			y = scaleY * 2.0f + area.m_y;
			if (!manyPlayers)
				x = scaleX * 217.0f + area.m_x;
			else if (left)
				x = scaleX * 82.0f + area.m_x;
			else
				x = scaleX * 96.0f + area.m_x;
		}
		unsigned int color = 0xFFFFFFFF;
		if (first > 0.0f)
		{
			color = ((int)(first * 255.0f) << 24) | (color & 0xFFFFFF);
			font->m_color.m_value = color;
			font->Draw(x, y, GetPhrase(0x306));
		}
		if (second > 0.0f)
		{
			color = ((int)(second * 255.0f) << 24) | (color & 0xFFFFFF);
			font->m_color.m_value = color;
			IngameMenu *menu = g_ingameMenu;
			float symbolWidth = menu->m_symbolSizes[9].x * scaleX;
			font->Draw(symbolWidth * 1.5f + x, y, GetPhrase(0x305));
			menu->DrawSymbol(9, font->m_color, x, scaleY * 2.0f + y, symbolWidth, scaleY * menu->m_symbolSizes[9].y);
		}
		font->m_color.m_value = oldColor;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
	else
	{
		float offset = (g_messageY + g_messageHeight) * cosf(messageTime * (1.5707964f / 1000.0f) - 1.5707964f) - g_messageHeight;
		float bottom = g_messageHeight + offset;
		Quad quad;
		device->SetMaterial(&m_unkD0);
		quad.m_left = g_messageX;
		quad.m_top = offset;
		quad.m_right = g_messageWidth + g_messageX;
		quad.m_sourceLeft = 0.0f;
		quad.m_sourceTop = 0.5f;
		quad.m_sourceRight = 1.0f;
		quad.m_sourceBottom = 1.0f;
		quad.m_bottom = bottom;
		quad.m_color.m_value = g_palette[1];
		device->DrawQuad(quad);

		float x = g_messageTextX;
		float y = g_messageTextY + offset - g_messageY;
		Font *font = g_fontManager->GetFont("Ingame24");
		unsigned int oldColor = font->m_color.m_value;
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
		const Vector3 &position = *(const Vector3 *)m_car->m_body.m_matrix.m[3];
		float distanceX = m_unk360.x - position.x;
		float distanceZ = m_unk360.z - position.z;
		unsigned int color = g_palette[1];
		wchar_t text[32];
		swprintf(text, L"%im", (int)sqrtf(distanceX * distanceX + distanceZ * distanceZ));
		float textWidth = 0.0f;
		float textHeight = 0.0f;
		font->GetTextSize(text, &textWidth, &textHeight, 0);
		color |= 0xFF000000;
		font->m_color.m_value = color;
		font->Draw(g_messageRight - textWidth, y, 0, 0, text);
		if (first > 0.0f)
		{
			color = (color & 0xFFFFFF) | ((int)(first * 255.0f) << 24);
			font->m_color.m_value = color;
			font->Draw(x, y, GetPhrase(0x306));
		}
		if (second > 0.0f)
		{
			color = ((int)(second * 255.0f) << 24) | (color & 0xFFFFFF);
			font->m_color.m_value = color;
			font->Draw(scaleX * 4.0f + x, y, GetPhrase(0x3B5));
		}
		font->m_color.m_value = oldColor;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
}

// FUNCTION: FLATOUT 0x00450b20
// name: inferred - draws the arrow that points from the car to the place at m_unk360
void Player::DrawArrow()
{
	if (!m_unk34C || !m_unk35C || g_game->m_eventType == EVENTTYPE_STUNT)
		return;
	const Matrix &carMatrix = m_car->m_body.m_matrix;
	RenderDevice *device = g_renderDevice;
	Vector3 up(0.0f, 1.0f, 0.0f);
	Vector3 forward(carMatrix.m[2][0], 0.0f, carMatrix.m[2][2]);
	if (forward.x * forward.x + forward.z * forward.z <= 0.001f)
	{
		if (carMatrix.m[2][1] < 0.0f)
		{
			forward.x = carMatrix.m[1][0];
			forward.z = carMatrix.m[1][2];
		}
		else
		{
			forward.x = -carMatrix.m[1][0];
			forward.z = -carMatrix.m[1][2];
		}
	}
	float scale = 1.0f / sqrtf(forward.x * forward.x + forward.z * forward.z);
	forward.x *= scale;
	forward.y = 0.0f * scale;
	forward.z *= scale;
	Vector3 side(up.y * forward.z - up.z * forward.y, up.z * forward.x - up.x * forward.z, up.x * forward.y - up.y * forward.x);
	Vector3 distance(m_unk360.x - carMatrix.m[3][0], m_unk360.y - carMatrix.m[3][1], m_unk360.z - carMatrix.m[3][2]);

	Matrix matrix;
	matrix.SetIdentity();
	device->SetCameraMatrix(matrix);
	float x = side.x * distance.x + side.y * distance.y + side.z * distance.z;
	float z = forward.x * distance.x + forward.y * distance.y + forward.z * distance.z;
	if (x * x + z * z < 0.001f)
	{
		z = 1.0f;
		x = 0.0f;
	}
	scale = 1.0f / sqrtf(x * x + z * z);
	Vector3 direction(x * scale, 0.0f * scale, z * scale);
	matrix.m[1][0] = 0.0f;
	matrix.m[1][1] = 1.0f;
	matrix.m[1][2] = 0.0f;
	matrix.m[2][0] = direction.x;
	matrix.m[2][1] = direction.y;
	matrix.m[2][2] = direction.z;
	matrix.m[0][0] = matrix.m[1][1] * direction.z - matrix.m[1][2] * direction.y;
	matrix.m[0][1] = matrix.m[1][2] * direction.x - matrix.m[1][0] * direction.z;
	matrix.m[0][2] = matrix.m[1][0] * direction.y - matrix.m[1][1] * direction.x;
	matrix.m[3][0] = 0.0f;
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_numSplitScreenPlayers == 2)
		matrix.m[3][1] = 0.65f;
	else
		matrix.m[3][1] = 1.8f;
	matrix.m[3][2] = 5.0f;
	Vector4 light(1.0f, 1.0f, 1.0f, 1.0f);
	device->SetLight(light, light);
	device->SetWorldMatrix(matrix);
	device->BeginMaterial(g_arrowMaterial);
	device->BeginPass(0);
	device->Draw(g_arrowUnk10, 0xFF0001);
	device->EndMaterial();
	device->Flush(3);
}

// FUNCTION: FLATOUT 0x00450ef0
// name: inferred - rev counter, gear, nitro and speed
void Player::DrawGauges()
{
	RaceViewport area;
	if (!GetScreenArea(this, &area))
		return;
	RenderDevice *device = g_renderDevice;
	if (!g_settings.m_overlayGauges && g_game->m_eventType != EVENTTYPE_STUNT)
		return;
	Quad quad;
	quad.m_color.m_value = 0xFFFFFFFF;
	quad.m_sourceLeft = 0.0f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = 1.0f;
	quad.m_sourceBottom = 1.0f;
	float scaleX = device->m_width * (1.0f / 640.0f);
	float scaleY = device->m_height * (1.0f / 480.0f);
	float x;
	float y;
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
	{
		int manyPlayers = g_game->m_numSplitScreenPlayers > 2;
		int left = area.m_x < 0 && manyPlayers;
		int top = area.m_y < 0;
		if (left)
			x = scaleX * -11.0f + area.m_x;
		else
			x = (area.m_x + area.m_width) - scaleX * 126.0f;
		if (!manyPlayers && top)
			y = (area.m_y + area.m_height) - scaleY * 144.0f;
		else
			y = (area.m_y + area.m_height) - scaleY * 126.0f;
	}
	else
	{
		x = (area.m_x + area.m_width) - (640.0f - g_gaugesX) * scaleX;
		y = (area.m_y + area.m_height) - (480.0f - g_gaugesY) * scaleY;
	}
	quad.m_left = x;
	quad.m_top = y;
	quad.m_right = scaleX * 128.0f + x;
	quad.m_bottom = scaleY * 128.0f + y;
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
		quad.m_top = scaleY * 64.0f + y;
	device->Unk40();
	device->SetMaterial(&m_unk170);
	device->DrawQuad(quad);

	float value;
	switch (g_game->m_eventType)
	{
	case EVENTTYPE_DERBY:
		value = m_car->Unk416e40();
		break;
	case EVENTTYPE_STUNT:
		value = m_unk37C;
		break;
	default:
		value = m_unk314;
		break;
	}
	if (g_game->m_subEventType == SUBEVENTTYPE_RACE_TIMETRIAL)
		value = 0.0f;
	device->SetMaterial(&m_unk210);
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
	{
		quad.m_sourceLeft = 0.0f;
		quad.m_sourceTop = 0.0f;
		quad.m_sourceBottom = 1.0f;
		quad.m_sourceRight = (value * 68.0f + 18.0f) * (1.0f / 128.0f);
		quad.m_right = scaleX * quad.m_sourceRight * 128.0f + quad.m_left;
		device->DrawQuad(quad);
	}
	else
	{
		float level = 110.0f - value * 134.0f;
		SpriteVertex vertices[4];
		vertices[0].m_u = 65.0f / 128.0f;
		vertices[0].m_v = 58.0f / 128.0f;
		vertices[1].m_u = 0.0f;
		vertices[1].m_v = 110.0f / 128.0f;
		vertices[2].m_u = 0.0f;
		if (level > 0.0f)
		{
			vertices[2].m_v = level * (1.0f / 128.0f);
			vertices[3].m_u = 65.0f / 128.0f;
			vertices[3].m_v = 58.0f / 128.0f;
		}
		else
		{
			vertices[2].m_v = 0.0f;
			vertices[3].m_u = (65.0f / (58.0f - level)) * level * (-1.0f / 128.0f);
			vertices[3].m_v = 0.0f;
		}
		vertices[0].m_position.x = scaleX * 65.0f + x;
		vertices[0].m_position.y = scaleY * 58.0f + y;
		vertices[0].m_position.z = 1.0f;
		vertices[0].m_color = 0xFFFFFFFF;
		vertices[1].m_position.x = scaleX * 0.0f + x;
		vertices[1].m_position.y = scaleY * 110.0f + y;
		vertices[1].m_position.z = 1.0f;
		vertices[1].m_color = 0xFFFFFFFF;
		vertices[2].m_position.x = scaleX * 0.0f + x;
		vertices[2].m_position.y = vertices[2].m_v * scaleY * 128.0f + y;
		vertices[2].m_position.z = 1.0f;
		vertices[2].m_color = 0xFFFFFFFF;
		vertices[3].m_position.x = vertices[3].m_u * scaleX * 128.0f + x;
		vertices[3].m_position.y = vertices[3].m_v * scaleY * 128.0f + y;
		vertices[3].m_position.z = 1.0f;
		vertices[3].m_color = 0xFFFFFFFF;
		device->DrawVertices(vertices);
	}

	Car *car = m_car;
	const Gearbox &gearbox = car->m_performance.m_gearbox;
	int gear;
	if (gearbox.m_clutchState && gearbox.GetClutch() < 0.5f)
		gear = 0;
	else
		gear = gearbox.m_gear;
	gear++;
	quad.m_sourceLeft = gear * 0.125f;
	quad.m_sourceTop = 0.0f;
	quad.m_sourceRight = quad.m_sourceLeft + 0.125f;
	quad.m_sourceBottom = 1.0f;
	quad.m_left = g_gearX * scaleX + quad.m_left;
	quad.m_top = g_gearY * scaleY + quad.m_top;
	float width = scaleX * 16.0f;
	quad.m_right = width + quad.m_left;
	float height = scaleY * 16.0f;
	quad.m_bottom = height + quad.m_top;
	device->SetMaterial(m_unk24);
	device->DrawQuad(quad);

	if (g_game->m_gameMode != GAMEMODE_SPLITSCREEN || g_game->m_eventType == EVENTTYPE_STUNT)
	{
		NeedleVertex vertices[4];
		device->SetMaterial(m_unk20);
		value = car->m_performance.m_engine.m_rpm / g_gaugeMaxRpm;
		if (*(int *)&value < 0)
			value = 0.0f;
		else if (*(int *)&value > 0x3f800000)
			value = 1.0f;
		PlaceNeedle(vertices, 0.7853982f, 4.712389f, value, g_needleWidth * 0.5f, (g_needleLength - g_needleTail) * scaleX, g_needleTail * scaleX);
		float needleX = g_needleX * scaleX;
		float needleY = g_needleY * scaleY;
		for (int i = 0; i < 4; i++)
		{
			vertices[i].x = needleX + vertices[i].x + x;
			vertices[i].y = y + needleY + vertices[i].y;
			vertices[i].z = 1.0f;
			vertices[i].m_color = 0xFF000000;
		}
		vertices[0].m_u = 0.0f;
		vertices[0].m_v = 0.0f;
		vertices[1].m_u = 1.0f;
		vertices[1].m_v = 0.0f;
		vertices[2].m_u = 1.0f;
		vertices[2].m_v = 1.0f;
		vertices[3].m_u = 0.0f;
		vertices[3].m_v = 1.0f;
		device->DrawVertices((const SpriteVertex *)vertices);
	}

	if (g_game->m_subEventType != SUBEVENTTYPE_RACE_TIMETRIAL)
	{
		if ((m_unk470 && m_unk304) || (!m_unk470 && m_unk304 && m_unk308 < 200) || (g_game->m_eventType == EVENTTYPE_STUNT && m_unk388))
		{
			device->SetMaterial(&m_unk30);
			quad.m_sourceLeft = 0.0f;
			quad.m_sourceTop = 0.0f;
			quad.m_sourceRight = 1.0f;
			quad.m_sourceBottom = 1.0f;
			quad.m_color.m_value = 0xFFFFFFFF;
			quad.m_left = g_nitroLightX * scaleX + x;
			quad.m_top = g_nitroLightY * scaleY + y;
			quad.m_right = width + quad.m_left;
			quad.m_bottom = height + quad.m_top;
			device->DrawQuad(quad);
		}
	}

	double speed;
	if (g_settings.m_imperialUnits)
		speed = floor((m_car->m_body.m_speed.Length() * 3.6f) * 0.6213f);
	else
		speed = floor(m_car->m_body.m_speed.Length() * 3.6f);
	float textX = g_speedX * scaleX + x;
	float textY = g_speedY * scaleY + y;
	Font *font = g_fontManager->GetFont("Ingame10");
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	unsigned int oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	wchar_t text[10];
	swprintf(text, L"%i", (int)speed);
	float textWidth = 0.0f;
	float textHeight = 0.0f;
	font->GetTextSize(text, &textWidth, &textHeight, 0);
	font->Draw(textX - textWidth, textY, 0, 0, text);
	font->m_color.m_value = oldColor;
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;

	font = g_fontManager->GetFont("Ingame10");
	oldScaleX = font->m_scaleX;
	oldScaleY = font->m_scaleY;
	oldColor = font->m_color.m_value;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	textX = g_speedUnitX * scaleX + x;
	textY = g_speedUnitY * scaleY + y;
	if (g_settings.m_imperialUnits)
		font->Draw(textX, textY, 0, 0, L"mph");
	else
		font->Draw(textX, textY, 0, 0, L"kph");
	font->m_scaleY = oldScaleY;
	font->m_color.m_value = oldColor;
	font->m_scaleX = oldScaleX;
	device->Unk44();
}
