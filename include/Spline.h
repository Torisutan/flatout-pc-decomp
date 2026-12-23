// A curve through points in the plane or in space.
// File name: inferred (functions 0x467ac0..0x467ef0, 0x4832c0..0x483b50, 0x486800 and 0x482b80..0x482be0 work on this class).
#ifndef SPLINE_H
#define SPLINE_H

#include "Array.h"
#include "FloatToInt.h"
#include "VectorMath.h"

// name: inferred - Catmull-Rom curve between b and c, a and d are the points beside them
template <class T> inline T CatmullRom(const T &a, const T &b, const T &c, const T &d, float t)
{
	float t2 = t * t;
	float t3 = t2 * t;
	return (a * -0.5f + b * 1.5f - c * 1.5f + d * 0.5f) * t3
		+ (a - b * 2.5f + c * 2.0f - d * 0.5f) * t2
		+ (a * -0.5f + c * 0.5f) * t
		+ b;
}

// name: inferred - curve through a list of points: the cameras 0x47f5f0, 0x482be0 and 0x480640, the menu camera 0x467b30. Catmull-Rom, the curve goes through every point. Incomplete: the use of the unknown members is open.
template <class T> class Spline
{
public:
	Spline()
	{
		m_segment = -1;
		m_unk34 = 5;
		m_hasPoint[0] = false;
		m_hasPoint[1] = false;
		m_hasPoint[2] = false;
		m_hasPoint[3] = false;
	}

	// INSTANCE: FLATOUT 0x00482b80 ?SetNumPoints@?$Spline@UVector2@@@@QAEXH@Z
	// INSTANCE: FLATOUT 0x00467ac0 ?SetNumPoints@?$Spline@UVector3@@@@QAEXH@Z
	void SetNumPoints(int count);
	// INSTANCE: FLATOUT 0x00482be0 ?SetNumTangents@?$Spline@UVector2@@@@QAEXH@Z
	void SetNumTangents(int count);
	void SetPoint(int index, const T &point)
	{
		m_points[index] = point;
		m_segment = -1;
	}

	// name: inferred - a position runs from 0 at the first point to 1 at the last one, a segment lies between two points
	// INSTANCE: FLATOUT 0x00467b30 ?GetPoint@?$Spline@UVector3@@@@QAE?AUVector3@@M@Z
	T GetPoint(float position);
	// INSTANCE: FLATOUT 0x00467db0 ?SetPosition@?$Spline@UVector3@@@@QAEMM@Z
	float SetPosition(float position);
	// INSTANCE: FLATOUT 0x00467e20 ?GetSegment@?$Spline@UVector3@@@@QAEHM@Z
	int GetSegment(float position);
	// INSTANCE: FLATOUT 0x00467e90 ?GetSegmentStart@?$Spline@UVector3@@@@QAEMI@Z
	float GetSegmentStart(unsigned int segment);
	// INSTANCE: FLATOUT 0x00467ef0 ?SetSegment@?$Spline@UVector3@@@@QAEXH@Z
	void SetSegment(int segment);
	// INSTANCE: FLATOUT 0x004832c0 ?GetPosition@?$Spline@UVector3@@@@QAEMIM@Z
	float GetPosition(unsigned int segment, float time);

	// name: inferred - lengths along the curve, each segment is measured in short straight steps
	// INSTANCE: FLATOUT 0x00483320 ?GetLength@?$Spline@UVector3@@@@QAEMMH@Z
	float GetLength(float position, int steps);
	// INSTANCE: FLATOUT 0x00483b50 ?FindLength@?$Spline@UVector3@@@@QAEMMH@Z
	float FindLength(float length, int steps);
	// INSTANCE: FLATOUT 0x00486800 ?UpdateLengths@?$Spline@UVector3@@@@QAEXH@Z
	void UpdateLengths(int steps);

	// name: inferred - point of the current segment, expanded in 0x467b30, 0x483320, 0x483b50 and 0x486800; a missing neighbour at the end of the curve is mirrored
	T Interpolate(float t)
	{
		if (!m_hasPoint[2])
			return m_control[1];
		if (!m_hasPoint[0])
			m_control[0] = m_control[1] * 2.0f - m_control[2];
		if (!m_hasPoint[3])
			m_control[3] = m_control[2] * 2.0f - m_control[1];
		return CatmullRom(m_control[0], m_control[1], m_control[2], m_control[3], t);
	}

	Array<T> m_points;		// +0x00
	Array<T> m_unkC;		// +0x0C
	Array<float> m_lengths;	// +0x18, from the first point to each point
	int m_unk24;			// +0x24
	int m_unk28;			// +0x28
	int m_segment;			// +0x2C, the one in m_control, -1 after each change of the points
	int m_unk30;			// +0x30
	int m_unk34;			// +0x34
	bool m_hasPoint[4];		// +0x38
	T m_control[4];			// +0x3C, the point before the segment, both ends and the point after it
};

template <class T> void Spline<T>::SetNumPoints(int count)
{
	m_points.Resize(count);
	m_segment = -1;
}

template <class T> void Spline<T>::SetNumTangents(int count)
{
	m_unkC.Resize(count);
	m_segment = -1;
}

template <class T> int Spline<T>::GetSegment(float position)
{
	return FloatToInt((m_points.GetCount() - 1) * position);
}

template <class T> float Spline<T>::GetSegmentStart(unsigned int segment)
{
	unsigned int last = m_points.GetCount() - 1;
	if (segment >= last)
		return 1.0f;
	if (segment == 0)
		return 0.0f;
	return (float)segment / (float)last;
}

template <class T> void Spline<T>::SetSegment(int segment)
{
	int count = m_points.GetCount();
	int next = segment + 1;
	if (next >= count)
		next = -1;
	if (segment == m_segment)
		return;
	m_segment = segment;
	int previous = segment - 1;
	if (previous < 0)
		previous = -1;
	int afterNext = segment + 2;
	if (afterNext >= count)
		afterNext = -1;
	m_hasPoint[0] = false;
	m_hasPoint[1] = false;
	m_hasPoint[2] = false;
	m_hasPoint[3] = false;
	if (previous != -1)
	{
		m_control[0] = m_points[previous];
		m_hasPoint[0] = true;
	}
	m_control[1] = m_points[segment];
	m_hasPoint[1] = true;
	if (next != -1)
	{
		m_control[2] = m_points[next];
		m_hasPoint[2] = true;
		if (afterNext != -1)
		{
			m_control[3] = m_points[afterNext];
			m_hasPoint[3] = true;
		}
	}
}

template <class T> float Spline<T>::SetPosition(float position)
{
	int segment = GetSegment(position);
	SetSegment(segment);
	float start = GetSegmentStart(segment);
	if (segment + 1 >= (int)m_points.GetCount())
		return 0.0f;
	return (position - start) / (GetSegmentStart(segment + 1) - start);
}

template <class T> T Spline<T>::GetPoint(float position)
{
	if (position > 1.0f)
		position = 1.0f;
	return Interpolate(SetPosition(position));
}

template <class T> float Spline<T>::GetPosition(unsigned int segment, float time)
{
	unsigned int last = m_points.GetCount() - 1;
	if (segment == last)
		return 1.0f;
	return 1.0f / last * (segment + time);
}

template <class T> float Spline<T>::GetLength(float position, int steps)
{
	if (position < 0.0f)
		return 0.0f;
	unsigned int segment = GetSegment(position);
	if (segment >= m_lengths.GetCount() - 1)
		return m_lengths[segment];
	float end = SetPosition(position);
	float step = 1.0f / (steps - 1.0f);
	float length = m_lengths[segment];
	T previous = Interpolate(0.0f);
	for (int i = 1; i < steps; i++)
	{
		float t = i * step;
		if (t > end)
		{
			T point = Interpolate(end);
			return length + (point - previous).Length();
		}
		T point = Interpolate(t);
		length += (point - previous).Length();
		previous = point;
	}
	return length;
}

template <class T> float Spline<T>::FindLength(float length, int steps)
{
	if (length <= 0.0f)
		return 0.0f;
	unsigned int segment = 0;
	for (unsigned int i = 1; i < m_lengths.GetCount(); i++)
	{
		if (m_lengths[i] > length)
			break;
		segment++;
	}
	if (segment == m_lengths.GetCount() - 1)
		return 1.0f;
	SetSegment(segment);
	float step = 1.0f / (steps - 1);
	float size = 1.0f / (m_lengths.GetCount() - 1) * step;
	T previous = Interpolate(0.0f);
	float start = GetSegmentStart(segment);
	float current = m_lengths[segment];
	for (int i = 1; i < steps; i++)
	{
		float position = i * size + start;
		T point = Interpolate(i * step);
		float distance = (point - previous).Length();
		current += distance;
		if (length - current < 0.0f)
			return position - size + (length - (current - distance)) / distance * size;
		previous = point;
	}
	return GetSegmentStart(segment + 1);
}

template <class T> void Spline<T>::UpdateLengths(int steps)
{
	m_lengths.Resize(m_points.GetCount());
	float step = 1.0f / (steps - 1.0f);
	float length = 0.0f;
	for (unsigned int i = 0; i < m_points.GetCount(); i++)
	{
		m_lengths[i] = length;
		SetSegment(i);
		T previous = Interpolate(0.0f);
		for (int j = 1; j < steps; j++)
		{
			T point = Interpolate(j * step);
			length += (point - previous).Length();
			previous = point;
		}
	}
}

#endif
