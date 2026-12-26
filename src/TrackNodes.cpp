// File name: inferred, see TrackNodes.h.
#include "TrackNodes.h"
#include <math.h>

// FUNCTION: FLATOUT 0x004f9280
// name: inferred - constructor
TrackModel::TrackModel()
{
	m_unk4 = 6;
	m_matrix = NULL;
	m_state = 0;
}

// FUNCTION: FLATOUT 0x004f92b0
// name: inferred - destructor, nothing of its own
TrackModel::~TrackModel()
{
}

// FUNCTION: FLATOUT 0x004f92c0
// name: inferred - see DrawnObject::Draw
void TrackModel::Draw(const CameraView *view, int a, DrawList *lists)
{
	const Matrix *matrix = m_matrix;
	Vector4 offset;
	offset.x = matrix->m[3][0] - view->m_worldMatrix.m[3][0];
	offset.y = matrix->m[3][1] - view->m_worldMatrix.m[3][1];
	offset.z = matrix->m[3][2] - view->m_worldMatrix.m[3][2];
	Model *model = m_lods.Select(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
	if (model)
	{
		DrawEntry entry;
		float distance = offset.x * view->m_worldMatrix.m[2][0] + offset.y * view->m_worldMatrix.m[2][1]
			+ offset.z * view->m_worldMatrix.m[2][2];
		entry.m_place = matrix;
		entry.m_distance = distance;
		entry.m_unkC = m_unkC;
		for (DrawCall **part = model->m_parts.m_begin; part != model->m_parts.m_end; part++)
		{
			entry.m_call = *part;
			lists[entry.m_call->m_layer].Add(entry);
		}
	}
}

// FUNCTION: FLATOUT 0x004f93b0
// name: inferred - always the model with the least detail, all at the distance 0
void TrackModel::DrawFar(DrawList *lists) const
{
	Model *model = m_lods.m_lods[m_lods.m_numLods - 1].m_model;
	if (model)
	{
		DrawEntry entry;
		entry.m_place = m_matrix;
		entry.m_distance = 0.0f;
		entry.m_unkC = m_unkC;
		for (DrawCall **part = model->m_parts.m_begin; part != model->m_parts.m_end; part++)
		{
			entry.m_call = *part;
			lists[entry.m_call->m_layer].Add(entry);
		}
	}
}

// FUNCTION: FLATOUT 0x004f9430
// name: inferred - constructor
TrackPart::TrackPart()
{
	m_type = 11;
}

// FOLDED: FLATOUT 0x004f3450 ??1TrackPart@@UAE@XZ
// name: inferred - destructor. 0x4cd650, which deletes an array of them without optimization, calls the copy of ~DrawnObject for each
TrackPart::~TrackPart()
{
}

// FUNCTION: FLATOUT 0x004f9440
// name: inferred - see DrawnObject::Draw. The distance is that of the near or the far side of the box
void TrackPart::Draw(const CameraView *view, int a, DrawList *lists)
{
	DrawCall *call = m_call;
	bool behind = call->m_unk11;
	DrawEntry entry;
	entry.m_call = call;
	entry.m_place = NULL;
	entry.m_unkC = 0;
	Vector3 offset(m_center.x - view->m_worldMatrix.m[3][0], m_center.y - view->m_worldMatrix.m[3][1],
		m_center.z - view->m_worldMatrix.m[3][2]);
	float distance = offset.x * view->m_worldMatrix.m[2][0] + offset.y * view->m_worldMatrix.m[2][1]
		+ offset.z * view->m_worldMatrix.m[2][2];
	float extent = (fabsf(m_halfSize.x * view->m_worldMatrix.m[2][0]) + fabsf(m_halfSize.y * view->m_worldMatrix.m[2][1])
		+ fabsf(m_halfSize.z * view->m_worldMatrix.m[2][2])) * 0.9f;
	if (behind)
		distance += extent;
	else
		distance -= extent;
	entry.m_distance = distance;
	lists[call->m_layer].Add(entry);
}
