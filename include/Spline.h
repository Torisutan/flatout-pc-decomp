// A curve through points in the plane or in space.
// File name: inferred (functions 0x467ac0..0x467db0 and 0x482b80..0x482be0 work on this class).
#ifndef SPLINE_H
#define SPLINE_H

#include "Array.h"
#include "VectorMath.h"

// name: inferred - curve through a list of points: the cameras 0x47f5f0, 0x482be0 and 0x480640, the menu camera 0x467b30. Incomplete: the use of the unknown members is open.
template <class T> class Spline
{
public:
	Spline() : m_unk2C(-1), m_unk34(5), m_unk38(false), m_unk39(false), m_unk3A(false), m_unk3B(false) {}

	// INSTANCE: FLATOUT 0x00482b80 ?SetNumPoints@?$Spline@UVector2@@@@QAEXH@Z
	// INSTANCE: FLATOUT 0x00467ac0 ?SetNumPoints@?$Spline@UVector3@@@@QAEXH@Z
	void SetNumPoints(int count);
	// INSTANCE: FLATOUT 0x00482be0 ?SetNumTangents@?$Spline@UVector2@@@@QAEXH@Z
	void SetNumTangents(int count);
	void SetPoint(int index, const T &point)
	{
		m_points[index] = point;
		m_unk2C = -1;
	}
	void UpdateLengths(int steps);	// 0x00486800
	// INSTANCE: FLATOUT 0x00467b30 ?GetPoint@?$Spline@UVector3@@@@QAE?AUVector3@@M@Z
	T GetPoint(float position);

	Array<T> m_points;		// +0x00
	Array<T> m_unkC;		// +0x0C
	Array<float> m_unk18;	// +0x18
	int m_unk24;			// +0x24
	int m_unk28;			// +0x28
	int m_unk2C;			// +0x2C, -1 after each change of the points
	int m_unk30;			// +0x30
	int m_unk34;			// +0x34
	bool m_unk38;			// +0x38
	bool m_unk39;			// +0x39
	bool m_unk3A;			// +0x3A
	bool m_unk3B;			// +0x3B
	T m_unk3C[4];			// +0x3C
};

template <class T> void Spline<T>::SetNumPoints(int count)
{
	m_points.Resize(count);
	m_unk2C = -1;
}

template <class T> void Spline<T>::SetNumTangents(int count)
{
	m_unkC.Resize(count);
	m_unk2C = -1;
}

#endif
