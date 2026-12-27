// The record of the bodies of the driver.
// File name: inferred. A file of its own by its switch: 0x433fd0 loads the next value only behind the stores of the bytes in front of it, as code
// without /Oa does; 0x433b00 in Replay.cpp needs /Oa.
#include <stdlib.h>
#include "Car.h"
#include "FloatToInt.h"
#include "PackedVector.h"
#include "Replay.h"
#include "VectorTools.h"

int MotionTrack::s_firstBuffer;
int MotionTrack::s_maxFrames;
int MotionTrack::s_usedBuffers;
PointerList<MotionFrame *> MotionTrack::s_buffers(8);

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
		MotionFrame *last = m_current;
		last->m_time = time;
		m_last = last;
		m_current = last + 1;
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
				float w;
				GET_BITS(w, frame->m_rotations[i], 24, 16)
				w = w * 2.0f - 1.0f;
				float scale = sqrtf(1.0f - w * w);
				rotation.x = axis.x * scale;
				rotation.y = axis.y * scale;
				rotation.z = axis.z * scale;
				rotation.w = w;
				body->SetRotation(rotation);
				Vector3 position;
				GET_BITS(position.z, frame->m_positions[i], 31, 17)
				GET_BITS(position.y, frame->m_positions[i], 17, 14)
				GET_BITS(position.x, frame->m_positions[i], 0, 17)
				position.x = UnitToRange(position.x, -500.0f, 500.0f);
				position.y = UnitToRange(position.y, -50.0f, 150.0f);
				position.z = UnitToRange(position.z, -500.0f, 500.0f);
				body->SetPosition(position);
				Vector3 speed;
				GET_BITS(speed.z, frame->m_speeds[i], 26, 14)
				GET_BITS(speed.y, frame->m_speeds[i], 14, 12)
				GET_BITS(speed.x, frame->m_speeds[i], 0, 14)
				speed.x = UnitToRange(speed.x, -100.0f, 100.0f);
				speed.y = UnitToRange(speed.y, -100.0f, 100.0f);
				speed.z = UnitToRange(speed.z, -100.0f, 100.0f);
				body->m_speed = speed;
				Vector3 angularSpeed;
				GET_BITS(angularSpeed.z, frame->m_angularSpeeds[i], 26, 14)
				GET_BITS(angularSpeed.y, frame->m_angularSpeeds[i], 14, 12)
				GET_BITS(angularSpeed.x, frame->m_angularSpeeds[i], 0, 14)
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
