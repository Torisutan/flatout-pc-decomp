// File name: inferred, see PackedVector.h.
#include <math.h>
#include "PackedVector.h"

// FUNCTION: FLATOUT 0x00416ee0
// name: inferred - counterpart of Unpack
void PackedDirection::Pack(const Vector3 &direction)
{
	float x = direction.x;
	float y = direction.y;
	float z = direction.z;
	if (x < 0.0f)
	{
		SET_BITS(m_bytes, 0, 1, 1)
		x = -x;
	}
	else
	{
		SET_BITS(m_bytes, 0, 1, 0)
	}
	if (y < 0.0f)
	{
		SET_BITS(m_bytes, 1, 1, 1)
		y = -y;
	}
	else
	{
		SET_BITS(m_bytes, 1, 1, 0)
	}
	if (z < 0.0f)
	{
		SET_BITS(m_bytes, 2, 1, 1)
		z = -z;
	}
	else
	{
		SET_BITS(m_bytes, 2, 1, 0)
	}
	float scale = 2046.0f / (x + y + z);
	unsigned int packedX = (unsigned int)(x * scale);
	unsigned int packedY = (unsigned int)(y * scale);
	if (packedY >= 1024)
	{
		packedX = 2047 - packedX;
		packedY = 2047 - packedY;
	}
	SET_BITS(m_bytes, 3, 11, packedX)
	SET_BITS(m_bytes, 14, 10, packedY)
}

// FUNCTION: FLATOUT 0x00417060
// name: inferred - unpacks the direction, its length is 1
void PackedDirection::Unpack(Vector3 &direction) const
{
	unsigned int packed = (((((m_bytes[0] << 8) | m_bytes[1]) << 8) | m_bytes[2]) << 8) | m_bytes[3];
	unsigned int x = (packed >> 18) & 0x7FF;
	unsigned int y = ((m_bytes[1] << 8) | m_bytes[2]) & 0x3FF;
	if (x + y >= 2047)
	{
		x = 2047 - x;
		y = 2047 - y;
	}
	float fy = (float)y;
	float fx = (float)x;
	float fz = 2046.0f - fx - fy;
	float scale = 1.0f / sqrtf(fx * fx + fy * fy + fz * fz);
	direction.x = fx * scale;
	direction.y = fy * scale;
	direction.z = (2046 - x - y) * scale;
	if (packed & 0x80000000)
		direction.x = -direction.x;
	if (packed & 0x40000000)
		direction.y = -direction.y;
	if (packed & 0x20000000)
		direction.z = -direction.z;
}
