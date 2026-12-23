// A driver in the race, human or computer.
// File name: inferred (Car+0x3728 points to it).
#ifndef PLAYER_H
#define PLAYER_H

#include "Array.h"
#include "GameString.h"
#include "Material.h"
#include "Memory.h"
#include "Track.h"
#include "VectorMath.h"

class Camera;
class Car;
class CarMessageBuffer;
class LoadingScreen;
struct RaceWorld;
struct CollisionContact;
class SessionPlayer;
struct CarMessage;
struct CarInputMessage;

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

class Controller;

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
	virtual void Unk14(RaceWorld *world, int b);	// 0x00448c90
	virtual void Unk18(RaceWorld *world, int b);	// 0x00448f60
	virtual void Unk1C(RaceWorld *world, int b);	// 0x00448f60
	virtual void Unk20(RaceWorld *world, int b);	// 0x00448f60
	virtual void Unk24(RaceWorld *world);	// 0x00448f70
	virtual void Unk28();		// 0x00448ff0
	virtual TrackSection *GetSection();	// 0x00406410
	virtual void Unk30();		// 0x0044fe70
	virtual int Unk34(int a);	// 0x00449280
	virtual void Unk38(int a) {}
	virtual void Unk3C() {}
	virtual int Unk40() { return 0; }
	virtual void Unk44(const CarMessage *message) {}
	virtual void Unk48(const CarInputMessage *message) {}
	virtual bool Unk4C() { return false; }
	virtual bool Unk50() { return true; }
	virtual void Unk54() {}

	int GetNumCameras() const { return m_cameras.GetCount(); }	// name: inferred - expanded in 0x484860
	void Load(LoadingScreen *screen, bool a);	// 0x004479a0
	void Free();				// 0x00447b20
	void Unk4478a0();			// 0x004478a0
	void Unk449c40();			// 0x00449c40
	void AddNitro(float amount);	// 0x00448f90
	void UpdateNoise();			// 0x0044a5f0
	void LoadPictures();		// 0x0044f730
	void FreePictures();		// 0x0044fae0
	void Unk44fef0();			// 0x0044fef0
	void UpdateCar(float time);	// 0x0044a0b0, name: inferred - gives steering, throttle and brake to the car
	void Unk447ba0();			// 0x00447ba0
	void Unk447f30();			// 0x00447f30
	void Unk448050();			// 0x00448050
	void Unk450260();			// 0x00450260
	void Unk4505b0();			// 0x004505b0
	void DrawArrow();			// 0x00450b20
	void DrawGauges();			// 0x00450ef0

	PointerList<Camera *> m_cameras;	// +0x010, 0x4872a0 loads them from "camera.ini"
	float m_unk1C;			// +0x01C, distance along the track, 0x4092d0 subtracts it from the one of a section
	Material *m_unk20;		// +0x020
	Material *m_unk24;		// +0x024
	Material m_unk30;		// +0x030
	Material m_unkD0;		// +0x0D0
	Material m_unk170;		// +0x170
	Material m_unk210;		// +0x210
	Controller *m_unk2B0;	// +0x2B0, the race asks it for the buttons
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
	float m_smashNitro;		// +0x2D8, name: inferred - nitro for all smashes so far
	float m_smashNitroChange;	// +0x2DC, since the last update
	int m_unk2E0;			// +0x2E0, three quarters of all things that can be smashed
	int m_unk2E4;			// +0x2E4
	int m_unk2E8;			// +0x2E8
	float m_unk2EC[5];		// +0x2EC, parts of m_unk2E0: a tenth, a fifth, half and two times all of it
	int m_unk300;			// +0x300
	int m_unk304;			// +0x304, 0x450ef0 draws the light of the nitro while it is set
	int m_unk308;			// +0x308
	char m_pad30C[4];		// +0x30C
	float m_unk310;			// +0x310
	float m_unk314;			// +0x314, 0 to 1, fills the bar of the gauges in a race
	int m_unk318;			// +0x318
	int m_unk31C;			// +0x31C
	int m_unk320;			// +0x320
	int m_index;			// +0x324, selects the equipment list
	int m_unk328;			// +0x328
	int m_unk32C;			// +0x32C
	int m_unk330;			// +0x330
	int m_unk334;			// +0x334
	int m_unk338;			// +0x338
	int m_unk33C;			// +0x33C
	int m_unk340;			// +0x340, time since m_unk33C was set
	int m_unk344;			// +0x344, time that the car has not moved in a derby
	int m_unk348;			// +0x348
	int m_unk34C;			// +0x34C
	int m_unk350;			// +0x350
	int m_unk354;			// +0x354, first and last section of the way back to the track
	int m_unk358;			// +0x358
	int m_unk35C;			// +0x35C, a picture with a text moves into the screen while it goes from 0 to 1000
	Vector3 m_unk360;		// +0x360, 0x4505b0 shows the distance to it
	unsigned int m_unk36C;	// +0x36C, looks like a color
	int m_unk370;			// +0x370
	int m_unk374;			// +0x374
	int m_unk378;			// +0x378
	float m_unk37C;			// +0x37C, 0 to 1, fills the bar of the gauges in a stunt event
	int m_unk380;			// +0x380, how long the button 8 is held in a stunt event, for m_unk37C
	int m_unk384;			// +0x384, set while it is held
	int m_unk388;			// +0x388, set when it was let go
	WideString m_name;		// +0x38C
	TrackPosition m_trackPosition;	// +0x3A8
	int m_unk3B8;			// +0x3B8
	float m_unk3BC;			// +0x3BC, left and right end of the car across the track, see 0x40a940
	float m_unk3C0;			// +0x3C0
	float m_unk3C4;			// +0x3C4
	float m_unk3C8;			// +0x3C8
	float m_unk3CC;			// +0x3CC, distance from the start of the section
	float m_unk3D0;			// +0x3D0, distance from the start of the track, the same as m_unk1C
	int m_unk3D4;			// +0x3D4
	int m_unk3D8;			// +0x3D8
	float m_unk3DC;			// +0x3DC
	char m_pad3E0[8];		// +0x3E0
	float m_unk3E8;			// +0x3E8, distance from the last checkpoint
	DriverMotion m_motion;	// +0x3EC
	int m_unk444;			// +0x444, number of checkpoints, see 0x448050
	int m_unk448;			// +0x448, number of laps
	int m_unk44C;			// +0x44C, the car was near the next checkpoint in the last update
	float m_unk450;			// +0x450, distance from its plane then
	int m_steerLeft;		// +0x454, name: inferred - these six are keys, 0x449cf0 moves the values at +0x488 with them
	int m_steerRight;		// +0x458
	int m_throttleKey;		// +0x45C
	int m_brakeKey;			// +0x460
	int m_unk464;			// +0x464, key for m_unk494
	int m_unk468;			// +0x468, key for m_unk498
	int m_shift;			// +0x46C, name: inferred - gears to shift up or down without automatic transmission
	int m_unk470;			// +0x470
	int m_digitalSteering;	// +0x474, name: inferred - set when keys do it
	int m_digitalThrottle;	// +0x478
	int m_digitalBrake;		// +0x47C
	float m_analogSteering;	// +0x480
	float m_unk484;			// +0x484
	float m_steering;		// +0x488, name: inferred - -1 to 1, goes to Car::m_steering
	float m_throttle;		// +0x48C
	float m_brake;			// +0x490
	float m_unk494;			// +0x494
	float m_unk498;			// +0x498
	float m_digitalAmount;	// +0x49C, name: inferred - largest m_steering since the keys were pressed
	int m_unk4A0;			// +0x4A0, bit 0 full brake, bit 1 neutral gear, see 0x406cf0
	float m_unk4A4;			// +0x4A4, time until the next higher gear is allowed
	float m_unk4A8;			// +0x4A8, time until the next lower gear is allowed
	int m_unk4AC;			// +0x4AC
	SessionPlayer *m_sessionPlayer;	// +0x4B0, name: inferred - 0x43efc0 stores the player of the session here
	CarMessageBuffer *m_carMessage;	// +0x4B4, name: inferred - only for a player on this machine
	float m_unk4B8;			// +0x4B8
	int m_unk4BC;			// +0x4BC, SessionPlayer::m_connection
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
struct SpriteVertex;
void PlaceNeedle(SpriteVertex *vertices, float start, float range, float value, float halfWidth, float length, float tail);	// 0x0044fdc0

// name: inferred - what the race passes to every driver in each update, only a few members are known
struct RaceWorld
{
	RaceWorld();			// 0x004ad3a0
	~RaceWorld();			// 0x004ad4f0
	void Step(float time);	// 0x004b3e20
	void Unk4ad580(int a);	// 0x004ad580
	void Unk4ad810();		// 0x004ad810
	// name: inferred - expanded in 0x44c570
	void SetTimeStep(int milliseconds)
	{
		m_unk1E128 = milliseconds;
		m_unk1E120 = milliseconds * 0.001f;
		m_unk1E124 = 1.0f / m_unk1E120;
	}

	float m_unk0[4][4];		// +0x00000, a matrix, see TrackObjects::m_unk60
	char m_pad40[0xE0D4];	// +0x00040
	int m_unkE114;			// +0x0E114
	void *m_unkE118;		// +0x0E118
	char m_padE11C[0x10004];	// +0x0E11C
	float m_unk1E120;		// +0x1E120, time since the last update, see 0x406cf0
	float m_unk1E124;		// +0x1E124, 1 / m_unk1E120
	int m_unk1E128;			// +0x1E128, the same time in milliseconds
	int m_unk1E12C[6];		// +0x1E12C
	void (*m_collisionCallback)(const CollisionContact *contact);	// +0x1E144, name: inferred - 0x451ba0 stores 0x40d930 here
	float m_unk1E148;		// +0x1E148
};

// name: string - "DigitalCenteringSpeed", "DigitalSteeringMaxSpeed" and "DigitalSteeringMinSpeed" of "Control" in the settings
extern float g_digitalCenteringSpeed;	// 0x006bee18
extern float g_digitalSteeringMaxSpeed;	// 0x006bee1c
extern float g_digitalSteeringMinSpeed;	// 0x006bee20

extern float g_unk6B0EC8;	// 0x006b0ec8, 0x449c40 sets this one and the next four
extern float g_unk6B0ECC;	// 0x006b0ecc
extern float g_unk6B0ED0;	// 0x006b0ed0
extern float g_unk6B0ED4;	// 0x006b0ed4
extern float g_unk6B0ED8;	// 0x006b0ed8

#include "DriverList.h"

#endif
