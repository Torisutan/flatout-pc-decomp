// Choice of a driving direction for computer drivers.
// File name: inferred (0x40a2a0 constructs the object, 0x40a360..0x40aaf0 fill and compare its 32 slots).
#ifndef STEERING_H
#define STEERING_H

#include "VectorMath.h"

// name: inferred - limits a value in place, expanded in 0x40a360
inline void LimitTo(float &value, float low, float high)
{
	if (value > high)
		value = high;
	else if (value < low)
		value = low;
}

enum
{
	NUM_STEERING_SLOTS = 32		// name: inferred - loop count in 0x40a320, limit in 0x40aa90
};

// name: inferred - all arrays have one entry per slot
class AIDriver;

class Steering
{
public:
	Steering();
	void Clear();
	float Unk40aaf0(const AIDriver *driver, float low, float high, float side, float best, float width);	// 0x0040aaf0
	void Unk40a360(const AIDriver *driver);	// 0x0040a360
	void Unk40aef0(const AIDriver *driver);	// 0x0040aef0, contains inline assembly
	void Unk40a940(const AIDriver *driver, float side);	// 0x0040a940
	// name: inferred - expanded in 0x407030, all but the slots
	void Reset()
	{
		m_unk3D0 = 0.0f;
		m_unk3D4 = 0;
		m_unk3CC = 0.0f;
		m_unk3D8 = 0.0f;
		m_unk3E0 = 0;
		m_unk3A0 = 0;
		m_unk3A4 = 0;
		m_unk398 = 0.0f;
		m_unk39C = 1.0f;
		m_unk3A8 = 0.0f;
		m_unk3AC = 0.0f;
		m_unk3DC = 0.0f;
	}
	int IsRangeFree(int first, int last, float distance);

	float m_distance[NUM_STEERING_SLOTS];	// +0x000
	float m_unk80[NUM_STEERING_SLOTS];		// +0x080
	float m_unk100[NUM_STEERING_SLOTS];		// +0x100
	float m_unk180[NUM_STEERING_SLOTS];		// +0x180
	float m_unk200[NUM_STEERING_SLOTS];		// +0x200
	float m_unk280[NUM_STEERING_SLOTS];		// +0x280
	float m_unk300[NUM_STEERING_SLOTS];		// +0x300
	float m_unk380;							// +0x380
	float m_unk384;							// +0x384
	float m_unk388;							// +0x388
	float m_unk38C;							// +0x38C
	float m_unk390;							// +0x390
	int m_unk394;							// +0x394
	float m_unk398;							// +0x398
	float m_unk39C;							// +0x39C
	int m_unk3A0;							// +0x3A0
	int m_unk3A4;							// +0x3A4
	float m_unk3A8;							// +0x3A8
	float m_unk3AC;							// +0x3AC
	Vector3 m_unk3B0;						// +0x3B0, direction for m_unk3A0, 0x408b80 follows it when it lies to the right
	Vector3 m_unk3BC;						// +0x3BC, direction for m_unk3A4, the same to the left
	float m_unk3C8;							// +0x3C8, a target is not farther away than this
	float m_unk3CC;							// +0x3CC
	float m_unk3D0;							// +0x3D0
	int m_unk3D4;							// +0x3D4
	float m_unk3D8;							// +0x3D8
	float m_unk3DC;							// +0x3DC
	int m_unk3E0;							// +0x3E0, -1 for a car to the left beside this one, 1 to the right
	float m_unk3E4;							// +0x3E4, side of the track that this car has
};

float SumSlots(const float *values, int slot, int radius);

#endif
