// Records of the model files (*.bgm).
// File name: inferred (0x4c3290 reads the files, 0x460be0 the same data from memory).
#ifndef MODELFILE_H
#define MODELFILE_H

#include "VectorMath.h"
#include <d3d9.h>

// name: inferred - all records in this file, from the order in which 0x4c3290 and 0x460be0 read them
struct VertexHeader
{
	int m_unk0;	// +0x00
	int m_count;	// +0x04
	int m_vertexSize;	// +0x08
	int m_format;	// +0x0C
};

struct IndexHeader
{
	int m_unk0;	// +0x00
	int m_count;	// +0x04
};

struct MemoryHeader
{
	int m_unk0;	// +0x00
	int m_count;	// +0x04
	int m_elementSize;	// +0x08
};

struct PartHeader
{
	int m_unk0;	// +0x00
	int m_material;	// +0x04
	int m_unk8;	// +0x08
	int m_unkC;	// +0x0C
	int m_unk10;	// +0x10
	D3DPRIMITIVETYPE m_primitiveType;	// +0x14
	int m_unk18;	// +0x18
};

struct PartBuffer
{
	int m_buffer;	// +0x00
	int m_offset;	// +0x04, bytes
};

struct ModelBox
{
	Vector3 m_center;	// +0x00
	Vector3 m_halfSize;	// +0x0C
	int m_unk18;	// +0x18
	int m_numParts;	// +0x1C
};

enum
{
	PART_RECORD_SIZE = 0x34	// name: inferred - the numbers behind PartHeader are not used here
};

#endif
