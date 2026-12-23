// Shadow of a car on the ground.
// File name: inferred (0x473670..0x475d00 work on the object that 0x4737d0 constructs).
#ifndef CARSHADOW_H
#define CARSHADOW_H

#include <windows.h>
#include "Color.h"
#include "LineBatch.h"
#include "Material.h"
#include "Model.h"
#include "VectorMath.h"

class CameraView;
class ObjectNode;
class Ragdoll;

// name: inferred - position, color and place in the texture; allocated without the number in front that SpriteVertex gets
struct ShadowVertex
{
	Vector3 m_position;	// +0x00
	Color m_color;		// +0x0C
	float m_u;			// +0x10
	float m_v;			// +0x14
};

// name: inferred - what is drawn with one call, 0x473bb0 adds two of them
struct DrawEntry
{
	DrawCall *m_call;			// +0x00
	const void *m_place;		// +0x04, matrix of the node or its BoneMatrices, 0x4ef570
	float m_distance;			// +0x08, along the view direction
	int m_unkC;					// +0x0C
};

// name: inferred - the entries with the same m_layer, 0x4ef570 finds the list with it
struct DrawList
{
	// name: inferred - expanded twice in 0x473bb0 and in 0x4ef570, no test for the end of the storage
	void Add(const DrawEntry &entry) { *m_end++ = entry; }

	DrawEntry *m_begin;	// +0x00
	DrawEntry *m_end;	// +0x04
	int m_unk8;			// +0x08
	int m_unkC;			// +0x0C
};

enum
{
	MAX_SHADOW_VERTICES = 768,	// name: inferred - allocated in 0x4739d0
	SHADOW_LAYER = 4			// name: inferred - see DrawCall::m_layer
};

// name: inferred - bits of CarShadow::m_flags, 0x4739d0
enum
{
	SHADOW_TEXTURE = 1,		// drawn into a texture first, 0x473d20 lays it on the ground
	SHADOW_SIMPLE = 4,		// 0x474ea0
	SHADOW_SKIN = 8			// other shader, for the driver
};

// VTABLE: FLATOUT 0x00662808
// name: inferred - 0x475b40 draws the car and its wheels from the light into a texture; one for the car and one for the driver of a
// local player
class CarShadow
{
public:
	CarShadow();
	~CarShadow();
	virtual void Draw(const CameraView *view, int a, DrawList *lists);

	void Init(int flags, int size);
	void Update();
	void UpdateSimple();	// 0x00474ea0
	void UpdateTexture();	// 0x00473d20
	void UpdateBounds();	// 0x00475500
	void DrawTexture();

	Bounds m_bounds;			// +0x010
	int m_unk38;				// +0x038
	unsigned int m_flags;		// +0x03C
	DrawCall m_textureCall;		// +0x040
	DrawCall m_simpleCall;		// +0x074
	Material m_material;		// +0x0B0
	Material m_textureMaterial;	// +0x150, for the drawing into the texture
	int m_unk1F0[8];			// +0x1F0
	Vector4 m_light;			// +0x210, direction
	int m_unk220[4];			// +0x220
	Matrix m_lightMatrix;		// +0x230
	float m_halfWidth;			// +0x270
	float m_halfHeight;			// +0x274
	ObjectNode *m_node;			// +0x278
	ObjectNode *m_wheelNodes[4];	// +0x27C
	Ragdoll *m_ragdoll;			// +0x28C
};

void DrawShadowNode(ObjectNode *node);	// 0x00475c90

// name: inferred - how the points of the ground get their place in the texture and their strength
extern Vector3 g_shadowScaleU;		// 0x006c0a7c
extern Vector3 g_shadowScaleV;		// 0x006c0a88
extern Vector3 g_shadowCenter;		// 0x006c0a94
extern float g_shadowFadeScale;		// 0x006b0fe4
extern float g_shadowFadeHeight;	// 0x006b0fe8

#endif
