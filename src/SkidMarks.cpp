// File name: inferred, see SkidMarks.h.
#include "SkidMarks.h"

// FUNCTION: FLATOUT 0x004c1c30
// name: inferred - constructor
SkidMarks::SkidMarks()
{
	m_width = 0.2f;
	m_maxVertices = MAX_SKID_VERTICES;
	m_vertices = new SkidVertex[MAX_SKID_VERTICES];
	memset(m_vertices, 0, MAX_SKID_VERTICES * sizeof(SkidVertex));
	m_segments[0].Clear();
	m_firstSegment = 0;
	m_lastSegment = 0;
	m_length = 0.0f;
	m_isActive = 0;
	m_unk31C = 0;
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

// FUNCTION: FLATOUT 0x004c1d80
// name: inferred - 0x4c2800 draws what is in the list
void DrawSkidMarksLater(SkidMarks *marks)
{
	g_skidMarks.Add(marks);
}
