// Geometry of the pieces of the track.
// File name: inferred, the functions 0x409c20..0x409e10 lie behind those of AIDriver.
#include "Track.h"
#include "Spline.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x00409bd0
// name: inferred - 0 at the start of the section, 1 at the start of the next one
float TrackSection::GetPart(const Vector3 &point) const
{
	float start = (point - m_left).Dot(m_unk20);
	float end = -(point - m_next->m_right).Dot(m_next->m_unk20);
	return start / (start + end);
}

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
	CurveTime time;
	time.m_time = t;
	time.m_square = t * t;
	time.m_cube = time.m_square * t;
	Vector3 point;
	point.x = CatmullRom(previous->m_unk44.x, m_unk44.x, next->m_unk44.x, last->m_unk44.x, time);
	point.y = 0.0f;
	point.z = CatmullRom(previous->m_unk44.z, m_unk44.z, next->m_unk44.z, last->m_unk44.z, time);
	return point;
}

// FUNCTION: FLATOUT 0x00409e10
// name: inferred - point on a Catmull-Rom curve between this section and the next one, side 0 is the left border and 1 the right one
Vector3 TrackSection::GetPoint(float t, float side) const
{
	const TrackSection *previous = m_previous;
	const TrackSection *next = m_next;
	const TrackSection *last = next->m_next;
	CurveTime time;
	time.m_time = t;
	time.m_square = t * t;
	time.m_cube = time.m_square * t;
	float left = 1.0f - side;
	float x0 = previous->m_left.x * left + previous->m_right.x * side;
	float z0 = previous->m_left.z * left + previous->m_right.z * side;
	float x1 = m_left.x * left + m_right.x * side;
	float z1 = m_left.z * left + m_right.z * side;
	float x2 = next->m_left.x * left + next->m_right.x * side;
	float z2 = next->m_left.z * left + next->m_right.z * side;
	float x3 = last->m_left.x * left + last->m_right.x * side;
	float z3 = last->m_left.z * left + last->m_right.z * side;
	Vector3 point;
	point.x = CatmullRom(x0, x1, x2, x3, time);
	point.y = 0.0f;
	point.z = CatmullRom(z0, z1, z2, z3, time);
	return point;
}

// FUNCTION: FLATOUT 0x00409fa0
// name: inferred - radius of the circle through the start of the next section and the points of the line at this distance ahead of it and behind it.
// The original has inline assembly for the cross product, written in C++, stays OPEN
float TrackSection::GetCurveRadius(int *direction, float distance) const
{
	const TrackSection *section = m_next;
	Vector3 middle = section->m_unk44;
	float rest = distance;
	while (rest > section->m_length)
	{
		rest -= section->m_length;
		section = section->m_next;
	}
	Vector3 ahead;
	ahead = section->GetLinePoint(rest / section->m_length);
	section = this;
	rest = distance;
	while (rest > section->m_length)
	{
		rest -= section->m_length;
		section = section->m_previous;
	}
	Vector3 behind;
	behind = section->GetLinePoint(1.0f - rest / section->m_length);

	float a = GetDistance(middle, behind);
	float b = GetDistance(ahead, middle);
	float c = GetDistance(behind, ahead);
	if (direction)
	{
		Vector3 toAhead;
		toAhead.SetDifference(ahead, middle);
		Vector3 toBehind;
		toBehind.SetDifference(behind, middle);
		Vector3 cross;
		SetCross(cross, toAhead, toBehind);
		if (cross.y > 0.0f)
			*direction = 1;
		else
			*direction = -1;
	}
	float half = (c + b + a) * 0.5f;
	float area = sqrtf((half - c) * (half - b) * (half - a) * half);
	if (area >= 0.001f)
		return c * b * a / (area * 4.0f);
	return 1000000.0f;
}

// FUNCTION: FLATOUT 0x0040a220
// name: inferred - mixes the radius over 15 and over 20 metres and keeps the direction of the curve when it is narrow, 0x401b80 calls it for all sections
void TrackSection::UpdateRadius()
{
	int direction = 0;
	float radius = GetCurveRadius(&direction, 15.0f);
	m_unk84 = GetCurveRadius(NULL, 20.0f) * 0.25f + radius * 0.75f;
	if (m_unk84 < 80.0f)
		m_unk88 = direction;
	else
		m_unk88 = 0;
}
