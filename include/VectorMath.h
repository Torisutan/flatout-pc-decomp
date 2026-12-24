// Vectors, quaternions and 4x4 matrices.
// File name: inferred (functions 0x5010d0..0x5028e8 share these types).
#ifndef VECTORMATH_H
#define VECTORMATH_H

#include <math.h>

// name: inferred - two consecutive floats, read as a pair by 0x4d6400
struct Vector2
{
	Vector2() {}
	Vector2(float x_, float y_) : x(x_), y(y_) {}
	explicit Vector2(const float *v) : x(v[0]), y(v[1]) {}	// 0x46ec70 takes the address of the two values first
	Vector2(const Vector2 &v) : x(v.x), y(v.y) {}

	// name: inferred - copies the members one by one, expanded in 0x4e34a0, 0x4e39c0 and 0x4e6200
	void Set(const Vector2 &v)
	{
		x = v.x;
		y = v.y;
	}
	Vector2 &operator=(const Vector2 &v)
	{
		x = v.x;
		y = v.y;
		return *this;
	}
	Vector2 &operator+=(const Vector2 &v)
	{
		x += v.x;
		y += v.y;
		return *this;
	}

	Vector2 operator+(const Vector2 &v) const { return Vector2(x + v.x, y + v.y); }
	Vector2 operator-(const Vector2 &v) const { return Vector2(x - v.x, y - v.y); }
	Vector2 operator*(float f) const { return Vector2(x * f, y * f); }	// all three expanded in 0x484230
	float Dot(const Vector2 &v) const { return x * v.x + y * v.y; }		// expanded in 0x484430

	float x;	// +0x0
	float y;	// +0x4
};

// name: inferred - three consecutive floats, used everywhere as positions and directions
struct Vector3
{
	Vector3() {}
	Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	explicit Vector3(const float *v) : x(v[0]), y(v[1]), z(v[2]) {}
	Vector3(const Vector3 &v) : x(v.x), y(v.y), z(v.z) {}

	Vector3 &operator=(const Vector3 &v)
	{
		x = v.x;
		y = v.y;
		z = v.z;
		return *this;
	}
	Vector3 operator+(const Vector3 &v) const { return Vector3(x + v.x, y + v.y, z + v.z); }
	Vector3 operator-(const Vector3 &v) const { return Vector3(x - v.x, y - v.y, z - v.z); }
	Vector3 operator*(float f) const { return Vector3(x * f, y * f, z * f); }
	// name: inferred - inlined in 0x4288f0 and 0x417180, both store z first
	void Clear() { x = y = z = 0.0f; }
	// name: inferred - expanded in 0x4b26d0, which subtracts again right behind it
	void SetDifference(const Vector3 &a, const Vector3 &b) { x = a.x - b.x; y = a.y - b.y; z = a.z - b.z; }
	// name: inferred - a times f plus b, expanded in the Draw functions of the particle systems (0x46aa30, 0x46e680, 0x46f0c0, 0x4715b0, 0x479df0)
	void SetScaledSum(const Vector3 &a, float f, const Vector3 &b) { x = a.x * f + b.x; y = a.y * f + b.y; z = a.z * f + b.z; }
	// name: inferred - adds v times f in place, expanded twice each in 0x476e20 and 0x4767a0; += with a product leaves a temporary there
	void AddScaled(const Vector3 &v, float f) { x += f * v.x; y += f * v.y; z += f * v.z; }
	Vector3 &operator+=(const Vector3 &v) { x += v.x; y += v.y; z += v.z; return *this; }
	Vector3 &operator-=(const Vector3 &v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
	Vector3 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }	// expanded in 0x4d1400
	float Dot(const Vector3 &v) const { return x * v.x + y * v.y + z * v.z; }

	float LengthSquared() const { return Dot(*this); }
	float Length() const { return sqrtf(Dot(*this)); }

	float x;	// +0x0
	float y;	// +0x4
	float z;	// +0x8
};

// name: inferred - four floats, local copies are 16-byte aligned (stack frames of 0x4d6530 and 0x4d6770)
__declspec(align(16))
struct Vector4
{
	Vector4() {}
	Vector4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
	Vector4(const Vector4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
	Vector4 &operator=(const Vector4 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }	// expanded four times in 0x4efaf0

	// name: inferred - expanded in 0x4efbf0 and 0x4f3320
	void Set(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
	void Clear() { x = y = z = w = 0.0f; }	// name: inferred - expanded five times in 0x4b8a10

	float x;	// +0x0
	float y;	// +0x4
	float z;	// +0x8
	float w;	// +0xC
};

// name: inferred - the scalar part is the last float, see 0x501bf0
struct Quaternion
{
	float x;	// +0x0
	float y;	// +0x4
	float z;	// +0x8
	float w;	// +0xC
};

// name: inferred - row vectors, translation in the last row; local copies are 16-byte aligned (stack frame of 0x502250)
__declspec(align(16))
struct Matrix
{
	// name: sdk - operator of D3DXMATRIX in d3dx9math.h, expanded in 0x4f1a00, the only function known to use it
	float &operator()(unsigned int row, unsigned int column) { return m[row][column]; }

	void SetIdentity()	// no standalone copy found, expanded in 0x466d30
	{
		m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
		m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
		m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
		m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
	}
	void Reset()	// expanded in 0x465040, the unit matrix too, but the ones are stored after the zeros
	{
		m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
		m[1][0] = 0.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
		m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][3] = 0.0f;
		m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f;
		m[0][0] = 1.0f; m[1][1] = 1.0f; m[2][2] = 1.0f; m[3][3] = 1.0f;
	}
	void SetPosition(const Vector3 &v)	// expanded in 0x466d30 and 0x467260
	{
		m[3][0] = v.x;
		m[3][1] = v.y;
		m[3][2] = v.z;
	}
	// name: inferred - called in 0x44ad00, 0x465320 and 0x4ca150
	// INSTANCE: FLATOUT 0x00413f80 ?Set@Matrix@@QAEXABU1@@Z
	void Set(const Matrix &source) { *this = source; }
	void SetFromQuaternion(const Quaternion &q);
	void SetInverse(const Matrix &source);
	void SetProduct(const Matrix &a, const Matrix &b);	// 0x00502470
	void SetRelative(const Matrix &a, const Matrix &b);	// 0x00502250, name: inferred - a times the inverse of b
	void SetFullProduct(const Matrix &a, const Matrix &b);	// 0x00502320, name: inferred - with the last column too
	Matrix &operator*=(const Matrix &m);	// 0x00501cd0
	// name: inferred - an axis of the other matrix and the distance of its position along this axis
	void SetInverseColumn(int column, const Matrix &source)
	{
		m[0][column] = source.m[column][0];
		m[1][column] = source.m[column][1];
		m[2][column] = source.m[column][2];
		m[3][column] = -(source.m[column][0] * source.m[3][0] + source.m[column][1] * source.m[3][1] + source.m[column][2] * source.m[3][2]);
	}
	// name: inferred - of a matrix that turns and moves
	void SetLastColumn()
	{
		m[0][3] = 0.0f;
		m[1][3] = 0.0f;
		m[2][3] = 0.0f;
		m[3][3] = 1.0f;
	}
	void Orthonormalize();
	void SetRotationX(float angle);
	void SetRotationY(float angle);
	void SetFromAxisAngle(const Vector3 &axis, float angle);
	void SetFromAngles(float x, float y, float z);
	void SetRotationProduct(const Matrix &a, const Matrix &b);	// 0x00502580
	void GetRotation(Quaternion &q) const;

	float m[4][4];	// +0x00
};

extern int g_nextAxis[3];	// 0x00695ec0, name: inferred - the axis behind each one, see Matrix::GetRotation

bool IsPointInTriangle(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &point);	// 0x005010d0
void GetPlaneSpace(const Vector3 &normal, Vector3 &p, Vector3 &q);	// 0x00502830

#endif
