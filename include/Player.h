// A driver in the race, human or computer.
// File name: inferred (Car+0x3728 points to it).
#ifndef PLAYER_H
#define PLAYER_H

#include "GameString.h"
#include "Track.h"
#include "VectorMath.h"

class Car;
struct RaceWorld;

// name: inferred - where on the track a driver is
struct TrackPosition
{
	TrackSection *m_section;	// +0x00
	int m_unk4;				// +0x04
	TrackSection *m_unk8;	// +0x08
	float m_side;			// +0x0C, 0.5 is the middle, see 0x408360
};

// name: inferred - position and movement of a driver, used through one pointer in 0x405fd0 and 0x406390
struct DriverMotion
{
	// name: inferred - inlined in 0x405f10
	void GetPositionAhead(Vector3 &result, float time) const
	{
		result.x = m_unk3C.x * time + m_position.x;
		result.y = m_unk3C.y * time + m_position.y;
		result.z = m_unk3C.z * time + m_position.z;
	}

	// name: inferred - inlined in 0x4039e0
	void GetPointInFront(Vector3 &result, float distance) const
	{
		result.x = m_unkC.x * distance + m_position.x;
		result.y = m_unkC.y * distance + m_position.y;
		result.z = m_unkC.z * distance + m_position.z;
	}

	Vector3 m_position;		// +0x00
	Vector3 m_unkC;			// +0x0C
	Vector3 m_unk18;		// +0x18
	Vector3 m_unk24;		// +0x24
	int m_unk30[3];			// +0x30
	Vector3 m_unk3C;		// +0x3C, 0x405f10 adds it to the position to aim ahead
	Vector3 m_unk48;		// +0x48, change of the vector at +0x3C, see 0x409750
	float m_unk54;			// +0x54
};

// name: inferred - owner of a car, set by the Car constructor 0x41c1d0 from its second argument
// VTABLE: FLATOUT 0x00660598
class Player
{
public:
	Player(int index);			// 0x00447680
	virtual ~Player();			// 0x00447770
	virtual void Unk4(float time);	// 0x00449cf0
	virtual void Unk8();		// 0x00449a50
	virtual void UnkC();		// 0x00449920
	virtual void Unk10(int a, int b);	// 0x00448600
	virtual void Unk14(int a, int b);	// 0x00448c90
	virtual void Unk18(int a, int b);	// 0x00448f60
	virtual void Unk1C(RaceWorld *world, int b);	// 0x00448f60
	virtual void Unk20(RaceWorld *world, int b);	// 0x00448f60
	virtual void Unk24(int a);	// 0x00448f70
	virtual void Unk28();		// 0x00448ff0
	virtual TrackSection *GetSection();	// 0x00406410
	virtual void Unk30();		// 0x0044fe70
	virtual int Unk34(int a);	// 0x00449280

	char m_pad4[0x18];		// +0x004
	float m_unk1C;			// +0x01C, distance along the track, 0x4092d0 subtracts it from the one of a section
	char m_pad20[0x2A0];	// +0x020
	Car *m_car;				// +0x2C0
	int m_unk2C4;			// +0x2C4, position in the script table "Players", counted from 0
	int m_unk2C8;			// +0x2C8
	int m_unk2CC;			// +0x2CC
	int m_unk2D0;			// +0x2D0
	int m_unk2D4;			// +0x2D4
	char m_pad2D8[0x4C];	// +0x2D8
	int m_index;			// +0x324, selects the equipment list
	int m_unk328;			// +0x328
	int m_unk32C;			// +0x32C
	int m_unk330;			// +0x330
	int m_unk334;			// +0x334
	int m_unk338;			// +0x338
	int m_unk33C;			// +0x33C
	int m_unk340;			// +0x340
	char m_pad344[0xC];		// +0x344
	int m_unk350;			// +0x350
	char m_pad354[0x38];	// +0x354
	WideString m_name;		// +0x38C
	TrackPosition m_trackPosition;	// +0x3A8
	char m_pad3B8[0xC];		// +0x3B8
	float m_unk3C4;			// +0x3C4
	float m_unk3C8;			// +0x3C8
	char m_pad3CC[8];		// +0x3CC
	int m_unk3D4;			// +0x3D4
	int m_unk3D8;			// +0x3D8
	float m_unk3DC;			// +0x3DC
	char m_pad3E0[0xC];		// +0x3E0
	DriverMotion m_motion;	// +0x3EC
	char m_pad444[0x5C];	// +0x444
	int m_unk4A0;			// +0x4A0, bit 0 full brake, bit 1 neutral gear, see 0x406cf0
	float m_unk4A4;			// +0x4A4, time until the next higher gear is allowed
	float m_unk4A8;			// +0x4A8, time until the next lower gear is allowed
	char m_pad4AC[0x24];	// +0x4AC
};

// FUNCTION: FLATOUT 0x00406410
// name: inferred - slot 11 of the vtables of all drivers, returns the member at +0x3A8
inline TrackSection *Player::GetSection()
{
	return m_trackPosition.m_section;
}

// name: inferred - what the race passes to every driver in each update, only a few members are known
struct RaceWorld
{
	char m_pad0[0x1E120];	// +0x00000
	float m_unk1E120;		// +0x1E120, time since the last update, see 0x406cf0
	int m_unk1E124;			// +0x1E124
	int m_unk1E128;			// +0x1E128
};

// name: inferred - the global object with the pointers to all drivers, only these members are known
struct DriverList
{
	int GetCount() const { return m_end - m_first; }

	TrackSection *FindSection(const Vector3 &point, TrackSection *start, float distance);	// 0x00402bc0

	char m_pad0[0x10];		// +0x0000
	TrackSection m_unk10;	// +0x0010, 0x402bc0 starts here when it gets no section
	char m_padA4[0x9B6C];	// +0x00A4
	float m_length;			// +0x9C10, of the whole track, see 0x4092d0
	float m_unk9C14;		// +0x9C14
	int m_unk9C18;			// +0x9C18
	Player **m_first;		// +0x9C1C
	Player **m_end;			// +0x9C20
};

extern DriverList *g_driverList;	// 0x006c5220

#endif
