// Pictures for the border of a window.
// File name: string - "border_upleft" 0x6620e8 and its neighbours, 0x467fd0..0x468260 load and free them.
#ifndef WINDOWBORDER_H
#define WINDOWBORDER_H

#include "Material.h"

// name: inferred - 0x458130 creates one that all menus of a race share
class WindowBorder
{
public:
	WindowBorder();		// 0x00467fd0
	~WindowBorder();	// 0x00468050

	static Material *LoadMaterial(const char *name);	// 0x00468260

	// named after the files
	Material *m_upLeft;			// +0x00
	Material *m_up;				// +0x04
	Material *m_upRight;		// +0x08
	Material *m_left;			// +0x0C
	Material *m_right;			// +0x10
	Material *m_down;			// +0x14
	Material *m_downLeft;		// +0x18
	Material *m_downRight;		// +0x1C
	Material *m_background;		// +0x20
};

extern unsigned int g_numWindowBorderUsers;	// 0x006c5254, name: inferred - 0x458130 counts up, 0x459970 counts down
extern WindowBorder *g_windowBorder;	// 0x006c5258, name: inferred - freed when nobody uses it

#endif
