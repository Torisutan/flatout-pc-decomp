// Text and pictures of the credits.
// File name: inferred (functions 0x4576f0 and 0x457a10, names of the files they read).
#include <malloc.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Application.h"
#include "Color.h"
#include "Controller.h"
#include "File.h"
#include "FloatToInt.h"
#include "Font.h"
#include "FontManager.h"
#include "FullScreenImage.h"
#include "Game.h"
#include "GUI.h"
#include "LuaTable.h"
#include "Music.h"
#include "NetworkScript.h"
#include "RenderDevice.h"
#include "Sound.h"
#include "Timer.h"

enum
{
	MAX_CREDITS_LINES = 4096,	// name: inferred - room on the stack in 0x4576f0
	CREDITS_PICTURE_TIME = 5000,	// name: inferred - milliseconds, see 0x457a10
	CREDITS_FADE_TIME = 2000
};

// FUNCTION: FLATOUT 0x004576f0
// name: inferred - reads "data/language/credits.txt" and "data/menu/credits.bed". The first character of the file marks it as wide text
void GUI::LoadCredits()
{
	File file("data/language/credits.txt", 9);
	int length = file.GetSize() / 2 - 1;
	m_creditsText = (wchar_t *)malloc(length * sizeof(wchar_t));
	file.m_stream->Seek(2, 0);
	file.Read(m_creditsText, length * sizeof(wchar_t));
	file.Close();

	wchar_t **lines = (wchar_t **)_alloca(MAX_CREDITS_LINES * sizeof(wchar_t *));
	int numLines = 0;
	lines[0] = m_creditsText;
	for (int i = 0; i < length; i++)
	{
		if (m_creditsText[i] == L'\r')
			m_creditsText[i] = 0;
		else if (m_creditsText[i] == L'\n')
		{
			m_creditsText[i] = 0;
			numLines++;
			if (i < length - 2)
				lines[numLines] = &m_creditsText[i + 1];
		}
	}
	m_numCreditsLines = numLines;
	m_creditsLines = (wchar_t **)malloc(numLines * sizeof(wchar_t *));
	memcpy(m_creditsLines, lines, numLines * sizeof(wchar_t *));

	LuaState lua("unnamed");
	lua.RunFile("data/menu/credits.bed", 0);
	LuaValue pictures = lua["Pictures"];
	m_numCreditsPictures = pictures.GetCount();
	m_creditsPictures = new String[m_numCreditsPictures];
	for (int j = 0, count = m_numCreditsPictures; j < count; j++)
		m_creditsPictures[j] = pictures[j + 1].ToString();
}

// FUNCTION: FLATOUT 0x00457a10
// name: inferred - called by the script function PlayCredits 0x464430: the lines move up in front of the pictures until a key ends it.
// Background::Update is expanded here with its inline assembly, see there, stays OPEN
void GUI::PlayCredits()
{
	CloseMusic();
	if (g_unk6BFF4C && g_currentSong != -1)
	{
		CloseMusic();
		StartMusic("data/music/12_race.ogg", MUSIC_TITLE);
		g_currentSong = -1;
	}
	g_controllerManager->Poll();
	g_controllerManager->ClearPressed();

	RenderDevice *device = g_renderDevice;
	int width = device->m_width;
	int height = device->m_height;
	float scaleX = width * (1.0f / 640.0f);
	float scaleY = height * (1.0f / 480.0f);
	Font *font = g_fontManager->GetFont("Ingame14");
	unsigned int oldColor = font->m_color.m_value;
	float oldScaleX = font->m_scaleX;
	float oldScaleY = font->m_scaleY;
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color.m_value = 0xFFFFFFFF;
	Font *smallFont = g_fontManager->GetFont("Ingame10");
	smallFont->m_scaleX = scaleX;
	smallFont->m_scaleY = scaleY;
	smallFont->m_color.m_value = g_palette[5];

	float lineHeight = font->m_lineHeight * scaleY;
	float position = 0.0f;
	int done = 0;
	int numVisible = (int)(height / lineHeight + 2.0f);
	Timer timer;
	timer.Reset();
	FullScreenImage *image = NULL;
	FullScreenImage *nextImage = NULL;
	m_background.Load(m_creditsPictures[0].c_str());
	int picture = 1 % m_numCreditsPictures;
	int fading = 0;
	int timeLeft = 0;
	while (!g_application->m_unk2C && !done)
	{
		g_application->PumpMessages(0);
		timer.Update();
		int frameTime = timer.GetFrameTime();
		float seconds = frameTime * 0.001f;
		m_background.Update();
		g_controllerManager->Poll();
		timeLeft -= frameTime;
		if (fading == 0)
		{
			if (m_background.m_state == BACKGROUND_LOADED)
				nextImage = m_background.TakeImage();
			if (timeLeft <= 0 && nextImage)
			{
				fading = 1;
				timeLeft = CREDITS_FADE_TIME;
			}
		}
		else if (fading == 1 && timeLeft <= 0)
		{
			image = nextImage;
			nextImage = NULL;
			fading = 0;
			timeLeft = CREDITS_PICTURE_TIME;
			m_background.Load(m_creditsPictures[picture].c_str());
			picture = (picture + 1) % m_numCreditsPictures;
		}
		position += seconds * 2.0f;
		while (position > (float)m_numCreditsLines)
			position -= (float)m_numCreditsLines;

		device->BeginFrame(0.0f);
		device->SetState(2, 0);
		device->SetState(3, 8);
		device->Clear(0, 1.0f, CLEAR_COLOR | CLEAR_DEPTH);
		device->Unk40();
		if (image)
			image->Draw(1.0f);
		if (fading == 1)
			nextImage->Draw((DWORD)((255 - timeLeft * 255 / CREDITS_FADE_TIME) << 24 | 0xFFFFFF));
		float y = -(float)((position - floor(position)) * lineHeight);
		int line = FloatToInt(position);
		int lastColor = -1;
		for (int i = 0; i < numVisible; i++)
		{
			if (line >= 0 && line < m_numCreditsLines)
			{
				const wchar_t *text = m_creditsLines[line];
				int color = 0;
				if (text[0] == L'\\')
				{
					color = text[1] - L'0';
					text += 2;
				}
				if (color != lastColor)
				{
					font->m_color.m_value = g_palette[64 + color];
					lastColor = color;
				}
				font->DrawPlain(48.0f * scaleX, y, text);
			}
			line++;
			y += lineHeight;
		}
		device->Unk44();
		device->EndFrame();
		UpdateSound();
		if (g_networkScript)
			g_networkScript->Update(frameTime);
		device->Present();
		if (KeyboardController::s_pressed[VK_ESCAPE] || KeyboardController::s_pressed[VK_RETURN] || g_controllerManager->IsActionPressed(0))
			done = 1;
		g_controllerManager->ClearPressed();
	}
	m_background.Clear();
	font->m_scaleX = oldScaleX;
	font->m_scaleY = oldScaleY;
	font->m_color.m_value = oldColor;
	m_backgroundImage = NULL;
	if (m_backgroundName.size() > 0)
	{
		m_background.Load(m_backgroundName.c_str());
		m_fading = 0;
		m_fade = 1.0f;
	}
	CloseMusic();
	StartTitleMusic();
}
