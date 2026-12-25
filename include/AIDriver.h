// Computer driver.
// File name: inferred (class with vtable 0x65d428, constructed by 0x406420).
#ifndef AIDRIVER_H
#define AIDRIVER_H

#include "Player.h"
#include "Steering.h"
#include "VectorMath.h"
#include "VectorTools.h"

class AIDriver;

// name: inferred - all three are expanded four times in 0x408830
inline float Minimum(float a, float b) { return a < b ? a : b; }
inline float Maximum(float a, float b) { return a > b ? a : b; }
inline float Clamp(float value, float low, float high)
{
	return Minimum(Maximum(value, low), high);
}

// name: inferred - expanded four times in 0x405930
inline int MinimumInt(int a, int b) { return a > b ? b : a; }
inline int MaximumInt(int a, int b) { return a < b ? b : a; }
inline int ClampInt(int value, int low, int high)
{
	value = MaximumInt(value, low);
	return MinimumInt(value, high);
}

// name: inferred - approximation of a square root on the bits of the float, expanded in 0x4092d0
inline float FastSqrt(float value)
{
	int bits = *(int *)&value;
	bits -= 0x3F800000;
	bits = 0x3F800000 - (int)(bits * -0.5f);
	return *(float *)&bits;
}

// name: inferred - nine entries, 0x406390 takes the difference of the position of the first one and the position of the driver
struct AIManoeuvrePoint
{
	Vector3 m_position;		// +0x00
	Player *m_driver;		// +0x0C, 0x405930 sets it to a driver in this part of the 3 x 3 grid around the car
};

// name: inferred - part of the driver at +0x6D4 that holds the current manoeuvre, 0x403750 sets the defaults
class AIManoeuvre
{
public:
	AIManoeuvre() { m_unk54.Clear(); }
	void Init(AIDriver *driver);	// 0x00403750
	void Start(int state);			// 0x004037b0
	void SetState(int state)
	{
		if (state != m_state)
		{
			Start(state);
			m_state = state;
		}
	}
	void SetSide(float side)
	{
		m_unk40 = 1;
		m_unk48 = side;
		m_unk44 = side;
	}
	void FollowTrack();				// 0x00403940
	void SteerToSide();				// 0x00404bb0
	void Update(int time);			// 0x00403830
	int UpdateFollow();				// 0x00405930
	Player *FindDriverAhead();		// 0x00405c10
	void Unk405400();				// 0x00405400
	void UpdateTarget();			// 0x00405f10
	void UpdateState6();			// 0x00406030
	// name: inferred - moves the side 0.005 at most, inlined at the end of 0x4042c0, 0x4047c0, 0x404c30 and 0x404f30
	void FollowSide()
	{
		float change = m_unk44 - m_unk48;
		if (change > 0.005f)
			change = 0.005f;
		else if (change < -0.005f)
			change = -0.005f;
		m_unk48 += change;
	}
	TrackSection *Unk403b60(float distance, float *width, float *t);	// 0x00403b60
	void UpdateState1();			// 0x004039e0
	void UpdateState2();			// 0x004042c0
	void UpdateState3();			// 0x004047c0
	void UpdateState4();			// 0x00404f30
	void UpdateState5();			// 0x00404c30
	void UpdateState7();			// 0x00406190
	void UpdateState8();			// 0x00406390
	Player *FindDriver(float distance);	// 0x00405d10
	Player *GetRandomDriver();		// 0x00405e80
	void FollowDriver();			// 0x00405fd0
	void Unk406200();				// 0x00406200

	Vector3 m_unk0;			// +0x00, 0x403b60 puts the left border of the free way here
	Vector3 m_unkC;			// +0x0C, and the right one
	AIDriver *m_driver;		// +0x18
	int m_state;			// +0x1C, 1 to 8, 0x4037b0 starts it
	int m_unk20;			// +0x20
	int m_unk24;			// +0x24
	int m_unk28;			// +0x28
	int m_unk2C;			// +0x2C
	float m_unk30;			// +0x30
	float m_unk34;			// +0x34
	float m_unk38;			// +0x38
	float m_unk3C;			// +0x3C
	int m_unk40;			// +0x40
	float m_unk44;			// +0x44
	float m_unk48;			// +0x48
	int m_unk4C;			// +0x4C
	Player *m_unk50;		// +0x50, the driver to follow
	Vector3 m_unk54;		// +0x54
	AIManoeuvrePoint m_unk60[9];	// +0x60
	int m_unkF0[4];			// +0xF0
};

// name: inferred - one of the three profiles of a driver, m_unk66C selects one. The members have the names of the entries in the list "Profile" of "aiprof%i.ini"
struct AIDriverEntry
{
	int m_carNumber;		// +0x00, name: string - "CarNum"
	int m_skin;				// +0x04, name: string
	int m_characterType;	// +0x08, name: string
	int m_characterSkin;	// +0x0C, name: string - "CharacterSkinId"
	float m_aggression;		// +0x10, name: string
	float m_bumpAggression;	// +0x14, name: string, how probable it is that state 5 begins, see 0x4042c0
	float m_blockAggression;	// +0x18, name: string, the same for state 4
	float m_overtakeAggression;	// +0x1C, name: string
	float m_throttleLimit;	// +0x20, name: string, 0 to 1, between the two values of HandicapSettings::m_throttleMax
	float m_unk24[3];		// +0x24, "HandicapRacing", "HandicapOffTrack" and "HandicapAirborne", how much of the handicap is used ahead of the player
	float m_unk30[3];		// +0x30, "CatchUpRacing", "CatchUpOffTrack" and "CatchUpAirborne", the same behind the player
	float m_lookAheadMin;	// +0x3C, name: string, how far the target is ahead when the car stands
	float m_lookAheadMax;	// +0x40, name: string
	float m_lookAheadModifier;	// +0x44, name: string, added for every metre per second
	float m_underSteerRange;	// +0x48, name: string
	float m_overSteerRange;	// +0x4C, name: string
	float m_spinOutRange;	// +0x50, name: string
	float m_neutralSlide;	// +0x54, name: string
	float m_neutralBrakeTime;	// +0x58, name: string, how many seconds 0x4092d0 looks ahead
	float m_minBrakeTime;	// +0x5C, name: string
	float m_maxBrakeTime;	// +0x60, name: string
	float m_slideFrictionScale;	// +0x64, name: string
	float m_brakeFrictionScale;	// +0x68, name: string
	float m_frictionAdjust;	// +0x6C, name: string
	int m_unk70[2];			// +0x70
};

// name: inferred - 0x406f20 and 0x407a80 clear all of it
struct AIBehaviour
{
	void Clear()
	{
		m_unk0 = 0;
		m_unk4 = 0.0f;
		m_unk8 = 0.0f;
		m_unkC = 0.0f;
		m_unk10 = 0.0f;
		m_unk14 = 0.0f;
		m_unk18 = 0.0f;
		m_unk1C = 0.0f;
		m_unk20 = 0.0f;
		for (int i = 0; i < 8; i++)
			m_unk24[i] = 0.0f;
		m_unk44 = 0;
	}

	int m_unk0;				// +0x00
	float m_unk4;			// +0x04, -1 to 1
	float m_unk8;			// +0x08, 0 to 1
	float m_unkC;			// +0x0C, 0 to 1
	float m_unk10;			// +0x10, 0 to 1
	float m_unk14;			// +0x14, follows the mean of the values at +0x24
	float m_unk18;			// +0x18, follows the value at +0x08
	float m_unk1C;			// +0x1C, follows the value at +0x0C
	float m_unk20;			// +0x20, follows the value at +0x10
	float m_unk24[8];		// +0x24, last values of +0x04
	int m_unk44;			// +0x44, next entry of these
};

// name: inferred - computer driver, 0x43efc0 creates it for the cars without a human player
// VTABLE: FLATOUT 0x0065d428
class AIDriver : public Player
{
public:
	AIDriver(int index, int a, int b);
	virtual ~AIDriver() {}
	virtual void Unk4(float time);		// 0x00406cf0
	virtual void Unk10(int a, int timeStep);	// 0x00406c00
	virtual void Unk14(int a, int b);	// 0x00406c20
	virtual void Unk18(int a, int b);	// 0x00406c40
	virtual void Unk1C(PhysicsWorld *world, int b);	// 0x00406c70
	virtual void Unk20(PhysicsWorld *world, int b);	// 0x00406ca0
	virtual void Unk28();				// 0x00406cd0
	virtual int Unk34(int a);			// 0x00407030
	virtual void Unk38(RaceLoop *loop);			// 0x00406f20

	void SetMode(int mode)
	{
		if (mode != m_mode)
		{
			switch (m_mode)
			{
			case 0:
				StartDriving();
				break;
			case 4:
				StartWaiting();
				break;
			case 5:
				m_manoeuvre.m_unk40 = 0;
				break;
			}
			switch (mode)
			{
			case 0:
				ResetBehaviour();
				break;
			case 5:
				StartTurn();
				break;
			case 6:
				m_unk688 = 0;
				break;
			}
			m_mode = mode;
			m_modeTime = 0;
		}
	}
	// name: inferred - steers from the direction of the car to the given one, expanded in 0x408450 and 0x408b80
	void SteerTo(const Vector3 &direction)
	{
		Vector3 side;
		SetCross(side, m_motion.m_unkC, direction);
		m_behaviour.m_unk4 = side.Length() * 3.0f;
		if (side.y < 0.0f)
			m_behaviour.m_unk4 = -m_behaviour.m_unk4;
	}
	// name: inferred - direction to the target without height, expanded in 0x408450 and 0x408b80
	Vector3 GetTargetDirection() const
	{
		Vector3 direction(m_unk4D8.x - m_motion.m_position.x, 0.0f, m_unk4D8.z - m_motion.m_position.z);
		direction *= 1.0f / sqrtf(direction.x * direction.x + direction.z * direction.z);
		return direction;
	}
	void Update(int time);				// 0x00407980
	void UpdateMode0();					// 0x00407be0
	void UpdateMode2();					// 0x00407e00
	void UpdateMode3();					// 0x00407ff0
	void UpdateMode4();					// 0x00408160
	void UpdateMode5();					// 0x00408450
	void UpdateMode6();					// 0x00408760
	void Unk408830();					// 0x00408830
	void Unk408b80();					// 0x00408b80
	void Unk408eb0();					// 0x00408eb0
	void Unk4092d0();					// 0x004092d0
	void Unk4099a0();					// 0x004099a0
	void Unk409750();					// 0x00409750
	void ResetBehaviour();				// 0x00407a80
	void StartDriving();				// 0x00407d80
	void StartWaiting();				// 0x00408310
	void StartTurn();					// 0x00408360
	int IsStuck(int time);
	void LoadParameters();				// 0x00406530

	bool m_unk4D0;				// +0x4D0
	TrackSection *m_unk4D4;		// +0x4D4
	Vector3 m_unk4D8;			// +0x4D8
	Vector3 m_stuckPosition;	// +0x4E4
	int m_stuckTime;			// +0x4F0
	int m_unk4F4;				// +0x4F4
	float m_unk4F8;				// +0x4F8
	TrackSection *m_unk4FC;		// +0x4FC
	AIDriverEntry m_unk500[3];	// +0x500
	int m_unk668;				// +0x668
	int m_unk66C;				// +0x66C
	int m_unk670;				// +0x670
	int m_unk674;				// +0x674, 1 for the event type 1
	float m_unk678;				// +0x678
	float m_unk67C;				// +0x67C
	int m_mode;					// +0x680, 0 to 7, 0x407980 calls the update of each
	int m_modeTime;				// +0x684
	int m_unk688;				// +0x688
	AIBehaviour m_behaviour;	// +0x68C
	AIManoeuvre m_manoeuvre;	// +0x6D4
	Steering m_steering;		// +0x7D4
};
// INSTANCE: FLATOUT 0x00406500 ??_GAIDriver@@UAEPAXI@Z

#endif
