// The track as the computer drivers see it, and the search for the piece of it at a point.
// File name: inferred, 0x401000..0x402ce0 lie before the functions of AIManoeuvre.
#include "CollisionQuery.h"
#include "File.h"
#include "Game.h"
#include "GameString.h"
#include "LuaTable.h"
#include "Player.h"
#include "Race.h"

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
		m_unk9C14 = right > left ? right : left;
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
	float fraction = 1.0f;
	Vector3 start = position;
	start.y += 200.0f;
	line.m_start = start;
	line.m_direction = Vector3(0.0f, -200.0f - start.y, 0.0f);
	Vector3 high(start.x + 0.6f, start.y, start.z + 0.6f);
	Vector3 low(start.x - 0.6f, -200.0f, start.z - 0.6f);
	CenterBox box;
	box.m_halfSize = high - low;
	box.m_halfSize *= 0.5f;
	box.m_center = low + high;
	box.m_center *= 0.5f;
	CollisionQuery query;
	const TrackTriangle *triangles[128];
	int count = query.FindTriangles(g_race->m_world.m_track, NULL, box, triangles, g_race->m_world.m_surfaces, 2, 128);
	if (count && g_race->m_world.m_track->SweepSphere(&hit, line, 0.1f, triangles, count, &fraction, false))
		return hit.m_position.y;
	return 0.0f;
}
