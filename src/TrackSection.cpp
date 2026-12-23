// Geometry of the pieces of the track.
// File name: inferred, the functions 0x409c20..0x409e10 lie behind those of AIDriver.
#include "Track.h"

// FUNCTION: FLATOUT 0x00409c20
// name: inferred - where a point lies: inside, ahead of the next section, behind this one or beside the borders
int TrackSection::Locate(const Vector3 &point) const
{
	Vector3 a = point - m_left;
	Vector3 b = point - m_next->m_right;
	if ((m_next->m_right.z - m_next->m_left.z) * b.x + (m_next->m_left.x - m_next->m_right.x) * b.z < 0.0f)
		return SECTION_AHEAD;
	if ((m_right.x - m_left.x) * a.z + (m_left.z - m_right.z) * a.x < 0.0f)
		return SECTION_BEHIND;
	if ((m_left.x - m_next->m_left.x) * a.z + (m_next->m_left.z - m_left.z) * a.x < 0.0f)
		return SECTION_BESIDE;
	if ((m_next->m_right.x - m_right.x) * b.z + (m_right.z - m_next->m_right.z) * b.x < 0.0f)
		return SECTION_BESIDE;
	return SECTION_INSIDE;
}

// FUNCTION: FLATOUT 0x00409d00
// name: inferred - point on a Catmull-Rom curve through the points at +0x44 of four sections, the height is 0
Vector3 TrackSection::GetLinePoint(float t) const
{
	const TrackSection *next = m_next;
	const TrackSection *previous = m_previous;
	const TrackSection *last = next->m_next;
	float t2 = t * t;
	float t3 = t2 * t;
	return Vector3(
		Interpolate(previous->m_unk44.x, m_unk44.x, next->m_unk44.x, last->m_unk44.x, t, t2, t3),
		0.0f,
		Interpolate(previous->m_unk44.z, m_unk44.z, next->m_unk44.z, last->m_unk44.z, t, t2, t3));
}

// FUNCTION: FLATOUT 0x00409e10
// name: inferred - point on a Catmull-Rom curve between this section and the next one, side 0 is the left border and 1 the right one
Vector3 TrackSection::GetPoint(float t, float side) const
{
	const TrackSection *previous = m_previous;
	const TrackSection *next = m_next;
	const TrackSection *last = next->m_next;
	float t2 = t * t;
	float t3 = t2 * t;
	float left = 1.0f - side;
	float x0 = previous->m_left.x * left + previous->m_right.x * side;
	float z0 = previous->m_left.z * left + previous->m_right.z * side;
	float x1 = m_left.x * left + m_right.x * side;
	float z1 = m_left.z * left + m_right.z * side;
	float x2 = next->m_left.x * left + next->m_right.x * side;
	float z2 = next->m_left.z * left + next->m_right.z * side;
	float x3 = last->m_left.x * left + last->m_right.x * side;
	float z3 = last->m_left.z * left + last->m_right.z * side;
	return Vector3(
		(x1 * 1.5f - x0 * 0.5f - x2 * 1.5f + x3 * 0.5f) * t3 + (x0 - x1 * 2.5f + x2 * 2.0f - x3 * 0.5f) * t2 + (x2 * 0.5f - x0 * 0.5f) * t + x1,
		0.0f,
		(z1 * 1.5f - z0 * 0.5f - z2 * 1.5f + z3 * 0.5f) * t3 + (z0 - z1 * 2.5f + z2 * 2.0f - z3 * 0.5f) * t2 + (z2 * 0.5f - z0 * 0.5f) * t + z1);
}
