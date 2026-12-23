// Pictures for the border of a window.
// File name: string - see WindowBorder.h.
#include "Memory.h"
#include "Texture.h"
#include "WindowBorder.h"

unsigned int g_numWindowBorderUsers;
WindowBorder *g_windowBorder;

// FUNCTION: FLATOUT 0x00467fd0
// name: inferred - constructor, loads the nine pictures
WindowBorder::WindowBorder()
{
	m_upLeft = LoadMaterial("border_upleft");
	m_up = LoadMaterial("border_up");
	m_upRight = LoadMaterial("border_upright");
	m_left = LoadMaterial("border_left");
	m_right = LoadMaterial("border_right");
	m_down = LoadMaterial("border_down");
	m_downLeft = LoadMaterial("border_downleft");
	m_downRight = LoadMaterial("border_downright");
	m_background = LoadMaterial("window_background");
}

// FUNCTION: FLATOUT 0x00468050
// name: inferred - destructor, frees the nine pictures
WindowBorder::~WindowBorder()
{
	delete m_upLeft;
	delete m_up;
	delete m_upRight;
	delete m_left;
	delete m_right;
	delete m_down;
	delete m_downLeft;
	delete m_downRight;
	delete m_background;
}

// FUNCTION: FLATOUT 0x00468260
// name: inferred - every material is called "border_upleft"
Material *WindowBorder::LoadMaterial(const char *name)
{
	String path("data/menu/");
	path += name;
	path += ".tga";
	Material *material = new Material("border_upleft");
	material->m_texture = g_textureManager->Load(path.c_str(), 1, 0x26);
	material->m_unk14 = 1;
	material->m_flags = 0x42;
	material->m_unk40.x = 0.0f;
	material->m_unk40.y = 0.0f;
	material->m_unk40.z = 0.0f;
	material->m_unk40.w = 0.0f;
	material->m_unk50.x = 0.0f;
	material->m_unk50.y = 0.0f;
	material->m_unk50.z = 0.0f;
	material->m_unk50.w = 0.0f;
	return material;
}
