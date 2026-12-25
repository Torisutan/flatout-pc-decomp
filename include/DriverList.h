// The track as the computer drivers see it: lines and sections, and all drivers of the race.
// File name: inferred (functions 0x401000..0x402ce0 work on the object at 0x6c5220).
#ifndef DRIVERLIST_H
#define DRIVERLIST_H

#include "AILine.h"
#include "Memory.h"
#include "Track.h"

class Player;
class RaceTrack;

enum
{
	MAX_TRACK_SECTIONS = 256	// name: inferred - the sections of DriverList end where its member +0x9C10 starts
};

// name: inferred - the global object with the pointers to all drivers
struct DriverList
{
	DriverList();								// 0x00401000
	~DriverList() { Free(); }					// name: inferred - expanded in 0x4a7740
	int GetCount() const { return m_drivers.GetCount(); }

	void Load(RaceTrack *track);				// 0x004011d0
	void Free();								// 0x00401260
	void Unk4010b0();							// 0x004010b0, makes the list of the drivers whose m_unk33C is 0
	void AddSections(int depth, float middle1, float middle2, float left1, float left2, float right1, float right2);	// 0x004012f0
	void BuildSections();						// 0x00401b80
	void LoadLines();							// 0x00402320
	void LoadSections();						// 0x004028d0

	TrackSection *FindSection(const Vector3 &point, TrackSection *start, float distance);	// 0x00402bc0

	TrackSection *FindSectionNear(const Vector3 &point, TrackSection *start);	// 0x00402ce0

	// name: inferred - inlined in 0x402ce0, -1 is the last section
	TrackSection *GetSection(int index)
	{
		if (index < 0)
			index = m_numSections - 1;
		int count = m_numSections;
		return &m_sections[index % count];
	}

	AILine *m_raceLine;		// +0x0000, name: string - "AIRaceLine"
	AILine *m_leftBorder;	// +0x0004, name: string - "AIBorderLineLeft"
	AILine *m_rightBorder;	// +0x0008, name: string - "AIBorderLineRight"
	int m_numSections;		// +0x000C
	TrackSection m_sections[MAX_TRACK_SECTIONS];	// +0x0010
	float m_length;			// +0x9C10, of the whole track, see 0x4092d0
	float m_unk9C14;		// +0x9C14
	RaceTrack *m_track;		// +0x9C18
	PointerList<Player *> m_drivers;	// +0x9C1C
	int m_unk9C28;			// +0x9C28, -1 after the constructor
};

extern DriverList *g_driverList;	// 0x006c5220

#endif
