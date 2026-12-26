// File name: inferred (functions 0x433b00..0x434a29 in address order).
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
int MotionTrack::s_firstBuffer;
int MotionTrack::s_maxFrames;
int MotionTrack::s_usedBuffers;
PointerList<MotionFrame *> MotionTrack::s_buffers(8);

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
		CarState *frame = m_current;
		if (frame->m_isInWorld)
		{
			car->Unk42c400(true);
			if (frame->m_time == time)
				car->ReadState(frame);
			else if (next)
			{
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

// FUNCTION: FLATOUT 0x00433f80
// name: inferred - takes the next free buffer when the track has none
void MotionTrack::Allocate()
{
	if (!m_frames && s_usedBuffers < s_buffers.GetCount())
	{
		m_frames = s_buffers[s_usedBuffers++];
		m_current = m_frames;
		m_maxFrames = s_maxFrames;
		m_numFrames = 0;
	}
}

// FUNCTION: FLATOUT 0x00433fd0
// name: inferred - records the bodies of the driver every tenth of a second or puts them where they were recorded
void MotionTrack::Update(Ragdoll *ragdoll, int time)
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
		if (!ragdoll->m_isSimulated || m_numFrames >= m_maxFrames)
			return;
		int lastTime = time - 100;
		MotionFrame *frame = m_current;
		if (frame != m_frames)
			lastTime = frame[-1].m_time;
		if (time - lastTime < 100)
			return;
		int numBodies = ragdoll->m_numBodies;
		RigidBody *body = ragdoll->m_bodies;
		for (int i = 0; i < numBodies; i++, body++)
		{
			unsigned char *bytes = frame->m_rotations[i];
			Vector3 axis(body->m_rotation.x, body->m_rotation.y, body->m_rotation.z);
			float length = axis.Length();
			axis *= 1.0f / length;
			((PackedDirection *)bytes)->Pack(axis);
			SET_BITS(bytes, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_rotation.w, -1.0f, 1.0f) * 65535.0f, 65535.0f))
			SET_BITS(frame->m_positions[i], 0, 17, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_matrix.m[3][0], -500.0f, 500.0f) * 131071.0f, 131071.0f))
			SET_BITS(frame->m_positions[i], 17, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_matrix.m[3][1], -50.0f, 150.0f) * 16383.0f, 16383.0f))
			SET_BITS(frame->m_positions[i], 31, 17, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_matrix.m[3][2], -500.0f, 500.0f) * 131071.0f, 131071.0f))
			SET_BITS(frame->m_speeds[i], 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_speed.x, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(frame->m_speeds[i], 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_speed.y, -100.0f, 100.0f) * 4095.0f, 4095.0f))
			SET_BITS(frame->m_speeds[i], 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_speed.z, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(frame->m_angularSpeeds[i], 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_unk120.x, -20.0f, 20.0f) * 16383.0f, 16383.0f))
			SET_BITS(frame->m_angularSpeeds[i], 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_unk120.y, -20.0f, 20.0f) * 4095.0f, 4095.0f))
			SET_BITS(frame->m_angularSpeeds[i], 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(body->m_unk120.z, -20.0f, 20.0f) * 16383.0f, 16383.0f))
		}
		m_current->m_time = time;
		m_last = m_current;
		m_current++;
		m_time = time;
		m_numFrames++;
	}
	else
	{
		if (!m_current)
		{
			m_current = m_frames;
			if (!m_current)
				return;
		}
		MotionFrame *next = m_current + 1;
		while (next <= m_last && next->m_time <= time)
		{
			m_current = next;
			next++;
		}
		if (next > m_last)
			next = NULL;
		MotionFrame *frame = m_current;
		if (frame->m_time == time)
		{
			int numBodies = ragdoll->m_numBodies;
			RigidBody *body = ragdoll->m_bodies;
			for (int i = 0; i < numBodies; i++, body++)
			{
				Quaternion rotation;
				Vector3 axis;
				((const PackedDirection *)frame->m_rotations[i])->Unpack(axis);
				float w = BitsToUnit<16>(GetBits<24, 16>(frame->m_rotations[i]));
				w = w * 2.0f - 1.0f;
				float scale = sqrtf(1.0f - w * w);
				rotation.x = axis.x * scale;
				rotation.y = axis.y * scale;
				rotation.z = axis.z * scale;
				rotation.w = w;
				body->SetRotation(rotation);
				Vector3 position;
				position.z = BitsToUnit<17>(GetBits<31, 17>(frame->m_positions[i]));
				position.y = BitsToUnit<14>(GetBits<17, 14>(frame->m_positions[i]));
				position.x = BitsToUnit<17>(GetBits<0, 17>(frame->m_positions[i]));
				position.x = UnitToRange(position.x, -500.0f, 500.0f);
				position.y = UnitToRange(position.y, -50.0f, 150.0f);
				position.z = UnitToRange(position.z, -500.0f, 500.0f);
				body->SetPosition(position);
				Vector3 speed;
				speed.z = BitsToUnit<14>(GetBits<26, 14>(frame->m_speeds[i]));
				speed.y = BitsToUnit<12>(GetBits<14, 12>(frame->m_speeds[i]));
				speed.x = BitsToUnit<14>(GetBits<0, 14>(frame->m_speeds[i]));
				speed.x = UnitToRange(speed.x, -100.0f, 100.0f);
				speed.y = UnitToRange(speed.y, -100.0f, 100.0f);
				speed.z = UnitToRange(speed.z, -100.0f, 100.0f);
				body->m_speed = speed;
				Vector3 angularSpeed;
				angularSpeed.z = BitsToUnit<14>(GetBits<26, 14>(frame->m_angularSpeeds[i]));
				angularSpeed.y = BitsToUnit<12>(GetBits<14, 12>(frame->m_angularSpeeds[i]));
				angularSpeed.x = BitsToUnit<14>(GetBits<0, 14>(frame->m_angularSpeeds[i]));
				angularSpeed.x = UnitToRange(angularSpeed.x, -20.0f, 20.0f);
				angularSpeed.y = UnitToRange(angularSpeed.y, -20.0f, 20.0f);
				angularSpeed.z = UnitToRange(angularSpeed.z, -20.0f, 20.0f);
				body->m_unk120 = angularSpeed;
			}
		}
		else if (!next)
			m_current = NULL;
	}
}
