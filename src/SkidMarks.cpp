// File name: inferred, see SkidMarks.h.
// Not written: 0x4c1f50, which adds a pair of vertices, contains inline assembly in the original.
#include "BoxCuller.h"
#include "Camera.h"
#include "RenderDevice.h"
#include "SkidMarks.h"

DrawCall g_skidDrawCall;
IndexBuffer *g_skidIndices;
VertexBuffer *g_skidVertices;
int g_skidMaterialIsSet;
Material *g_skidMaterial;

// FUNCTION: FLATOUT 0x004c1c30
// name: inferred - constructor
SkidMarks::SkidMarks()
{
	m_width = 0.2f;
	m_maxVertices = MAX_SKID_VERTICES;
	m_vertices = new SkidVertex[MAX_SKID_VERTICES];
	memset(m_vertices, 0, MAX_SKID_VERTICES * sizeof(SkidVertex));
	Clear();
}

// FUNCTION: FLATOUT 0x004c1cc0
// name: inferred - the wheel left the ground or rolls again; a very short last piece is taken away
void SkidMarks::End()
{
	if (m_isActive && m_length <= 0.05f)
	{
		SkidSegment &segment = m_segments[m_lastSegment];
		if (segment.m_numVertices <= 4)
		{
			segment.m_firstVertex = 0;
			segment.m_numVertices = 0;
			if (m_lastSegment != m_firstSegment)
				m_lastSegment = (m_lastSegment - 1) & (MAX_SKID_SEGMENTS - 1);
		}
		else
			segment.m_numVertices -= 2;
	}
	m_length = 0.0f;
	m_isActive = 0;
}

// FUNCTION: FLATOUT 0x004c1d40
// name: inferred - gives the oldest vertices back; a segment that would become too short goes completely
void SkidMarks::RemoveFirst(int numVertices)
{
	SkidSegment &segment = m_segments[m_firstSegment];
	if (segment.m_numVertices < numVertices + 4)
	{
		m_firstSegment = (m_firstSegment + 1) & (MAX_SKID_SEGMENTS - 1);
		segment.m_numVertices = 0;
	}
	else
	{
		segment.m_firstVertex += numVertices;
		segment.m_numVertices -= numVertices;
	}
}

// FUNCTION: FLATOUT 0x004c1d80
// name: inferred - 0x4c2800 draws what is in the list
void DrawSkidMarksLater(SkidMarks *marks)
{
	g_skidMarks.Add(marks);
}

// FUNCTION: FLATOUT 0x004c1e20
// name: inferred - the next eight pairs of vertices, which are used again soon, lose a quarter of their alpha
void SkidMarks::Fade(int firstVertex)
{
	int i;
	if (firstVertex <= m_maxVertices - 16)
	{
		SkidVertex *vertex = &m_vertices[firstVertex];
		for (i = 0; i < 8; i++)
		{
			int alpha = (vertex[0].m_color[3] * 3) >> 2;
			vertex[0].m_color[3] = alpha;
			vertex[1].m_color[3] = alpha;
			vertex += 2;
		}
	}
	else
	{
		int numPairs = (m_maxVertices - firstVertex) >> 1;
		SkidVertex *vertex = &m_vertices[firstVertex];
		for (i = 0; i < numPairs; i++)
		{
			int alpha = (vertex[0].m_color[3] * 3) >> 2;
			vertex[0].m_color[3] = alpha;
			vertex[1].m_color[3] = alpha;
			vertex += 2;
		}
		vertex = m_vertices;
		for (i = 0; i < 8 - numPairs; i++)
		{
			int alpha = (vertex[0].m_color[3] * 3) >> 2;
			vertex[0].m_color[3] = alpha;
			vertex[1].m_color[3] = alpha;
			vertex += 2;
		}
	}
}

// FUNCTION: FLATOUT 0x004c2800
// name: inferred - draws the marks in the list, as many as fit into the dynamic buffers at once
void DrawSkidMarks(Material *material, CameraView *view)
{
	if (g_skidMarks.m_count == 0)
		return;
	RenderDevice *device = g_renderDevice;
	g_skidMaterial = material;
	g_skidMaterialIsSet = 0;
	ViewVolume volume = view->m_volume;
	if (volume.m_far > 150.0f)
		volume.m_far = 150.0f;
	BoxCuller culler;
	culler.Set(view->m_worldMatrix, volume);
	int numParts = 0;
	int numVertices = 0;
	int numIndices = 0;
	g_skidVertices = device->GetDynamicVertexBuffer(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, sizeof(SkidVertex));
	g_skidIndices = device->GetDynamicIndexBuffer();
	if (!g_skidVertices || !g_skidIndices)
		return;
	g_skidDrawCall.m_material = g_skidMaterial;
	g_skidDrawCall.m_unk8 = 0;
	g_skidDrawCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
	g_skidDrawCall.m_vertexSize = sizeof(SkidVertex);
	g_skidDrawCall.m_primitiveType = D3DPT_TRIANGLESTRIP;
	g_skidDrawCall.m_vertexBuffer = g_skidVertices;
	g_skidDrawCall.m_indexBuffer = g_skidIndices;
	int maxVertices = g_skidVertices->m_freeVertices;
	int maxIndices = g_skidIndices->m_freeIndices;
	if (maxVertices > 2048 || maxVertices < 256)
		maxVertices = 2048;
	if (maxIndices > 2048 || maxIndices < 256)
		maxIndices = 2048;
	SkidPart parts[MAX_SKID_PARTS];
	for (ListNode<SkidMarks *> *node = g_skidMarks.m_next; node != &g_skidMarks; node = node->m_next)
	{
		SkidMarks *marks = node->m_item;
		int i = marks->m_firstSegment;
		int last = marks->m_lastSegment;
		for (;;)
		{
			const SkidSegment &segment = marks->m_segments[i];
			if (segment.m_numVertices != 0 && culler.TestBox(&segment.m_min.x))
			{
				int partVertices = segment.m_numVertices;
				int partIndices = partVertices;
				if (numIndices != 0)
				{
					if (numVertices + partVertices > maxVertices || partIndices + numIndices + 2 > maxIndices)
					{
						DrawSkidParts(parts, numParts, numVertices, numIndices);
						numParts = 0;
						numVertices = 0;
						numIndices = 0;
						maxVertices = g_skidVertices->m_freeVertices;
						maxIndices = g_skidIndices->m_freeIndices;
						if (maxVertices > 2048 || maxVertices < 256)
							maxVertices = 2048;
						if (maxIndices > 2048 || maxIndices < 256)
							maxIndices = 2048;
					}
					else
						partIndices += 2;
				}
				parts[numParts].m_numVertices = segment.m_numVertices;
				parts[numParts].m_vertices = &marks->m_vertices[segment.m_firstVertex];
				numVertices += partVertices;
				numIndices += partIndices;
				numParts++;
			}
			if (i == last)
				break;
			i = (i + 1) & (MAX_SKID_SEGMENTS - 1);
		}
	}
	if (numIndices != 0)
		DrawSkidParts(parts, numParts, numVertices, numIndices);
	if (g_skidMaterialIsSet)
		device->EndMaterial();
}

// FUNCTION: FLATOUT 0x004c2ac0
// name: inferred - one strip of triangles, two equal indices lead from one part to the next
void DrawSkidParts(const SkidPart *parts, int numParts, int numVertices, int numIndices)
{
	RenderDevice *device = g_renderDevice;
	if (!g_skidMaterialIsSet)
	{
		g_skidMaterialIsSet = 1;
		device->BeginMaterial(g_skidMaterial);
		device->BeginPass(0);
		device->ResetWorldMatrix();
	}
	WORD *indices = (WORD *)g_skidIndices->Lock(numIndices * sizeof(WORD));
	if (!indices)
		return;
	int i;
	int index = 0;
	for (i = 0; i < numParts; i++)
	{
		if (i != 0)
		{
			indices[0] = index - 1;
			indices[1] = index;
			indices += 2;
		}
		int numPairs = parts[i].m_numVertices >> 1;
		do
		{
			*indices++ = index++;
			*indices++ = index++;
			numPairs--;
		} while (numPairs > 0);
	}
	g_skidDrawCall.m_firstIndex = g_skidIndices->m_firstIndex;
	g_skidIndices->Unlock();
	char *vertices = (char *)g_skidVertices->Lock(numVertices * sizeof(SkidVertex));
	if (!vertices)
		return;
	for (i = 0; i < numParts; i++)
	{
		int size = parts[i].m_numVertices * sizeof(SkidVertex);
		g_copyMemory(vertices, parts[i].m_vertices, size);
		vertices += size;
	}
	g_skidDrawCall.m_firstVertex = g_skidVertices->m_firstVertex;
	g_skidDrawCall.m_unk20 = 0;
	g_skidVertices->Unlock();
	g_skidDrawCall.m_numPrimitives = numIndices - 2;
	g_skidDrawCall.m_numVertices = numVertices;
	g_skidDrawCall.m_numIndices = numIndices;
	device->Draw(&g_skidDrawCall, 0);
}
