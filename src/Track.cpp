// Search for the piece of the track at a point.
// File name: inferred, 0x402bc0 lies before the functions of AIManoeuvre.
#include "Player.h"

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
