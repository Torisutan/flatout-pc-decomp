// Vertices that are collected and drawn together.
// File name: inferred (0x5060b0..0x506260 work on the member +0x1E0 of the device).
#ifndef LINEBATCH_H
#define LINEBATCH_H

#include <windows.h>
#include <d3d9.h>
#include "VectorMath.h"

// name: inferred - position, colour and texture coordinates, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1. new[] keeps their number in front of
// them, so the type has a destructor.
struct SpriteVertex
{
	~SpriteVertex() {}

	Vector3 m_position;	// +0x00
	DWORD m_color;		// +0x0C
	float m_u;			// +0x10
	float m_v;			// +0x14
};

class VertexBuffer;
class IndexBuffer;

class Material;

// name: inferred - matrices of the bones of a node. 0x475c90 and 0x4ef570 hand on the address of the pair ObjectNode +0x114
struct BoneMatrices
{
	int m_count;		// +0x00
	Matrix *m_matrices;	// +0x04
};

// name: inferred - what is drawn, also the parts of a model, one for each material: vertex format, kind of primitive and the part of the buffers, filled in 0x506260
struct DrawCall
{
	DrawCall();
	void Copy(const DrawCall &call);
	~DrawCall() {}	// evidence: 0x4c9100 and 0x4b9000 free arrays 4 bytes in front of them, so there is a destructor

	Material *m_material;	// +0x00, 0x476cd0 gives it to BeginMaterial
	const BoneMatrices *m_bones;	// +0x04, 0x475c90 sets it
	union
	{
		unsigned int m_unk8;	// +0x08
		struct
		{
			unsigned int m_layer : 8;	// name: inferred - number of the list that 0x4ef570 and 0x473bb0 add it to
			unsigned int m_unk9 : 23;
			unsigned int m_unk11 : 1;
		};
	};
	DWORD m_format;		// +0x0C
	int m_vertexSize;	// +0x10
	D3DPRIMITIVETYPE m_primitiveType;	// +0x14
	unsigned short m_numVertices;	// +0x18
	unsigned short m_numPrimitives;	// +0x1A
	unsigned short m_numIndices;	// +0x1C
	unsigned short m_firstVertex;	// +0x1E
	unsigned short m_unk20;		// +0x20
	unsigned short m_firstIndex;	// +0x22
	VertexBuffer *m_vertexBuffer;	// +0x24
	IndexBuffer *m_indexBuffer;	// +0x28
	char *m_memory;		// +0x2C, see BUFFER_MEMORY
	unsigned short *m_indices;		// +0x30, in the memory of the program like m_memory
};

// name: inferred - lines, two vertices for each
struct LineBatch : public DrawCall
{
	LineBatch();
	~LineBatch() { delete[] m_vertices; }
	void Reserve(int capacity);
	void Add(const Vector3 &from, const Vector3 &to, const DWORD &color);
	void Add(const Vector3 &from, const DWORD &fromColor, const Vector3 &to, const DWORD &toColor);
	void Draw();	// 0x00506260

	SpriteVertex *m_vertices;	// +0x34
	SpriteVertex *m_next;		// +0x38
	int m_numLineVertices;		// +0x3C
	int m_capacity;				// +0x40
};

enum
{
	MAX_LINE_VERTICES = 4096	// name: inferred - drawn at once in 0x506260
};

extern int g_unk695138;	// 0x00695138

#endif
