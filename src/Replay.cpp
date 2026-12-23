// File name: inferred (functions 0x433b00..0x434a29 in address order).
#include <stdlib.h>
#include "Replay.h"

int ControlTrack::s_firstBuffer;
int ControlTrack::s_maxFrames;
int ControlTrack::s_usedBuffers;
PointerArray ControlTrack::s_buffers(8);
int MotionTrack::s_firstBuffer;
int MotionTrack::s_maxFrames;
int MotionTrack::s_usedBuffers;
PointerArray MotionTrack::s_buffers(8);

// FUNCTION: FLATOUT 0x00433b00
// name: inferred - ten frames per second for every buffer, adds the buffers that are missing
void AllocateReplayBuffers(int numControlBuffers, int controlSeconds, int numMotionBuffers, int motionSeconds)
{
	int i;
	int controlFrames = controlSeconds * 10;
	int motionFrames = motionSeconds * 10;
	ControlTrack::s_maxFrames = controlFrames;
	ControlTrack::s_usedBuffers = 0;
	MotionTrack::s_maxFrames = motionFrames;
	MotionTrack::s_usedBuffers = 0;
	for (i = ControlTrack::s_buffers.GetCount(); i < numControlBuffers; i++)
		ControlTrack::s_buffers.Add(malloc(controlFrames * sizeof(ControlFrame)));
	for (i = MotionTrack::s_buffers.GetCount(); i < numMotionBuffers; i++)
		MotionTrack::s_buffers.Add(malloc(motionFrames * sizeof(MotionFrame)));
}

// FUNCTION: FLATOUT 0x00433c90
// name: inferred - releases all buffers and empties both lists
void FreeReplayBuffers()
{
	int count = ControlTrack::s_buffers.GetCount();
	int i;
	for (i = ControlTrack::s_firstBuffer; i < count; i++)
		free(ControlTrack::s_buffers[i]);
	ControlTrack::s_buffers.Clear();
	count = MotionTrack::s_buffers.GetCount();
	for (i = MotionTrack::s_firstBuffer; i < count; i++)
		free(MotionTrack::s_buffers[i]);
	MotionTrack::s_buffers.Clear();
}

// FUNCTION: FLATOUT 0x00433d20
// name: inferred - takes the next free buffer when the track has none
void ControlTrack::Allocate()
{
	if (!m_frames && s_usedBuffers < s_buffers.GetCount())
	{
		m_frames = (ControlFrame *)s_buffers[s_usedBuffers++];
		m_current = m_frames;
		m_maxFrames = s_maxFrames;
		m_numFrames = 0;
	}
}

// FUNCTION: FLATOUT 0x00433f80
// name: inferred - takes the next free buffer when the track has none
void MotionTrack::Allocate()
{
	if (!m_frames && s_usedBuffers < s_buffers.GetCount())
	{
		m_frames = (MotionFrame *)s_buffers[s_usedBuffers++];
		m_current = m_frames;
		m_maxFrames = s_maxFrames;
		m_numFrames = 0;
	}
}
