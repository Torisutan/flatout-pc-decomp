// File name: inferred (functions 0x433b00..0x433f7f in address order).
#include <stdlib.h>
#include "Car.h"
#include "FloatToInt.h"
#include "PackedVector.h"
#include "Replay.h"
#include "VectorTools.h"

int ControlTrack::s_firstBuffer;
int ControlTrack::s_maxFrames;
int ControlTrack::s_usedBuffers;
PointerList<CarState *> ControlTrack::s_buffers(8);

// FUNCTION: FLATOUT 0x00433b00
// name: inferred - ten frames per second for every buffer, adds the buffers that are missing
void AllocateReplayBuffers(int numControlBuffers, int controlSeconds, int numMotionBuffers, int motionSeconds)
{
	int i;
	int controlFrames = controlSeconds * 10;
	ControlTrack::s_maxFrames = controlFrames;
	ControlTrack::s_usedBuffers = 0;
	int motionFrames = motionSeconds * 10;
	MotionTrack::s_maxFrames = motionFrames;
	MotionTrack::s_usedBuffers = 0;
	for (i = ControlTrack::s_buffers.GetCount(); i < numControlBuffers; i++)
		ControlTrack::s_buffers.Add((CarState *)malloc(controlFrames * sizeof(CarState)));
	for (i = MotionTrack::s_buffers.GetCount(); i < numMotionBuffers; i++)
		MotionTrack::s_buffers.Add((MotionFrame *)malloc(motionFrames * sizeof(MotionFrame)));
}

// FUNCTION: FLATOUT 0x00433c90
// name: inferred - releases all buffers and empties both lists
void FreeReplayBuffers()
{
	FreeBuffers(ControlTrack::s_buffers, ControlTrack::s_firstBuffer);
	FreeBuffers(MotionTrack::s_buffers, MotionTrack::s_firstBuffer);
}

// FUNCTION: FLATOUT 0x00433d20
// name: inferred - takes the next free buffer when the track has none
void ControlTrack::Allocate()
{
	if (!m_frames && s_usedBuffers < s_buffers.GetCount())
	{
		m_frames = s_buffers[s_usedBuffers++];
		m_current = m_frames;
		m_maxFrames = s_maxFrames;
		m_numFrames = 0;
	}
}

// FUNCTION: FLATOUT 0x00433d70
// name: inferred - records the controls of the car every tenth of a second or gives it the recorded ones
void ControlTrack::Update(Car *car, int time)
{
	if (m_mode == RECORDER_OFF || time < 0)
		return;
	if (m_mode == RECORDER_RECORD)
	{
		if (!m_frames)
		{
			Allocate();
			m_current = m_frames;
			m_numFrames = 0;
		}
		int numFrames = m_numFrames;
		if (numFrames >= m_maxFrames)
			return;
		int lastTime = time - 100;
		CarState *frame = m_current;
		if (frame != m_frames)
			lastTime = frame[-1].m_time;
		if (time - lastTime < 100 && !car->m_unk1E34)
			return;
		car->WriteState(frame);
		frame->m_time = time;
		m_last = frame;
		m_current = frame + 1;
		m_numFrames = numFrames + 1;
		m_time = time;
	}
	else
	{
		if (!m_current)
		{
			m_current = m_frames;
			if (!m_current)
				return;
		}
		CarState *next = m_current + 1;
		while (next <= m_last && next->m_time <= time)
		{
			m_current = next;
			next++;
		}
		if (next > m_last)
			next = NULL;
		if (m_current->m_isInWorld)
		{
			car->Unk42c400(true);
			if (m_current->m_time == time)
				car->ReadState(m_current);
			else if (next)
			{
				const CarState *frame = m_current;
				float part = (float)(time - frame->m_time) / (next->m_time - frame->m_time);
				float steering = frame->m_steering * (1.0f / 127.0f);
				float throttle = UnpackUnit(frame->m_throttle);
				car->m_throttle = (UnpackUnit(next->m_throttle) - throttle) * part + throttle;
				float brake = UnpackUnit(frame->m_brake);
				car->SetBrake((UnpackUnit(next->m_brake) - brake) * part + brake);
				float value = UnpackUnit(frame->m_unk6);
				car->m_unk12B4 = (UnpackUnit(next->m_unk6) - value) * part + value;
				car->m_steering = (next->m_steering * (1.0f / 127.0f) - steering) * part + steering;
			}
			else
				m_current = NULL;
		}
		else
			car->Unk42c400(false);
	}
}
