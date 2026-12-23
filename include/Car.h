// The car. Only the members proven so far; the rest is open.
// File name: inferred (class name from the script table "Car").
#ifndef CAR_H
#define CAR_H

#include "Drivetrain.h"
#include "Player.h"

// name: inferred - what a wheel stands on, 0x4092d0 takes the largest values of the four wheels
struct WheelSurface
{
	char m_pad0[0x30];				// +0x00
	float m_unk30;					// +0x30, grip for braking
	char m_pad34[4];				// +0x34
	float m_unk38;					// +0x38, grip in curves
	char m_pad3C[4];				// +0x3C
	float m_unk40;					// +0x40, multiplied by the speed
};

// name: inferred - one of the four entries that 0x41c1d0 constructs with 0x434a30 at Car+0x5D0
struct CarWheel
{
	char m_pad0[0x170];				// +0x000
	int m_unk170;					// +0x170, 0x407ff0 and 0x408160 look for an entry where it is set
	char m_pad174[0x10];			// +0x174
	WheelSurface *m_surface;		// +0x184
	char m_pad188[0x58];			// +0x188
};

// name: inferred - position and speed of the car, 0x4039e0 and 0x408eb0 use it through one pointer
struct CarBody
{
	// name: inferred - speed along the third row of the matrix, inlined in 0x4039e0, 0x4042c0 and 0x4047c0
	float GetForwardSpeed() const
	{
		return m_speed.x * m_matrix.m[2][0] + m_speed.y * m_matrix.m[2][1] + m_speed.z * m_matrix.m[2][2];
	}

	Matrix m_matrix;				// +0x000
	char m_pad40[0x84];				// +0x040
	Vector3 m_unkC4;				// +0x0C4, half of the size along the rows of the matrix, see 0x4099a0
	char m_padD0[0x40];				// +0x0D0
	Vector3 m_speed;				// +0x110
	char m_pad11C[4];				// +0x11C
	Vector3 m_unk120;				// +0x120, turning speed, see 0x408eb0
	char m_pad12C[4];				// +0x12C
};

// name: community - nya-common-fo1 "Car", re-checked: the constructor 0x41c1d0 builds CarPerformance at +0x350
class Car
{
public:
	// name: inferred - inlined in 0x406cf0
	void SetThrottle(float throttle, float value)
	{
		m_throttle = throttle;
		m_unk12B4 = value;
	}
	// name: inferred - inlined twice in 0x406cf0
	void SetBrake(float brake)
	{
		if (m_unk12A4)
			m_brake = 1.0f;
		else
			m_brake = brake;
	}

	void Unk418120(int a, int timeStep);	// 0x00418120

	int m_unk0[10];					// +0x0000, counters, 0x41d6a0 clears them and 0x41b9d0 counts them up
	char m_pad28[0x128];			// +0x0028
	CarBody m_body;					// +0x0150
	char m_pad280[0xD0];			// +0x0280
	CarPerformance m_performance;	// +0x0350
	char m_pad5C4[0xC];				// +0x05C4
	CarWheel m_wheels[4];			// +0x05D0
	char m_padD50[0x54C];			// +0x0D50
	float m_unk129C;				// +0x129C
	char m_pad12A0[4];				// +0x12A0
	bool m_unk12A4;					// +0x12A4, full brake
	float m_throttle;				// +0x12A8
	float m_brake;					// +0x12AC
	int m_unk12B0;					// +0x12B0
	float m_unk12B4;				// +0x12B4
	float m_steering;				// +0x12B8
	char m_pad12BC[0x14];			// +0x12BC
	Vector3 m_previousSpeed;		// +0x12D0, m_body.m_speed before the update
	char m_pad12DC[0xC24];			// +0x12DC
	int m_unk1F00;					// +0x1F00
	char m_pad1F04[0x1824];			// +0x1F04
	Player *m_player;				// +0x3728
	char m_pad372C[0x38];			// +0x372C
	int m_unk3764;					// +0x3764, a computer driver does nothing when it is 2
	char m_pad3768[0x28];			// +0x3768
	int m_unk3790;					// +0x3790
	int m_unk3794;					// +0x3794, time since m_unk3790 was set
	int m_unk3798;					// +0x3798
	int m_unk379C;					// +0x379C, time since m_unk3798 was set
	float m_unk37A0;					// +0x37A0, a copy of the setting at +0x38
	char m_pad37A4[0x18];			// +0x37A4
	int m_unk37BC;					// +0x37BC, first argument of 0x418120
	int m_timeStep;					// +0x37C0, in ms
	float m_timeStepSeconds;		// +0x37C4
	int m_unk37C8;					// +0x37C8, first argument of 0x418120
	char m_pad37CC[0x1808];			// +0x37CC
	int m_unk4FD4;					// +0x4FD4
	int m_unk4FD8;					// +0x4FD8, m_unk4FD4 before the update
};

// name: inferred - the object the physics passes to the callback 0x41b9d0
struct CarContactObject
{
	char m_pad0[0x174];				// +0x000
	unsigned int m_unk174;			// +0x174, selects the counter of the car
};

void CountCarContact(const CarContactObject *object, Car *car);

#endif
