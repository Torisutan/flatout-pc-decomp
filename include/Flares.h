// The sun and its flares.
// File name: string - "data/global/flares/" 0x664318, "FlareMap" and "Flares" in the function 0x4c6a00 that reads the script.
#ifndef FLARES_H
#define FLARES_H

#include "Array.h"
#include "Camera.h"
#include "DynamicObject.h"
#include "LineBatch.h"
#include "Material.h"

// name: inferred - one flare of the script: "UVTopLeft", "UVBottomRight", "Size", "Sharpness", "Location" and "AngleScale" in 0x4c6a00
struct Flare
{
	float m_left;			// +0x00, "UVTopLeft"
	float m_right;			// +0x04, "UVBottomRight"
	float m_top;			// +0x08
	float m_bottom;			// +0x0C
	float m_size;			// +0x10, in radians
	float m_sharpness;		// +0x14
	float m_location;		// +0x18, 0 in the middle of the screen, on the line through the sun
	float m_angleScale;		// +0x1C, "AngleScale", makes it larger away from the middle
	float m_angleRotation;	// +0x20, "AngleRotation"
};

class DrawLists;
struct VisibleList;

// name: string - see above
class Flares
{
public:
	explicit Flares(const char *name);	// 0x004c6a00
	~Flares();
	void DrawSun(const CameraView *view);	// 0x004c7940
	void Unk4c7500(const CameraView *view, DrawLists *lists, VisibleList *visible);	// 0x004c7500, name unknown
	void Draw(const CameraView *view);	// 0x004c7d80

	Material m_unk0;		// +0x000, "GlowMap"
	float m_size;			// +0x0A0, "GlowSize" in radians, 0x4c7940 makes the half width of the sun on the screen from it
	int m_unkA4[3];			// +0x0A4
	Material m_unkB0;		// +0x0B0, "FlareMap"
	Array<Flare> m_flares;	// +0x150
	Vector3 m_direction;	// +0x15C, name: inferred - 0x4c7940 adds it to the position of the view
	int m_unk168[2];		// +0x168
	Vector4 m_projected;	// +0x170, name: inferred - result of 0x4c7940, not yet divided
	DrawCall m_unk180;		// +0x180, 256 squares that cover all of m_unk590, one for each texel of m_unk4F0
	int m_unk1B4[3];		// +0x1B4
	CameraView m_view;		// +0x1C0, name: inferred - looks from the camera to the sun, see 0x4c7500
	Material m_unk4F0;		// +0x4F0, its texture is the picture that this view makes
	Texture *m_unk590;		// +0x590
	int m_unk594;			// +0x594, set by 0x4c7500 when the camera looks into the direction of the sun
};

enum
{
	SUN_TEXTURE_SIZE = 16	// name: inferred - width and height of the two textures made in 0x4c6a00
};

// name: inferred - vertex on the screen, already divided, 0x4c6a00 fills a buffer with them
struct ScreenVertex
{
	float m_x;		// +0x00
	float m_y;		// +0x04
	float m_z;		// +0x08
	float m_w;		// +0x0C
	float m_u;		// +0x10
	float m_v;		// +0x14
};

extern Material g_unk6C3FC0[4];	// 0x006c3fc0, in place of the materials of the objects while 0x4c7500 draws
extern Material g_unk6C4240[2];	// 0x006c4240, the same for transparent ones

#endif
