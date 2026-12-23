// Recording and playback of a car: controls and movement, ten frames per second.
// File name: inferred (functions 0x433b00..0x434a29 share these buffers).
#ifndef REPLAY_H
#define REPLAY_H

#include <stdlib.h>
#include "Memory.h"

class Car;

#pragma pack(push, 1)
// name: inferred - controls of a car at one time, 0x433d70 reads and writes it with a step of 46 bytes
struct ControlFrame
{
	int m_time;				// +0x00
	unsigned char m_unk4;	// +0x04
	unsigned char m_unk5;	// +0x05
	unsigned char m_unk6;	// +0x06
	signed char m_unk7;		// +0x07
	char m_pad8[0x25];		// +0x08
	unsigned char m_flags;	// +0x2D
};

// name: inferred - movement of a car and its parts at one time, 0x433fd0 uses it with a step of 235 bytes
struct MotionFrame
{
	int m_time;				// +0x00
	char m_pad4[0xE7];		// +0x04
};
#pragma pack(pop)

// name: inferred - frames of one car, recorded (mode 1) or played back
class ControlTrack
{
public:
	void Allocate();	// 0x00433d20

	int m_maxFrames;			// +0x00
	int m_numFrames;			// +0x04
	ControlFrame *m_frames;		// +0x08
	ControlFrame *m_last;		// +0x0C
	ControlFrame *m_current;	// +0x10
	int m_time;					// +0x14
	int m_mode;					// +0x18

	static int s_firstBuffer;		// 0x006bff84
	static int s_maxFrames;			// 0x006bff88
	static int s_usedBuffers;		// 0x006bff8c
	static PointerArray s_buffers;	// 0x006c0208
};

// name: inferred - same for the movement
class MotionTrack
{
public:
	void Allocate();	// 0x00433f80

	int m_maxFrames;			// +0x00
	int m_numFrames;			// +0x04
	MotionFrame *m_frames;		// +0x08
	MotionFrame *m_last;		// +0x0C
	MotionFrame *m_current;		// +0x10
	int m_time;					// +0x14
	int m_mode;					// +0x18

	static int s_firstBuffer;		// 0x006bff90
	static int s_maxFrames;			// 0x006bff94
	static int s_usedBuffers;		// 0x006bff98
	static PointerArray s_buffers;	// 0x006c0214
};

void AllocateReplayBuffers(int numControlBuffers, int controlSeconds, int numMotionBuffers, int motionSeconds);	// 0x00433b00
void FreeReplayBuffers();	// 0x00433c90

#endif
