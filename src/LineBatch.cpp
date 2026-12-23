// File name: inferred, see LineBatch.h.
#include "LineBatch.h"
#include "Array.h"
#include "Memory.h"
#include "RenderDevice.h"

int g_unk695138;
Material g_lineMaterial;

// FUNCTION: FLATOUT 0x004f2970
// name: inferred - start values, also expanded in 0x5060b0
DrawCall::DrawCall()
{
	m_material = 0;
	m_bones = NULL;
	m_unk8 = 0x300;
	m_numVertices = 0;
	m_format = 0;
	m_vertexSize = 0;
	m_primitiveType = D3DPT_TRIANGLELIST;
	m_numPrimitives = 0;
	m_numIndices = 0;
	m_memory = NULL;
	m_indices = 0;
	m_firstVertex = 0;
	m_unk20 = 0;
	m_firstIndex = 0;
	m_vertexBuffer = NULL;
	m_indexBuffer = NULL;
}

// FUNCTION: FLATOUT 0x004f29c0
// name: inferred - takes over everything, called in 0x4beff0
void DrawCall::Copy(const DrawCall &call)
{
	m_material = call.m_material;
	m_bones = call.m_bones;
	m_unk8 = call.m_unk8;
	m_format = call.m_format;
	m_vertexSize = call.m_vertexSize;
	m_primitiveType = call.m_primitiveType;
	m_numVertices = call.m_numVertices;
	m_numPrimitives = call.m_numPrimitives;
	m_numIndices = call.m_numIndices;
	m_firstVertex = call.m_firstVertex;
	m_unk20 = call.m_unk20;
	m_firstIndex = call.m_firstIndex;
	m_vertexBuffer = call.m_vertexBuffer;
	m_indexBuffer = call.m_indexBuffer;
	m_memory = call.m_memory;
	m_indices = call.m_indices;
}

// FUNCTION: FLATOUT 0x005060b0
// name: inferred - no lines yet
LineBatch::LineBatch()
{
	m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
	m_vertexSize = sizeof(SpriteVertex);
	m_primitiveType = D3DPT_LINELIST;
	m_vertices = NULL;
	m_next = NULL;
	m_numLineVertices = 0;
	m_capacity = 0;
	g_unk695138 = 0;
}

// FUNCTION: FLATOUT 0x00506110
// name: inferred - moves the vertices to a larger array
void LineBatch::Reserve(int capacity)
{
	SpriteVertex *vertices = new SpriteVertex[capacity];
	int count = m_numLineVertices;
	if (count)
		g_copyMemory(vertices, m_vertices, count * sizeof(SpriteVertex));
	delete[] m_vertices;
	m_vertices = vertices;
	m_next = vertices + count;
	m_capacity = capacity;
}

// FUNCTION: FLATOUT 0x00506180
// name: inferred - a line of one colour
void LineBatch::Add(const Vector3 &from, const Vector3 &to, const DWORD &color)
{
	if (m_numLineVertices > m_capacity - 2)
		Reserve(m_capacity + 1024);
	SpriteVertex *vertex = m_next;
	vertex[0].m_position = from;
	vertex[0].m_color = color;
	vertex[0].m_u = vertex[0].m_v = 0.0f;
	vertex[1].m_position = to;
	vertex[1].m_color = color;
	vertex[1].m_u = vertex[1].m_v = 0.0f;
	m_next = vertex + 2;
	m_numLineVertices += 2;
}

// FUNCTION: FLATOUT 0x005061f0
// name: inferred - a line with a colour for each end
void LineBatch::Add(const Vector3 &from, const DWORD &fromColor, const Vector3 &to, const DWORD &toColor)
{
	if (m_numLineVertices > m_capacity - 2)
		Reserve(m_capacity + 1024);
	SpriteVertex *vertex = m_next;
	vertex[0].m_position = from;
	vertex[0].m_color = fromColor;
	vertex[0].m_u = vertex[0].m_v = 0.0f;
	vertex[1].m_position = to;
	vertex[1].m_color = toColor;
	vertex[1].m_u = vertex[1].m_v = 0.0f;
	m_next = vertex + 2;
	m_numLineVertices += 2;
}

// FUNCTION: FLATOUT 0x00506260
// name: inferred - copies the lines to the dynamic buffers, at most 4096 vertices at once
void LineBatch::Draw()
{
	if (m_numLineVertices <= 0)
		return;
	RenderDevice *device = g_renderDevice;
	VertexBuffer *vertexBuffer = device->GetDynamicVertexBuffer(m_format, m_vertexSize);
	IndexBuffer *indexBuffer = device->GetDynamicIndexBuffer();
	if (!vertexBuffer || !indexBuffer)
	{
		m_next = m_vertices;
		m_numLineVertices = 0;
		return;
	}
	device->ResetWorldMatrix();
	int count = m_numLineVertices;
	int numIndices = MAX_LINE_VERTICES;
	if (count <= MAX_LINE_VERTICES)
		numIndices = count;
	g_lineMaterial.m_shader = g_unk6C4964;
	device->BeginMaterial(&g_lineMaterial);
	device->BeginPass(0);
	unsigned short *indices = (unsigned short *)indexBuffer->Lock(numIndices * sizeof(unsigned short));
	if (indices)
	{
		for (int i = 0; i < numIndices; i++)
			indices[i] = (unsigned short)i;
		m_firstIndex = (short)indexBuffer->m_firstIndex;
		m_indexBuffer = indexBuffer;
		m_vertexBuffer = vertexBuffer;
		indexBuffer->Unlock();
	}
	SpriteVertex *source = m_vertices;
	while (count)
	{
		int number = count;
		if (number >= MAX_LINE_VERTICES)
			number = MAX_LINE_VERTICES;
		int size = number * sizeof(SpriteVertex);
		void *vertices = vertexBuffer->Lock(size);
		if (vertices)
		{
			g_copyMemory(vertices, source, size);
			source += number;
			m_numPrimitives = (short)(number >> 1);
			m_numVertices = (short)number;
			m_numIndices = (short)number;
			m_firstVertex = (short)vertexBuffer->m_firstVertex;
			m_unk20 = 0;
			vertexBuffer->Unlock();
			device->Draw(this, 0);
		}
		count -= number;
	}
	device->EndMaterial();
	m_next = m_vertices;
	m_numLineVertices = 0;
}
