// Vertices that are collected and drawn together.
// File name: inferred (0x5060b0..0x506260 work on the member +0x1E0 of the device).
#ifndef LINEBATCH_H
#define LINEBATCH_H

#include <stdlib.h>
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
	// name: inferred - triangles in the memory of the program, expanded twice in 0x4739d0
	void Allocate(Material *material, int numVertices, int vertexSize, int numIndices, DWORD format)
	{
		m_material = material;
		m_memory = new char[numVertices * vertexSize];
		m_indices = new unsigned short[numIndices];
		m_vertexSize = vertexSize;
		m_format = format;
		m_primitiveType = D3DPT_TRIANGLELIST;
	}
	// name: inferred - nothing to draw yet, every vertex is used once in its order; expanded twice in 0x4739d0
	void NumberIndices(int count)
	{
		m_numIndices = 0;
		m_numPrimitives = 0;
		m_numVertices = 0;
		for (int i = 0; i < count; i++)
			m_indices[i] = i;
	}
	~DrawCall() {}	// evidence: 0x4c9100 and 0x4b9000 free arrays 4 bytes in front of them, so there is a destructor

	Material *m_material;	// +0x00, 0x476cd0 gives it to BeginMaterial
	union
	{
		const BoneMatrices *m_bones;	// +0x04, 0x475c90 sets it
		const Vector4 *m_shape;			// +0x04, name: inferred - 0x424490 sets it for the springs and the driveshaft of a car
	};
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

// name: inferred - what is drawn with one call, 0x473bb0 adds two of them, 0x4ef570 one for each part of a model
struct TreePicture;

struct DrawEntry
{
	union
	{
		DrawCall *m_call;				// +0x00
		const TreePicture *m_picture;	// +0x00, in the lists of the far trees, see Tree::Draw 0x4f3550
	};
	const void *m_place;		// +0x04, matrix of the node or its BoneMatrices, 0x4ef570
	float m_distance;			// +0x08, along the view direction
	int m_unkC;					// +0x0C
};

// INSTANCE: FLATOUT 0x004f37e0 ??1DrawList@@QAE@XZ
// name: inferred - the entries with the same m_layer, 0x4ef570 finds the list with it
struct DrawList
{
	DrawList() : m_begin(NULL), m_end(NULL), m_storageEnd(NULL) {}
	~DrawList() { free(m_begin); }		// 0x004f37e0

	unsigned int GetCount() const { return m_end - m_begin; }
	// name: inferred - expanded in 0x4f3fa0: as a member, not as two pointers compared in the function, the whole frame there falls into place
	bool IsEmpty() const { return m_begin == m_end; }

	void Allocate(int count)
	{
		m_begin = (DrawEntry *)malloc(count * sizeof(DrawEntry));
		m_end = m_begin;
		m_storageEnd = m_begin + count;
	}

	void Clear() { m_end = m_begin; }	// expanded in 0x4f38a0
	// name: inferred - expanded twice in 0x473bb0 and in 0x4ef570, no test for the end of the storage
	void Add(const DrawEntry &entry) { *m_end++ = entry; }

	DrawEntry *m_begin;			// +0x00
	DrawEntry *m_end;			// +0x04
	DrawEntry *m_storageEnd;	// +0x08
	int m_unkC;					// +0x0C
};

enum
{
	SKIN_LAYER = 17		// name: inferred - parts with matrices of bones, 0x4ef570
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


#endif
