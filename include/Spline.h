// A curve through points in the plane or in space.
// File name: inferred (functions 0x467ac0..0x467ef0, 0x4832c0..0x483b50, 0x486800 and 0x482b80..0x482be0 work on this class).
#ifndef SPLINE_H
#define SPLINE_H

#include "Array.h"
#include "Curve.h"
#include "FloatToInt.h"
#include "VectorMath.h"

// name: inferred - expanded at the end of 0x482fa0
inline float ClampToUnit(float value)
{
	if (value > 1.0f)
		return 1.0f;
	if (value < 0.0f)
		return 0.0f;
	return value;
}

// name: inferred - the same curve for a place given as t
// evidence: 0x00482560 and 0x004826a0 expand it, there is no copy of its own that is called
__forceinline float CatmullRom(float a, float b, float c, float d, float t)
{
	CurveTime time;
	time.m_time = t;
	time.m_square = t * t;
	time.m_cube = time.m_square * t;
	return CatmullRom(a, b, c, d, time);
}

// The exe multiplies the halves for x, y and z in this order before the first sum. As arguments of the constructor they come from z to x
// evidence: expanded for two floats in 0x00484230 and for three in 0x00467b30, there is no copy of its own that is called
__forceinline Vector2 CatmullRom(const Vector2 &a, const Vector2 &b, const Vector2 &c, const Vector2 &d, float t)
{
	CurveTime time;
	time.m_time = t;
	time.m_square = t * t;
	time.m_cube = time.m_square * t;
	float x = CatmullRom(a.x, b.x, c.x, d.x, time);
	float y = CatmullRom(a.y, b.y, c.y, d.y, time);
	return Vector2(x, y);
}

// evidence: 0x00467b30 and 0x00481cc0 expand it, there is no copy of its own that is called
__forceinline Vector3 CatmullRom(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &d, float t)
{
	CurveTime time;
	time.m_time = t;
	time.m_square = t * t;
	time.m_cube = time.m_square * t;
	float x = CatmullRom(a.x, b.x, c.x, d.x, time);
	float y = CatmullRom(a.y, b.y, c.y, d.y, time);
	float z = CatmullRom(a.z, b.z, c.z, d.z, time);
	return Vector3(x, y, z);
}

// name: inferred - with the result as a parameter: 0x481430 stores each coordinate as soon as it is known, the form above stores them at the end
// evidence: 0x00481430 and 0x00486800 expand it, there is no copy of its own that is called
__forceinline void CatmullRom(Vector3 &result, const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &d, float t)
{
	CurveTime time;
	time.m_time = t;
	time.m_square = t * t;
	time.m_cube = time.m_square * t;
	float x = CatmullRom(a.x, b.x, c.x, d.x, time);
	float y = CatmullRom(a.y, b.y, c.y, d.y, time);
	float z = CatmullRom(a.z, b.z, c.z, d.z, time);
	result.x = x;
	result.y = y;
	result.z = z;
}

// name: inferred - expanded in 0x483320, 0x483b50 and 0x486800, the length of a difference vector takes the products in another order there
inline float GetDistance(const Vector3 &a, const Vector3 &b)
{
	float x = b.x - a.x;
	float y = b.y - a.y;
	float z = b.z - a.z;
	return sqrtf(x * x + y * y + z * z);
}

// name: inferred - the four points that a piece of a curve needs: the one before it, both ends and the one after it. Retail assigns it by a call
// of its own (0x480b70, for Vector3), and 0x482560 has one of floats as a local
template <class T> struct SplineSegment
{
	// name: inferred - all four expanded in 0x481430, 0x481cc0 and 0x482560
	void SetBefore(const T &value)
	{
		m_before = value;
		m_hasBefore = true;
	}
	void SetStart(const T &value)
	{
		m_start = value;
		m_hasStart = true;
	}
	void SetEnd(const T &value)
	{
		m_end = value;
		m_hasEnd = true;
	}
	void SetAfter(const T &value)
	{
		m_after = value;
		m_hasAfter = true;
	}

	void Clear()
	{
		m_hasBefore = false;
		m_hasStart = false;
		m_hasEnd = false;
		m_hasAfter = false;
	}

	// name: inferred - point of the piece; a missing neighbour at the end of the curve is mirrored. As a sum: 0x467b30 and 0x484230 add the point to itself
	// evidence: 0x00467b30 and 0x00481cc0 expand it, there is no copy of its own that is called
	__forceinline T Interpolate(float t)
	{
		if (!m_hasEnd)
			return m_start;
		if (!m_hasBefore)
			m_before = m_start + m_start - m_end;
		if (!m_hasAfter)
			m_after = m_end + m_end - m_start;
		return CatmullRom(m_before, m_start, m_end, m_after, t);
	}

	// evidence: 0x00481430 and 0x00486800 expand it, there is no copy of its own that is called
	__forceinline void Interpolate(T &result, float t)
	{
		if (!m_hasEnd)
		{
			result = m_start;
			return;
		}
		if (!m_hasBefore)
			m_before = m_start + m_start - m_end;
		if (!m_hasAfter)
			m_after = m_end + m_end - m_start;
		CatmullRom(result, m_before, m_start, m_end, m_after, t);
	}

	bool m_hasBefore;	// +0x00
	bool m_hasStart;	// +0x01
	bool m_hasEnd;		// +0x02
	bool m_hasAfter;	// +0x03
	T m_before;			// +0x04
	T m_start;			// for Vector3 +0x10
	T m_end;			// for Vector3 +0x1C
	T m_after;			// for Vector3 +0x28
};

// name: inferred - curve through a list of points: the cameras 0x47f5f0, 0x482be0 and 0x480640, the menu camera 0x467b30. Catmull-Rom, the curve goes through every point.
// INSTANCE: FLATOUT 0x00480640 ??4?$Spline@UVector2@@@@QAEAAV0@ABV0@@Z
// INSTANCE: FLATOUT 0x004809b0 ??4?$Spline@UVector3@@@@QAEAAV0@ABV0@@Z
// INSTANCE: FLATOUT 0x00480b70 ??4?$SplineSegment@UVector3@@@@QAEAAU0@ABU0@@Z
template <class T> class Spline
{
public:
	Spline()
	{
		m_segment = -1;
		m_numSearches = 5;
		m_control.Clear();
	}

	// INSTANCE: FLATOUT 0x00482b80 ?SetNumPoints@?$Spline@UVector2@@@@QAEXH@Z
	// INSTANCE: FLATOUT 0x00467ac0 ?SetNumPoints@?$Spline@UVector3@@@@QAEXH@Z
	void SetNumPoints(int count);
	// INSTANCE: FLATOUT 0x00482be0 ?SetNumSamples@?$Spline@UVector2@@@@QAEXH@Z
	void SetNumSamples(int count);
	void SetPoint(int index, const T &point)
	{
		m_points[index] = point;
		m_segment = -1;
	}

	// name: inferred - a position runs from 0 at the first point to 1 at the last one, a segment lies between two points
	// INSTANCE: FLATOUT 0x00467b30 ?GetPoint@?$Spline@UVector3@@@@QAE?AUVector3@@M@Z
	T GetPoint(float position);
	// INSTANCE: FLATOUT 0x00467db0 ?SetPosition@?$Spline@UVector3@@@@QAEMM@Z
	// INSTANCE: FLATOUT 0x00484530 ?SetPosition@?$Spline@UVector2@@@@QAEMM@Z
	float SetPosition(float position);
	// INSTANCE: FLATOUT 0x00467e20 ?GetSegment@?$Spline@UVector3@@@@QAEHM@Z
	// INSTANCE: FLATOUT 0x00483210 ?GetSegment@?$Spline@UVector2@@@@QAEHM@Z
	int GetSegment(float position);
	// INSTANCE: FLATOUT 0x00467e90 ?GetSegmentStart@?$Spline@UVector3@@@@QAEMI@Z
	// INSTANCE: FLATOUT 0x00483270 ?GetSegmentStart@?$Spline@UVector2@@@@QAEMI@Z
	float GetSegmentStart(unsigned int segment);
	// INSTANCE: FLATOUT 0x00467ef0 ?SetSegment@?$Spline@UVector3@@@@QAEXH@Z
	// INSTANCE: FLATOUT 0x004845d0 ?SetSegment@?$Spline@UVector2@@@@QAEXH@Z
	void SetSegment(int segment);
	// INSTANCE: FLATOUT 0x004832c0 ?GetPosition@?$Spline@UVector3@@@@QAEMIM@Z
	float GetPosition(unsigned int segment, float time);

	// name: inferred - position of the point of the curve that is nearest to a point, near an earlier position
	// INSTANCE: FLATOUT 0x00482fa0 ?FindNearest@?$Spline@UVector2@@@@QAEMABUVector2@@M@Z
	float FindNearest(const T &point, float position);
	// INSTANCE: FLATOUT 0x00484230 ?UpdateSamples@?$Spline@UVector2@@@@QAEXXZ
	void UpdateSamples();
	// INSTANCE: FLATOUT 0x00484430 ?FindNearestSample@?$Spline@UVector2@@@@QAEMABUVector2@@@Z
	float FindNearestSample(const T &point);

	// name: inferred - lengths along the curve, each segment is measured in short straight steps
	// INSTANCE: FLATOUT 0x00483320 ?GetLength@?$Spline@UVector3@@@@QAEMMH@Z
	float GetLength(float position, int steps);
	// INSTANCE: FLATOUT 0x00483b50 ?FindLength@?$Spline@UVector3@@@@QAEMMH@Z
	float FindLength(float length, int steps);
	// INSTANCE: FLATOUT 0x00486800 ?UpdateLengths@?$Spline@UVector3@@@@QAEXH@Z
	void UpdateLengths(int steps);

	Array<T> m_points;		// +0x00
	Array<T> m_samples;		// +0x0C, points between m_searchStart and m_searchEnd, only for FindNearest
	Array<float> m_lengths;	// +0x18, from the first point to each point
	float m_searchStart;	// +0x24
	float m_searchEnd;		// +0x28
	int m_segment;			// +0x2C, the one in m_control, -1 after each change of the points
	int m_nearestSample;	// +0x30
	int m_numSearches;		// +0x34, each one looks closer
	SplineSegment<T> m_control;	// +0x38
};

template <class T> void Spline<T>::SetNumPoints(int count)
{
	m_points.Resize(count);
	m_segment = -1;
}

template <class T> void Spline<T>::SetNumSamples(int count)
{
	m_samples.Resize(count);
	m_segment = -1;
}

template <class T> int Spline<T>::GetSegment(float position)
{
	return FloatToInt((m_points.GetCount() - 1) * position);
}

template <class T> float Spline<T>::GetSegmentStart(unsigned int segment)
{
	if (segment >= m_points.GetCount() - 1)
		return 1.0f;
	if (segment == 0)
		return 0.0f;
	return (float)segment / (m_points.GetCount() - 1);
}

template <class T> void Spline<T>::SetSegment(int segment)
{
	int count = m_points.GetCount();
	int next = segment + 1 < count ? segment + 1 : -1;
	if (segment == m_segment)
		return;
	m_segment = segment;
	int previous = segment - 1 >= 0 ? segment - 1 : -1;
	int afterNext = segment + 2 < count ? segment + 2 : -1;
	m_control.Clear();
	if (previous != -1)
	{
		m_control.m_before = m_points[previous];
		m_control.m_hasBefore = true;
	}
	m_control.m_start = m_points[segment];
	m_control.m_hasStart = true;
	if (next != -1)
	{
		m_control.m_end = m_points[next];
		m_control.m_hasEnd = true;
		if (afterNext != -1)
		{
			m_control.m_after = m_points[afterNext];
			m_control.m_hasAfter = true;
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
	return m_control.Interpolate(SetPosition(position));
}

template <class T> void Spline<T>::UpdateSamples()
{
	float step = (m_searchEnd - m_searchStart) / (m_samples.GetCount() - 1);
	float position = m_searchStart;
	for (unsigned int i = 0; i < m_samples.GetCount(); i++)
	{
		m_samples[i] = m_control.Interpolate(SetPosition(position));
		position += step;
	}
}

template <class T> float Spline<T>::FindNearestSample(const T &point)
{
	m_nearestSample = 0;
	float step = 1.0f / (m_samples.GetCount() - 1);
	float position = 0.0f;
	while (m_nearestSample < m_samples.GetCount() - 1)
	{
		T direction = m_samples[m_nearestSample + 1] - m_samples[m_nearestSample];
		T offset = point - m_samples[m_nearestSample];
		float length = direction.y * direction.y + direction.x * direction.x;
		if (length < 0.00001f)
			return position;
		float part = (offset.y * direction.y + offset.x * direction.x) / length;
		if (part > 1.0f)
		{
			position += step;
			m_nearestSample++;
		}
		else
		{
			if (part < 0.0f)
				return position;
			return position + part * step;
		}
	}
	return position;
}

template <class T> float Spline<T>::FindNearest(const T &point, float position)
{
	int count = m_points.GetCount();
	if (count == 1)
		return 0.0f;
	unsigned int segment = GetSegment(position) + 1;
	if (segment == count)
		segment--;
	int i = 0;
	m_searchStart = GetSegmentStart(segment - 1);
	m_searchEnd = GetSegmentStart(segment);
	float result = 0.0f;
	while (i < m_numSearches)
	{
		if (m_searchStart < 0.0f)
			m_searchStart = 0.0f;
		if (m_searchEnd > 1.0f)
			m_searchEnd = 1.0f;
		UpdateSamples();
		float part = FindNearestSample(point);
		float range = m_searchEnd - m_searchStart;
		result = range * part + m_searchStart;
		if (part > 1.0f)
		{
			segment++;
			int last = m_samples.GetCount() - 2;
			m_searchStart += (float)last / (m_samples.GetCount() - 1) * range;
			if (segment > m_samples.GetCount())
			{
				segment--;
				m_searchEnd = 1.0f;
				i++;
			}
			else
				m_searchEnd = GetSegmentStart(segment);
		}
		else if (part < 0.0f)
		{
			segment--;
			m_searchEnd = range / (m_samples.GetCount() - 1) + m_searchStart;
			m_searchStart = GetSegmentStart(segment);
		}
		else
		{
			float nearest = (float)m_nearestSample / (m_samples.GetCount() - 1) * range + m_searchStart;
			float size = range / (m_samples.GetCount() - 1) * 2.0f;
			m_searchStart = nearest - size;
			m_searchEnd = nearest + size;
			i++;
		}
	}
	return ClampToUnit(result);
}

template <class T> float Spline<T>::GetPosition(unsigned int segment, float time)
{
	unsigned int last = m_points.GetCount() - 1;
	if (segment == last)
		return 1.0f;
	float step = 1.0f / last;
	return segment * step + time * step;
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
	T previous;
	m_control.Interpolate(previous, 0.0f);
	for (int i = 1; i < steps; i++)
	{
		float t = i * step;
		if (t > end)
		{
			T point;
			m_control.Interpolate(point, end);
			return length + GetDistance(previous, point);
		}
		T point;
		m_control.Interpolate(point, t);
		length += GetDistance(previous, point);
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
	float part = 1.0f / (m_lengths.GetCount() - 1);
	float size = part * (1.0f / (steps - 1));
	float step = 1.0f / (steps - 1);
	T previous;
	m_control.Interpolate(previous, 0.0f);
	float start = GetSegmentStart(segment);
	float current = m_lengths[segment];
	for (int i = 1; i < steps; i++)
	{
		float position = i * size + start;
		T point;
		m_control.Interpolate(point, i * step);
		float distance = GetDistance(previous, point);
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
		T previous;
		m_control.Interpolate(previous, 0.0f);
		for (int j = 1; j < steps; j++)
		{
			T point;
			m_control.Interpolate(point, j * step);
			length += GetDistance(previous, point);
			previous = point;
		}
	}
}

#endif
