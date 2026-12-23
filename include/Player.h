// A driver in the race, human or computer.
// File name: inferred (Car+0x3728 points to it).
#ifndef PLAYER_H
#define PLAYER_H

#include "Array.h"
#include "GameString.h"
#include "Material.h"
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

// name: inferred - only the virtual destructor is known, 0x447b20 deletes these objects
class PlayerPart
{
public:
	virtual ~PlayerPart();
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
	virtual void Unk38(int a) {}
	virtual void Unk3C() {}
	virtual int Unk40() { return 0; }
	virtual void Unk44(int a) {}
	virtual void Unk48(int a) {}
	virtual bool Unk4C() { return false; }
	virtual bool Unk50() { return true; }
	virtual void Unk54() {}

	void Free();				// 0x00447b20
	void Unk4478a0();			// 0x004478a0
	void Unk449c40();			// 0x00449c40
	void AddNitro(float amount);	// 0x00448f90
	void FreePictures();		// 0x0044fae0

	char m_pad4[0xC];		// +0x004
	Array<PlayerPart *> m_unk10;	// +0x010
	float m_unk1C;			// +0x01C, distance along the track, 0x4092d0 subtracts it from the one of a section
	Material *m_unk20;		// +0x020
	Material *m_unk24;		// +0x024
	char m_pad28[8];		// +0x028
	Material m_unk30;		// +0x030
	Material m_unkD0;		// +0x0D0
	Material m_unk170;		// +0x170
	Material m_unk210;		// +0x210
	int m_unk2B0;			// +0x2B0
	int m_unk2B4;			// +0x2B4
	int m_unk2B8;			// +0x2B8
	int m_unk2BC;			// +0x2BC
	Car *m_car;				// +0x2C0
	int m_unk2C4;			// +0x2C4, position in the script table "Players", counted from 0
	int m_unk2C8;			// +0x2C8
	bool m_unk2CC;			// +0x2CC
	bool m_unk2CD;			// +0x2CD
	int m_unk2D0;			// +0x2D0
	int m_unk2D4;			// +0x2D4
	char m_pad2D8[0x38];	// +0x2D8
	float m_unk310;			// +0x310
	char m_pad314[8];		// +0x314
	int m_unk31C;			// +0x31C
	int m_unk320;			// +0x320
	int m_index;			// +0x324, selects the equipment list
	int m_unk328;			// +0x328
	int m_unk32C;			// +0x32C
	int m_unk330;			// +0x330
	int m_unk334;			// +0x334
	int m_unk338;			// +0x338
	int m_unk33C;			// +0x33C
	int m_unk340;			// +0x340
	char m_pad344[4];		// +0x344
	int m_unk348;			// +0x348
	int m_unk34C;			// +0x34C
	int m_unk350;			// +0x350
	char m_pad354[0x18];	// +0x354
	unsigned int m_unk36C;	// +0x36C, looks like a color
	int m_unk370;			// +0x370
	int m_unk374;			// +0x374
	int m_unk378;			// +0x378
	int m_unk37C;			// +0x37C
	int m_unk380;			// +0x380
	int m_unk384;			// +0x384
	int m_unk388;			// +0x388
	WideString m_name;		// +0x38C
	TrackPosition m_trackPosition;	// +0x3A8
	int m_unk3B8;			// +0x3B8
	float m_unk3BC;			// +0x3BC, left and right end of the car across the track, see 0x40a940
	float m_unk3C0;			// +0x3C0
	float m_unk3C4;			// +0x3C4
	float m_unk3C8;			// +0x3C8
	float m_unk3CC;			// +0x3CC, distance from the start of the section
	char m_pad3D0[4];		// +0x3D0
	int m_unk3D4;			// +0x3D4
	int m_unk3D8;			// +0x3D8
	float m_unk3DC;			// +0x3DC
	char m_pad3E0[0xC];		// +0x3E0
	DriverMotion m_motion;	// +0x3EC
	char m_pad444[0x10];	// +0x444
	Vector3 m_unk454;		// +0x454
	Vector3 m_unk460;		// +0x460
	char m_pad46C[4];		// +0x46C
	int m_unk470;			// +0x470
	Vector3 m_unk474;		// +0x474
	char m_pad480[8];		// +0x480
	Vector3 m_unk488;		// +0x488
	Vector3 m_unk494;		// +0x494
	int m_unk4A0;			// +0x4A0, bit 0 full brake, bit 1 neutral gear, see 0x406cf0
	float m_unk4A4;			// +0x4A4, time until the next higher gear is allowed
	float m_unk4A8;			// +0x4A8, time until the next lower gear is allowed
	int m_unk4AC;			// +0x4AC
	int m_unk4B0;			// +0x4B0
	PlayerPart *m_unk4B4;	// +0x4B4
	float m_unk4B8;			// +0x4B8
	int m_unk4BC;			// +0x4BC
	float m_unk4C0;			// +0x4C0
	char m_pad4C4[0xC];		// +0x4C4
};

// FUNCTION: FLATOUT 0x00406410
// name: inferred - slot 11 of the vtables of all drivers, returns the member at +0x3A8
inline TrackSection *Player::GetSection()
{
	return m_trackPosition.m_section;
}

void FreeSharedPictures();	// 0x0044fce0

// name: inferred - what the race passes to every driver in each update, only a few members are known
struct RaceWorld
{
	~RaceWorld();			// 0x004ad4f0

	char m_pad0[0x1E120];	// +0x00000
	float m_unk1E120;		// +0x1E120, time since the last update, see 0x406cf0
	int m_unk1E124;			// +0x1E124
	int m_unk1E128;			// +0x1E128
};

enum
{
	MAX_TRACK_SECTIONS = 256	// name: inferred - the sections of DriverList end where its member +0x9C10 starts
};

// name: inferred - the global object with the pointers to all drivers, only these members are known
struct DriverList
{
	int GetCount() const { return m_end - m_first; }

	TrackSection *FindSection(const Vector3 &point, TrackSection *start, float distance);	// 0x00402bc0

	TrackSection *FindSectionNear(const Vector3 &point, TrackSection *start);	// 0x00402ce0

	// name: inferred - inlined in 0x402ce0, -1 is the last section
	TrackSection *GetSection(int index)
	{
		if (index < 0)
			index = m_numSections - 1;
		return &m_sections[index % m_numSections];
	}

	char m_pad0[0xC];		// +0x0000
	int m_numSections;		// +0x000C
	TrackSection m_sections[MAX_TRACK_SECTIONS];	// +0x0010
	float m_length;			// +0x9C10, of the whole track, see 0x4092d0
	float m_unk9C14;		// +0x9C14
	int m_unk9C18;			// +0x9C18
	Player **m_first;		// +0x9C1C
	Player **m_end;			// +0x9C20
};

extern float g_unk6B0EC8;	// 0x006b0ec8, 0x449c40 sets this one and the next four
extern float g_unk6B0ECC;	// 0x006b0ecc
extern float g_unk6B0ED0;	// 0x006b0ed0
extern float g_unk6B0ED4;	// 0x006b0ed4
extern float g_unk6B0ED8;	// 0x006b0ed8

extern DriverList *g_driverList;	// 0x006c5220

#endif
