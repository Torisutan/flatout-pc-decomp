// Choice of a driving direction for computer drivers.
// File name: inferred (0x40a2a0 constructs the object, 0x40a360..0x40aaf0 fill and compare its 32 slots).
#ifndef STEERING_H
#define STEERING_H

enum
{
	NUM_STEERING_SLOTS = 32		// name: inferred - loop count in 0x40a320, limit in 0x40aa90
};

// name: inferred - all arrays have one entry per slot
class Steering
{
public:
	Steering();
	void Clear();
	int IsRangeFree(int first, int last, float distance);

	float m_distance[NUM_STEERING_SLOTS];	// +0x000
	float m_unk80[NUM_STEERING_SLOTS];		// +0x080
	float m_unk100[NUM_STEERING_SLOTS];		// +0x100
	float m_unk180[NUM_STEERING_SLOTS];		// +0x180
	float m_unk200[NUM_STEERING_SLOTS];		// +0x200
	float m_unk280[NUM_STEERING_SLOTS];		// +0x280
	float m_unk300[NUM_STEERING_SLOTS];		// +0x300
	int m_unk380;							// +0x380
	int m_unk384;							// +0x384
	int m_unk388;							// +0x388
	int m_unk38C;							// +0x38C
	int m_unk390;							// +0x390
	int m_unk394;							// +0x394
	int m_unk398;							// +0x398
	float m_unk39C;							// +0x39C
	int m_unk3A0;							// +0x3A0
	int m_unk3A4;							// +0x3A4
	int m_unk3A8;							// +0x3A8
	int m_unk3AC;							// +0x3AC
	int m_unk3B0[7];						// +0x3B0
	int m_unk3CC;							// +0x3CC
	int m_unk3D0;							// +0x3D0
	int m_unk3D4;							// +0x3D4
	int m_unk3D8;							// +0x3D8
	int m_unk3DC;							// +0x3DC
	int m_unk3E0;							// +0x3E0
};

float SumSlots(const float *values, int slot, int radius);

#endif
