// File name: inferred, see LoadingScreen.h.
#include "LoadingScreen.h"
#include "RenderDevice.h"
#include "Window.h"

LoadingScreen *g_loadingScreen;

// FUNCTION: FLATOUT 0x004c0420
// name: inferred - constructor, 0x451ba0 and 0x462150 allocate the object
LoadingScreen::LoadingScreen()
{
	m_isActive = 0;
	m_numParts = 0;
	m_part = 0;
	m_image = NULL;
	m_bar.m_unk18 = 0;
	m_drawCallback = NULL;
	m_font = NULL;
	m_text = NULL;
	m_bar.m_unk14 = 1;
	m_bar.m_flags = 2;
}

// FUNCTION: FLATOUT 0x004c0610
// name: inferred - adds to the progress of the part and draws when the last time was long enough ago
void LoadingScreen::AddProgress(float progress)
{
	m_timer.Update();
	m_progress += progress;
	unsigned int time = m_timer.m_time;
	if ((m_lastDraw != 0 || m_part != 0) && time - m_lastDraw < LOADING_DRAW_INTERVAL)
		return;
	m_lastDraw = time;
	if (m_progress > 1.0f)
		m_progress = 1.0f;
	Draw(time, GetBarPosition());
}

// FUNCTION: FLATOUT 0x004c0690
// name: inferred - keeps the bar moving while a file is read
void LoadingScreen::Update()
{
	m_timer.Update();
	unsigned int time = m_timer.m_time;
	if (time - m_lastDraw < LOADING_DRAW_INTERVAL)
		return;
	m_lastDraw = time;
	if (m_isActive)
		Draw(time, GetBarPosition());
}

// FUNCTION: FLATOUT 0x004c06e0
// name: inferred - the picture, the bar whose texture moves with the time, and the text
void LoadingScreen::Draw(int time, float progress)
{
	RenderDevice *device = g_renderDevice;
	progress = progress * 0.9f + 0.1f;
	if (!device->m_unk10[3])
		return;
	if (!device->BeginFrame(0.0f))
		return;
	device->SetState(2, 0);
	device->SetState(3, 8);
	device->Unk84(0);
	device->Unk40();
	DrawFullScreen(m_image, 1.0f);
	device->Flush(3);
	float width = (float)device->m_width;
	float scaleX = width * (1.0f / 640.0f);
	float height = (float)device->m_height;
	float scaleY = height * (1.0f / 480.0f);
	float offset = 1.0f - (time & 1023) * (1.0f / 1024.0f);
	Quad quad;
	quad.m_color.m_value = 0xFFFFFFFF;
	quad.m_sourceTop = 1.0f / 64.0f;
	quad.m_sourceBottom = 11.0f / 64.0f;
	quad.m_sourceLeft = offset;
	quad.m_left = 141.0f * scaleX;
	quad.m_top = 387.0f * scaleY;
	quad.m_right = (progress * 341.0f + 141.0f) * scaleX;
	quad.m_bottom = 392.0f * scaleY;
	quad.m_sourceRight = offset + progress;
	device->SetMaterial(&m_bar);
	device->DrawQuad(quad);
	device->Flush(3);
	Font *font = m_font;
	if (font && m_text)
	{
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		Color oldColor = font->m_color;
		font->m_scaleX = width * (1.0f / 640.0f);
		font->m_scaleY = height * (1.0f / 480.0f);
		font->m_color.m_value = 0xFFFFFFFF;
		font->Draw(136.0f * scaleX, 68.0f * scaleY, 0, 0.0f, m_text);
		font->m_color = oldColor;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
	}
	device->Unk44();
	device->EndFrame();
	if (m_drawCallback)
		m_drawCallback();
	device->Present();
}

// FUNCTION: FLATOUT 0x004c08e0
// name: inferred - 0x4c0490 gives it to the file system, which calls it while it reads
void UpdateLoadingScreen()
{
	if (g_loadingScreen)
		g_loadingScreen->Update();
}
