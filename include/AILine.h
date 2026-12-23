// Lines along the track that computer drivers use.
// File name: inferred (0x402320 creates the objects for the script tables AIBorderLineRight and AIBorderLineLeft).
#ifndef AILINE_H
#define AILINE_H

#include "Memory.h"
#include "VectorMath.h"

// name: inferred - a point of a line. 0x402320 allocates the points with their number in front of them, the compiler does so for elements with a destructor
struct AILinePoint : public Vector3
{
	~AILinePoint() {}
};

// name: string - "AIRaceLine", "AIBorderLineLeft" and "AIBorderLineRight" are the tables 0x402320 creates them from.
// Closed line, its last point is followed by the first
class AILine
{
public:
	// name: inferred - expanded three times in 0x402320
	explicit AILine(int numPoints)
	{
		m_numPoints = numPoints;
		m_points = new AILinePoint[numPoints];
		m_length = 0.0f;
	}
	// name: inferred - expanded three times in 0x401260
	~AILine() { delete[] m_points; }

	void UpdateLength();						// 0x0040b950
	Vector3 GetPointAt(float position) const;	// 0x0040b9f0

	float GetClosestPoint(const Vector3 &point, Vector3 &closest, float from, float to) const;	// 0x0040bd30

	// name: inferred - inlined in 0x40b950 and six times in 0x40b9f0
	const Vector3 &GetPoint(int index) const
	{
		if (index < 0)
			index += m_numPoints + 1;
		return m_points[index % m_numPoints];
	}

	// name: inferred - expanded three times in 0x402320
	void SetPoint(int index, const Vector3 &point) { m_points[index].Vector3::operator=(point); }

	AILinePoint *m_points;	// +0x0
	int m_numPoints;	// +0x4
	float m_length;		// +0x8
};

#endif
