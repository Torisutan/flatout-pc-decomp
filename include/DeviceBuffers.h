// Vertex and index buffers of Direct3D.
// File name: inferred (function tables 0x667c04 and 0x667c14, functions 0x50d000 to 0x50d470).
#ifndef DEVICEBUFFERS_H
#define DEVICEBUFFERS_H

#include <windows.h>
#include <d3d9.h>
#include "RefCounted.h"

// VTABLE: FLATOUT 0x00667c04
// INSTANCE: FLATOUT 0x0050d050 ??_GIndexBuffer@@UAEPAXI@Z
// name: inferred - 16 bit indices, a dynamic buffer is filled from front to back
class IndexBuffer : public RefCounted
{
public:
	IndexBuffer(int numIndices, DWORD usage, D3DPOOL pool);
	virtual ~IndexBuffer();
	virtual void *Lock(int offset, int size, DWORD flags);	// overloads lie in the table in reverse order
	virtual void *Lock(int size);
	virtual int Unlock();

	void Create();

	// name: inferred - nothing is used yet, expanded in 0x505500 and 0x508050
	void Reset()
	{
		m_offset = 0;
		m_firstIndex = 0;
		m_freeSize = m_size;
		m_freeIndices = m_numIndices;
	}
	void Free();

	int m_offset;			// +0x08
	int m_firstIndex;		// +0x0C
	int m_freeSize;			// +0x10
	int m_freeIndices;		// +0x14
	bool m_isEmpty;			// +0x18, until the first Unlock
	IDirect3DIndexBuffer9 *m_buffer;	// +0x1C
	DWORD m_usage;			// +0x20
	D3DPOOL m_pool;			// +0x24
	void *m_data;			// +0x28, while it is locked
	int m_size;				// +0x2C
	int m_numIndices;		// +0x30
	int m_lockedSize;		// +0x34
};

// VTABLE: FLATOUT 0x00667c14
// INSTANCE: FLATOUT 0x0050d2b0 ??_GVertexBuffer@@UAEPAXI@Z
// name: inferred - a dynamic buffer is filled from front to back
class VertexBuffer : public RefCounted
{
public:
	VertexBuffer(DWORD format, int vertexSize, int numVertices, DWORD usage, D3DPOOL pool);
	virtual ~VertexBuffer();
	virtual IDirect3DVertexBuffer9 *GetBuffer() { return m_buffer; }	// the same code as 0x47ee50
	virtual void *Lock(int offset, int size, DWORD flags);	// overloads lie in the table in reverse order
	virtual void *Lock(int size);
	virtual int Unlock();

	void Create();

	// name: inferred - nothing is used yet, expanded in 0x505500 and 0x508050
	void Reset()
	{
		m_offset = 0;
		m_firstVertex = 0;
		m_freeSize = m_size;
		m_freeVertices = m_numVertices;
	}
	void Free();

	// name: inferred - goes on with vertices of another size, expanded in 0x507d10
	void SetFormat(DWORD format, int vertexSize)
	{
		m_format = format;
		if (vertexSize != m_vertexSize)
		{
			m_vertexSize = vertexSize;
			m_numVertices = m_size / vertexSize;
			m_firstVertex = (m_offset + vertexSize - 1) / vertexSize;
			m_offset = m_firstVertex * vertexSize;
			m_freeSize = m_size - m_offset;
			m_freeVertices = m_numVertices - m_firstVertex;
		}
	}

	int m_offset;			// +0x08
	int m_firstVertex;		// +0x0C
	int m_freeSize;			// +0x10
	int m_freeVertices;		// +0x14
	DWORD m_format;			// +0x18
	int m_vertexSize;		// +0x1C
	bool m_isEmpty;			// +0x20, until the first Unlock
	IDirect3DVertexBuffer9 *m_buffer;	// +0x24
	DWORD m_usage;			// +0x28
	D3DPOOL m_pool;			// +0x2C
	void *m_data;			// +0x30, while it is locked
	int m_size;				// +0x34
	int m_numVertices;		// +0x38
	int m_lockedSize;		// +0x3C
};

extern DWORD g_bufferUsage;		// 0x006bfd78, flags for all buffers
extern int g_bufferMemory;		// 0x006c00f8, bytes in all buffers

// name: inferred - gives the memory back but keeps the object, expanded in 0x50d070, 0x507f20
inline void IndexBuffer::Free()
{
	if (m_buffer)
	{
		m_buffer->Release();
		g_bufferMemory -= m_size;
	}
	m_buffer = NULL;
	m_isEmpty = true;
}

// name: inferred - gives the memory back but keeps the object, expanded in 0x50d2d0, 0x507f20
inline void VertexBuffer::Free()
{
	if (m_buffer)
	{
		m_buffer->Release();
		g_bufferMemory -= m_size;
	}
	m_buffer = NULL;
	m_isEmpty = true;
}

#endif
