// The track as the computer drivers see it, and the search for the piece of it at a point.
// File name: inferred, 0x401000..0x402ce0 lie before the functions of AIManoeuvre.
#include "CollisionQuery.h"
#include "DriverList.h"
#include "File.h"
#include "Game.h"
#include "GameString.h"
#include "LuaTable.h"
#include "Player.h"
#include "Race.h"
#include "Segment.h"
#include "VectorTools.h"

DriverList *g_driverList;	// 0x006c5220

// FUNCTION: FLATOUT 0x00401000
// name: inferred - constructor of the object at 0x6c5220, room for 8 drivers
DriverList::DriverList() : m_drivers()
{
	m_drivers.Reserve(8);
	m_length = 0.0f;
	m_raceLine = NULL;
	m_rightBorder = NULL;
	m_leftBorder = NULL;
	m_numSections = 0;
	m_track = NULL;
	m_unk9C28 = -1;
}

// FUNCTION: FLATOUT 0x004010b0
// name: inferred - fills the list again in every update, called by 0x44c570
void DriverList::Unk4010b0()
{
	m_drivers.Clear();
	Race *race = g_race;
	int count = race->GetNumPlayers();
	for (int i = 0; i < count; i++)
	{
		Player *player = race->GetPlayer(i);
		if (!player->m_unk33C)
			m_drivers.Add(player);
	}
}

// FUNCTION: FLATOUT 0x004011d0
// name: inferred - reads lines and sections of a track, 0x44b3a0 calls it when the track is loaded
void DriverList::Load(RaceTrack *track)
{
	m_track = track;
	LoadLines();
	BuildSections();
	LoadSections();
	m_unk9C14 = 100.0f;
	if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		float left = m_sections[0].m_left.Length();
		float right = m_sections[0].m_right.Length();
		m_unk9C14 = left > right ? left : right;
	}
}

// FUNCTION: FLATOUT 0x00401260
// name: inferred - deletes the lines, 0x4520c0 and 0x4a7740 call it
void DriverList::Free()
{
	if (m_rightBorder)
	{
		delete m_rightBorder;
		m_rightBorder = NULL;
	}
	if (m_leftBorder)
	{
		delete m_leftBorder;
		m_leftBorder = NULL;
	}
	if (m_raceLine)
	{
		delete m_raceLine;
		m_raceLine = NULL;
	}
	m_rightBorder = NULL;
	m_leftBorder = NULL;
	m_raceLine = NULL;
	m_numSections = 0;
	m_track = NULL;
}

// FUNCTION: FLATOUT 0x004012f0
// name: inferred - adds the section at the end of a piece of the three lines. When one of the lines leaves the straight way by more than a metre, the piece
// is cut in halves first, at most as often as the depth says.
void DriverList::AddSections(int depth, float middle1, float middle2, float left1, float left2, float right1, float right2)
{
	if (depth == 0)
	{
		Vector3 middle;
		middle = m_raceLine->GetPointAt(middle2);
		Vector3 left;
		left = m_leftBorder->GetPointAt(left2);
		Vector3 right;
		right = m_rightBorder->GetPointAt(right2);
		Segment segment;
		segment.m_start = left;
		segment.m_direction.SetDifference(right, left);
		Vector3 closest;
		segment.GetClosestPoint(middle, closest);
		float range = middle2 - middle1;
		if (range <= 0.001f)
			range = 0.001f;
		m_raceLine->GetClosestPoint(closest, middle, middle1 - range, middle2 + range);
		segment.GetClosestPoint(middle, closest);
		TrackSection *section = &m_sections[m_numSections++];
		section->m_unk44 = closest;
		section->m_left = left;
		section->m_right = right;
		return;
	}

	Vector3 leftStart;
	leftStart = m_leftBorder->GetPointAt(left1);
	Vector3 leftEnd;
	leftEnd = m_leftBorder->GetPointAt(left2);
	Vector3 rightStart;
	rightStart = m_rightBorder->GetPointAt(right1);
	Vector3 rightEnd;
	rightEnd = m_rightBorder->GetPointAt(right2);
	Vector3 middleStart;
	middleStart = m_raceLine->GetPointAt(middle1);
	Vector3 middleEnd;
	middleEnd = m_raceLine->GetPointAt(middle2);
	Vector3 up(0.0f, 1.0f, 0.0f);
	Vector3 leftDirection;
	leftDirection.SetDifference(leftEnd, leftStart);
	Vector3 rightDirection;
	rightDirection.SetDifference(rightEnd, rightStart);
	Vector3 leftNormal;
	SetCross(leftNormal, up, leftDirection);
	Vector3 rightNormal;
	SetCross(rightNormal, rightDirection, up);
	Normalize(leftNormal);
	Normalize(rightNormal);
	Vector3 middleDirection;
	middleDirection.SetDifference(middleEnd, middleStart);
	Vector3 middleNormal;
	SetCross(middleNormal, up, middleDirection);
	Normalize(middleNormal);

	float leftHalf = (left1 + left2) * 0.5f;
	Vector3 leftPoint = m_leftBorder->GetPointAt(leftHalf);
	float rightHalf = (right1 + right2) * 0.5f;
	Vector3 rightPoint = m_rightBorder->GetPointAt(rightHalf);
	float middleHalf = (middle1 + middle2) * 0.5f;
	Vector3 middlePoint = m_raceLine->GetPointAt(middleHalf);
	Vector3 leftOffset;
	leftOffset.SetDifference(leftPoint, leftStart);
	Vector3 rightOffset;
	rightOffset.SetDifference(rightPoint, rightStart);
	Vector3 middleOffset;
	middleOffset.SetDifference(middlePoint, middleStart);
	if (fabsf(leftOffset.Dot(leftNormal)) >= 1.0f || fabsf(rightOffset.Dot(rightNormal)) >= 1.0f || fabsf(middleOffset.Dot(middleNormal)) >= 1.5f)
	{
		AddSections(depth - 1, middle1, middleHalf, left1, leftHalf, right1, rightHalf);
		AddSections(depth - 1, middleHalf, middle2, leftHalf, left2, rightHalf, right2);
	}
	else
	{
		Vector3 middle;
		middle = m_raceLine->GetPointAt(middle2);
		Segment segment;
		segment.m_start = leftEnd;
		segment.m_direction.SetDifference(rightEnd, leftEnd);
		Vector3 closest;
		segment.GetClosestPoint(middle, closest);
		float range = middle2 - middle1;
		if (range <= 0.001f)
			range = 0.001f;
		m_raceLine->GetClosestPoint(closest, middle, middle1 - range, middle2 + range);
		segment.GetClosestPoint(middle, closest);
		TrackSection *section = &m_sections[m_numSections++];
		section->m_unk44 = closest;
		section->m_left = leftEnd;
		section->m_right = rightEnd;
	}
}

// FUNCTION: FLATOUT 0x00401b80
// name: inferred - makes the sections from the three lines, one for every 20 metres and more in curves, then links them and works out what the drivers need.
void DriverList::BuildSections()
{
	float length = m_raceLine->m_length;
	int count = (int)(length * 0.05f);
	float inverseLength = 1.0f / length;
	float smallest = inverseLength * 0.001f;
	float step = inverseLength * 20.0f;
	float lastPosition = 0.0f;
	float lastLeft = 0.0f;
	float lastRight = 0.0f;
	for (int i = 0; i < count; i++)
	{
		float position = i * (1.0f / count);
		if (i == 0)
			AddSections(0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		else
		{
			Vector3 point = m_raceLine->GetPointAt(position);
			Vector3 closest;
			float left = m_leftBorder->GetClosestPoint(point, closest, lastLeft, step * 2.0f + lastLeft);
			float right = m_rightBorder->GetClosestPoint(point, closest, lastRight, step * 2.0f + lastRight);
			if (left < lastLeft + smallest)
				left = lastLeft + smallest;
			if (right < lastRight + smallest)
				right = lastRight + smallest;
			AddSections(3, lastPosition, position, lastLeft, left, lastRight, right);
			lastLeft = left;
			lastRight = right;
		}
		lastPosition = position;
	}

	Vector3 up(0.0f, 1.0f, 0.0f);
	float distance = 0.0f;
	int numSections = m_numSections;
	for (int i = 0; i < numSections; i++)
	{
		TrackSection *section = &m_sections[i];
		if (i == 0)
			section->m_previous = &m_sections[numSections - 1];
		else
			section->m_previous = &m_sections[i - 1];
		if (i == numSections - 1)
			section->m_next = &m_sections[0];
		else
			section->m_next = &m_sections[i + 1];
		const TrackSection *next = section->m_next;
		Vector3 middle;
		middle.SetSum(section->m_left, section->m_right);
		Vector3 nextMiddle;
		nextMiddle.SetSum(next->m_left, next->m_right);
		middle *= 0.5f;
		nextMiddle *= 0.5f;
		section->m_unk80 = -1.0f;
		section->m_distance = distance;
		section->m_length = GetDistance(nextMiddle, middle);
		section->m_unk78 = GetDistance(section->m_right, section->m_left);
		section->m_unk98 = i;

		Vector3 leftDirection;
		leftDirection.SetDifference(next->m_left, section->m_left);
		Vector3 rightDirection;
		rightDirection.SetDifference(next->m_right, section->m_right);
		Vector3 across;
		across.SetDifference(section->m_left, section->m_right);
		SetCross(section->m_unk8, up, leftDirection);
		section->m_unk8 *= 1.0f / GetLength(section->m_unk8);
		SetCross(section->m_unk14, rightDirection, up);
		section->m_unk14 *= 1.0f / GetLength(section->m_unk14);
		SetCross(section->m_unk20, up, across);
		section->m_unk20 *= 1.0f / GetLength(section->m_unk20);
		section->m_unk50.SetDifference(section->m_next->m_unk44, section->m_unk44);
		section->m_unk50 *= 1.0f / GetLength(section->m_unk50);
		SetCross(section->m_unk5C, up, section->m_unk50);
		distance += section->m_length;
	}
	m_length = distance;

	// a driver should stay 1.8 metres away from the borders, but not farther than the line itself
	for (int i = 0; i < numSections; i++)
	{
		TrackSection *section = &m_sections[i];
		float width = GetDistance(section->m_right, section->m_left);
		float side = GetDistance(section->m_unk44, section->m_left);
		float inverseWidth = 1.0f / width;
		float part = inverseWidth * side;
		section->m_unk6C = part;
		if (side < 1.8f)
			section->m_unk68 = part;
		else
			section->m_unk68 = inverseWidth * 1.8f;
		if (side > width - 1.8f)
			section->m_unk70 = part;
		else
			section->m_unk70 = (width - 1.8f) * inverseWidth;
	}

	for (i = 0; i < m_numSections; i++)
		GetSection(i)->UpdateRadius();

	// smallest radius from here to the end of the curve, and the direction of this curve or of the next one
	for (i = 0; i < m_numSections; i++)
	{
		TrackSection *section = GetSection(i);
		float radius = section->m_unk84;
		int direction = section->m_unk88;
		if (direction)
		{
			for (const TrackSection *next = section->m_next; next->m_unk88 == direction && next != section; next = next->m_next)
			{
				if (radius > next->m_unk84)
					radius = next->m_unk84;
			}
		}
		section->m_unk90 = radius;
		if (!direction)
		{
			const TrackSection *next = section->m_next;
			while (!next->m_unk88)
				next = next->m_next;
			direction = next->m_unk88;
		}
		section->m_unk8C = direction;
	}
}

// FUNCTION: FLATOUT 0x00402320
// name: inferred - reads the three lines from "data/splines.ai" of the track
void DriverList::LoadLines()
{
	LuaState lua("unnamed");
	String path = m_track->m_path;
	path += "data/splines.ai";
	lua.RunFile(path.c_str(), 0);
	LuaValue splines = lua["Splines"];
	int count;
	count = splines["AIRaceLine"]["Count"].ToInt();
	{
		LuaValue points = splines["AIRaceLine"]["ControlPoints"];
		m_raceLine = new AILine(count);
		for (int i = 0; i < count; i++)
		{
			Vector3 point;
			point.x = points[i + 1][1].ToFloat();
			point.y = 0.0f;
			point.z = points[i + 1][3].ToFloat();
			m_raceLine->SetPoint(i, point);
		}
		m_raceLine->UpdateLength();
	}
	count = splines["AIBorderLineRight"]["Count"].ToInt();
	{
		LuaValue points = splines["AIBorderLineRight"]["ControlPoints"];
		m_rightBorder = new AILine(count);
		for (int i = 0; i < count; i++)
		{
			Vector3 point;
			point.x = points[i + 1][1].ToFloat();
			point.y = 0.0f;
			point.z = points[i + 1][3].ToFloat();
			m_rightBorder->SetPoint(i, point);
		}
		m_rightBorder->UpdateLength();
	}
	count = splines["AIBorderLineLeft"]["Count"].ToInt();
	{
		LuaValue points = splines["AIBorderLineLeft"]["ControlPoints"];
		m_leftBorder = new AILine(count);
		for (int i = 0; i < count; i++)
		{
			Vector3 point;
			point.x = points[i + 1][1].ToFloat();
			point.y = 0.0f;
			point.z = points[i + 1][3].ToFloat();
			m_leftBorder->SetPoint(i, point);
		}
		m_leftBorder->UpdateLength();
	}
}

// FUNCTION: FLATOUT 0x004028d0
// name: inferred - reads what "data/sectors.ai" of the track says about the sections, the file may be missing
void DriverList::LoadSections()
{
	LuaState lua("unnamed");
	String path = m_track->m_path;
	path += "data/sectors.ai";
	if (!FileExists(path.c_str(), 0))
		return;
	lua.RunFile(path.c_str(), 0);
	int count = lua["SectorCount"].ToInt();
	if (count > m_numSections)
		count = m_numSections;
	LuaValue sectors = lua["Sectors"];
	for (int i = 0; i < count; i++)
	{
		GetSection(i)->m_unk80 = (float)sectors[i + 1]["SpeedLimit"].ToInt();
		if (sectors[i + 1]["CanReset"].IsNumeric())
			GetSection(i)->m_canReset = sectors[i + 1]["CanReset"].ToInt();
	}
}

// FUNCTION: FLATOUT 0x00402bc0
// name: inferred - looks at the start first, then up to the distance in both directions, first in the one where the point lies
TrackSection *DriverList::FindSection(const Vector3 &point, TrackSection *start, float distance)
{
	if (!start)
		start = &m_sections[0];
	int place = start->Locate(point);
	if (place == SECTION_INSIDE)
		return start;
	TrackSection *section;
	float rest;
	if (place != SECTION_BEHIND)
	{
		rest = distance;
		section = start->m_next;
		do
		{
			if (section->Locate(point) == SECTION_INSIDE)
				return section;
			rest -= section->m_length;
			section = section->m_next;
		} while (rest > 0.0f);
		rest = distance;
		section = start->m_previous;
		do
		{
			if (section->Locate(point) == SECTION_INSIDE)
				return section;
			rest -= section->m_length;
			section = section->m_previous;
		} while (rest > 0.0f);
	}
	else
	{
		rest = distance;
		section = start->m_previous;
		do
		{
			if (section->Locate(point) == SECTION_INSIDE)
				return section;
			rest -= section->m_length;
			section = section->m_previous;
		} while (rest > 0.0f);
		rest = distance;
		section = start->m_next;
		do
		{
			if (section->Locate(point) == SECTION_INSIDE)
				return section;
			rest -= section->m_length;
			section = section->m_next;
		} while (rest > 0.0f);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00402ce0
// name: inferred - looks at the sections around the start, at all of them when there is no start
TrackSection *DriverList::FindSectionNear(const Vector3 &point, TrackSection *start)
{
	TrackSection *section = start;
	if (!start)
	{
		for (int i = 0; i < m_numSections; i++)
		{
			section = GetSection(i);
			if (section->Locate(point) == SECTION_INSIDE)
				return section;
		}
	}
	else
	{
		int i;
		for (i = 0; i < 5; i++)
		{
			if (section->Locate(point) == SECTION_INSIDE)
				return section;
			section = section->m_next;
		}
		section = start->m_previous;
		for (i = 0; i < 4; i++)
		{
			if (section->Locate(point) == SECTION_INSIDE)
				return section;
			section = section->m_previous;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00402d80
// name: inferred - height of the ground below or above a point, 0 when there is none. 0x407030 draws its marks there
float GetGroundHeight(const Vector3 &position)
{
	Segment line;
	TrackHit hit;
	Vector3 start = position;
	start.y += 200.0f;
	line.m_start = start;
	line.m_direction = Vector3(0.0f, -200.0f - start.y, 0.0f);
	Vector3 high(start.x + 0.6f, start.y, start.z + 0.6f);
	Vector3 low(start.x - 0.6f, -200.0f, start.z - 0.6f);
	CenterBox box;
	box.m_halfSize.SetDifference(high, low);
	box.m_halfSize *= 0.5f;
	box.m_center.SetSum(low, high);
	box.m_center *= 0.5f;
	CollisionQuery query;
	const TrackTriangle *triangles[128];
	float fraction = 1.0f;
	Race *race = g_race;
	int count = query.FindTriangles(race->m_world.m_track, NULL, box, triangles, race->m_world.m_surfaces, 2, 128);
	if (count && race->m_world.m_track->SweepSphere(&hit, line, 0.1f, triangles, count, &fraction, false))
		return hit.m_position.y;
	return 0.0f;
}
