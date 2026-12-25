// Tyre marks on the ground.
// File name: inferred (0x4c1c30..0x4c2c1c build and draw strips behind the four wheels of a car).
#ifndef SKIDMARKS_H
#define SKIDMARKS_H

#include "Color.h"
#include "DeviceBuffers.h"
#include "LineBatch.h"
#include "LinkedList.h"
#include "VectorMath.h"

enum
{
	MAX_SKID_SEGMENTS = 16,
	MAX_SKID_VERTICES = 256
};

// INSTANCE: FLATOUT 0x004c27d0 ??4SkidVertex@@QAEAAU0@ABU0@@Z
// name: inferred - 24 bytes, the last two pairs of the strip are at its end
struct SkidVertex
{
	Vector3 m_position;			// +0x00
	Color m_color;				// +0x0C, 0x4c1e20 lowers its alpha to three quarters, 0x4c27d0 copies it as one value. 0x4c1c30 stores the size of the array in front
								// of it, because the color has a destructor
	float m_u;					// +0x10
	float m_v;					// +0x14
};

// name: inferred - connected part of the marks
struct SkidSegment
{
	~SkidSegment() {}	// evidence: 0x41cf90 calls an empty destructor for each of the 16

	void Clear()
	{
		m_min.Clear();
		m_max.Clear();
		m_unk18.Clear();
		m_unk24 = 0;
		m_firstVertex = 0;
		m_numVertices = 0;
	}

	Vector3 m_min;		// +0x00
	Vector3 m_max;		// +0x0C
	Vector3 m_unk18;	// +0x18
	int m_unk24;		// +0x24
	int m_firstVertex;	// +0x28
	int m_numVertices;	// +0x2C
};

// name: inferred - marks of one wheel, the segments and vertices are used in a circle
class SkidMarks
{
public:
	SkidMarks();
	// name: inferred - expanded in 0x41cf90
	~SkidMarks() { delete[] m_vertices; }
	void End();
	void Unk4c1f50(const Vector3 *point, const Vector3 &normal, const Matrix &matrix, float strength, float a, int kind);	// 0x004c1f50, name: unknown - makes the mark longer, NULL ends it
	void RemoveFirst(int numVertices);	// 0x004c1d40
	void Fade(int firstVertex);			// 0x004c1e20
	// name: inferred - expanded in the constructor and in 0x42c400
	void Clear()
	{
		m_segments[0].Clear();
		m_firstSegment = 0;
		m_lastSegment = 0;
		m_length = 0.0f;
		m_isActive = 0;
		m_unk31C = 0;
	}

	SkidSegment m_segments[MAX_SKID_SEGMENTS];	// +0x000
	int m_firstSegment;			// +0x300
	int m_lastSegment;			// +0x304
	Color m_color;				// +0x308
	float m_unk30C;				// +0x30C, 0x4c1f50 multiplies the last part of the color with it
	int m_maxVertices;			// +0x310
	SkidVertex *m_vertices;		// +0x314
	float m_length;				// +0x318, since the last pair of vertices
	int m_unk31C;				// +0x31C
	int m_isActive;				// +0x320
	float m_width;				// +0x324
};

extern PooledList<SkidMarks *> g_skidMarks;	// 0x00694f10, drawn by 0x4c2800

// name: inferred - forgets the marks of the last race, expanded in 0x44abd0
inline void ClearSkidMarks()
{
	if (g_skidMarks.m_count)
	{
		g_skidMarks.m_previous->m_next = g_skidMarks.m_free;
		g_skidMarks.m_free = g_skidMarks.m_next;
	}
	g_skidMarks.m_count = 0;
	g_skidMarks.m_previous = &g_skidMarks;
	g_skidMarks.m_next = &g_skidMarks;
}

// name: inferred - connected part that is drawn
struct SkidPart
{
	int m_numVertices;		// +0x0
	SkidVertex *m_vertices;	// +0x4
};

enum
{
	MAX_SKID_PARTS = 512
};

class CameraView;

extern IndexBuffer *g_skidIndices;		// 0x006bd958
extern VertexBuffer *g_skidVertices;	// 0x006bd95c
extern int g_skidMaterialIsSet;			// 0x006bd960
extern Material *g_skidMaterial;		// 0x006bd964
extern DrawCall g_skidDrawCall;			// 0x00694edc

void DrawSkidMarksLater(SkidMarks *marks);	// 0x004c1d80
void DrawSkidMarks(Material *material, CameraView *view);	// 0x004c2800
void DrawSkidParts(const SkidPart *parts, int numParts, int numVertices, int numIndices);	// 0x004c2ac0

#endif
