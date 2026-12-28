// Vectors, quaternions and 4x4 matrices.
// File name: inferred (functions 0x5010d0..0x5028e8 share these types).
#ifndef VECTORMATH_H
#define VECTORMATH_H

#include <math.h>
#include <string.h>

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
	// evidence: the constructor of TreePicture 0x4cd6c0 has nothing in it, although the loader 0x4ca150 around it is not optimized and calls plain inline functions
	__forceinline Vector3() {}
	Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	explicit Vector3(const float *v) : x(v[0]), y(v[1]), z(v[2]) {}
	// name: inferred - all three the same, z is stored first. Expanded in 0x406420, where the vector of the manoeuvre is cleared before the next member is constructed
	explicit Vector3(float value) { x = y = z = value; }
	Vector3(const Vector3 &v) : x(v.x), y(v.y), z(v.z) {}

	// evidence: the loader 0x4ca150 is not optimized and calls plain inline functions, but this copy is expanded in it
	__forceinline Vector3 &operator=(const Vector3 &v)
	{
		x = v.x;
		y = v.y;
		z = v.z;
		return *this;
	}
	Vector3 operator+(const Vector3 &v) const { return Vector3(x + v.x, y + v.y, z + v.z); }
	Vector3 operator-(const Vector3 &v) const { return Vector3(x - v.x, y - v.y, z - v.z); }
	Vector3 operator*(float f) const { return Vector3(x * f, y * f, z * f); }
	// name: inferred - expanded in 0x42c530, which reads z and y first and x last, as arguments
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
	// name: inferred - inlined in 0x4288f0 and 0x417180, both store z first
	void Clear() { x = y = z = 0.0f; }
	// name: inferred - expanded in 0x4b26d0, which subtracts again right behind it
	// evidence: expanded in the loader 0x4ca150 as well, which calls plain inline functions
	__forceinline void SetDifference(const Vector3 &a, const Vector3 &b) { x = a.x - b.x; y = a.y - b.y; z = a.z - b.z; }
	// name: inferred - expanded in 0x460be0 and 0x4c3290, where the corners of a box are stored without a temporary
	// evidence: expanded in the loader 0x4ca150 as well, which calls plain inline functions
	__forceinline void SetSum(const Vector3 &a, const Vector3 &b) { x = a.x + b.x; y = a.y + b.y; z = a.z + b.z; }
	// name: inferred - a times f stored part by part, expanded twice in 0x434ef0
	void SetScaled(const Vector3 &a, float f) { x = a.x * f; y = a.y * f; z = a.z * f; }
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
	// name: inferred - a component by its number, 0x4ca150 takes the six factors of a squared length this way (0x4cc87c to 0x4cc8ee)
	float operator[](int i) const { return (&x)[i]; }

	float x;	// +0x0
	float y;	// +0x4
	float z;	// +0x8
};

// name: inferred - four floats, local copies are 16-byte aligned (stack frames of 0x4d6530 and 0x4d6770)
__declspec(align(16))
struct Vector4
{
	// evidence: the loader 0x4ca150 is not optimized and calls plain inline functions, but these are expanded in it
	__forceinline Vector4() {}
	__forceinline Vector4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
	__forceinline Vector4(const Vector4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
	__forceinline Vector4 &operator=(const Vector4 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }	// expanded four times in 0x4efaf0
	// name: inferred - expanded five times in 0x4b9250, one part after the other. The last part is set again behind it
	__forceinline Vector4 &operator=(const Vector3 &v) { x = v.x; y = v.y; z = v.z; w = 0.0f; return *this; }

	// name: inferred - expanded in 0x4efbf0 and 0x4f3320
	__forceinline void Set(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
	__forceinline void Set(const float *v) { x = v[0]; y = v[1]; z = v[2]; w = v[3]; }	// name: inferred - expanded four times in 0x4686f0
	void Clear() { x = y = z = w = 0.0f; }	// name: inferred - expanded five times in 0x4b8a10

	float x;	// +0x0
	float y;	// +0x4
	float z;	// +0x8
	float w;	// +0xC
};

// name: inferred - the scalar part is the last float, see 0x501bf0
struct Quaternion
{
	// name: inferred - expanded in 0x4aba80 and 0x4abfd0
	void Normalize()
	{
		float scale = 1.0f / sqrtf(x * x + y * y + z * z + w * w);
		x *= scale;
		y *= scale;
		z *= scale;
		w *= scale;
	}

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

	// evidence: the unit matrix is written as integers. 0x504de0 stores the zeros of SetIdentity from the register that holds the integer 0, and right behind
	// them the 0.0f of g_projection as a constant. Local unit matrices come from registers in 0x466d30, 0x467260, 0x476d30 and 0x4d4ab0, local floats never do
	// evidence: expanded in the loader 0x4ca150 as well, which calls plain inline functions
	__forceinline void SetIdentity()	// no standalone copy found, expanded in 0x466d30
	{
		bits[0][0] = 0x3F800000; bits[0][1] = 0; bits[0][2] = 0; bits[0][3] = 0;
		bits[1][0] = 0; bits[1][1] = 0x3F800000; bits[1][2] = 0; bits[1][3] = 0;
		bits[2][0] = 0; bits[2][1] = 0; bits[2][2] = 0x3F800000; bits[2][3] = 0;
		bits[3][0] = 0; bits[3][1] = 0; bits[3][2] = 0; bits[3][3] = 0x3F800000;
	}
	void Reset()	// expanded in 0x465040, the unit matrix too, but the ones are stored after the zeros
	{
		m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
		m[1][0] = 0.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
		m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][3] = 0.0f;
		m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f;
		m[0][0] = 1.0f; m[1][1] = 1.0f; m[2][2] = 1.0f; m[3][3] = 1.0f;
	}
	// name: inferred - determinant of the 3x3 part, expanded in 0x501d80: the exe shares no product between it and the elements of the inverse
	float GetDeterminant() const
	{
		return m[0][0] * m[1][1] * m[2][2] + m[0][1] * m[1][2] * m[2][0] + m[0][2] * m[1][0] * m[2][1]
			- m[0][2] * m[1][1] * m[2][0] - m[0][1] * m[1][0] * m[2][2] - m[0][0] * m[1][2] * m[2][1];
	}
	void SetPosition(const Vector3 &v)	// expanded in 0x466d30 and 0x467260
	{
		m[3][0] = v.x;
		m[3][1] = v.y;
		m[3][2] = v.z;
	}
	// name: inferred - called in 0x44ad00, 0x465320 and 0x4ca150, returns nothing there. Expanded elsewhere: 0x419700 reads the pointer to the node again
	// behind the first copy
	// INSTANCE: FLATOUT 0x00413f80 ??4Matrix@@QAEXABU0@@Z
	void operator=(const Matrix &source) { memcpy(this, &source, sizeof(Matrix)); }
	void SetFromQuaternion(const Quaternion &q);
	void SetInverse(const Matrix &source);
	// name: inferred - expanded in 0x480dc0, 0x485b10 and twice in 0x485e10
	void Invert()
	{
		Matrix inverse;
		inverse.SetInverse(*this);
		*this = inverse;
	}
	void SetProduct(const Matrix &a, const Matrix &b);	// 0x00502470
	void SetRelative(const Matrix &a, const Matrix &b);	// 0x00502250, name: inferred - a times the inverse of b
	void SetFullProduct(const Matrix &a, const Matrix &b);	// 0x00502320, name: inferred - with the last column too
	Matrix &operator*=(const Matrix &m);	// 0x00501cd0
	void MultiplyRotation(const Matrix &m);	// 0x00502510, name: inferred - three rows and columns only, inline assembly
	void Multiply(const Matrix &m);	// 0x005023e0, name: inferred - without the last column, inline assembly
	// name: inferred - an axis of the other matrix and the distance of its position along this axis
	// evidence: the axis is copied as integers, like the elements that Transpose exchanges. As floats 0x502250 gets other factors first in the products
	void SetInverseColumn(int column, const Matrix &source)
	{
		bits[0][column] = source.bits[column][0];
		bits[1][column] = source.bits[column][1];
		bits[2][column] = source.bits[column][2];
		m[3][column] = -(source.m[column][0] * source.m[3][0] + source.m[column][1] * source.m[3][1] + source.m[column][2] * source.m[3][2]);
	}
	// name: inferred - of a matrix that turns and moves
	// evidence: integers as in SetIdentity. 0x4761c0, 0x4c1070, 0x4c13e0, 0x4c7940 and 0x502250 take the three zeros from a register
	void SetLastColumn()
	{
		bits[0][3] = 0;
		bits[1][3] = 0;
		bits[2][3] = 0;
		bits[3][3] = 0x3F800000;
	}
	void Orthonormalize();
	void SetRotationX(float angle);
	void SetRotationY(float angle);
	void SetFromAxisAngle(const Vector3 &axis, float angle);
	void SetFromAngles(float x, float y, float z);
	void SetProductTransposed(const Matrix &a, const Matrix &b);	// 0x00502600, name: inferred - rotations only, the second matrix is turned round
	void SetTransposedProduct(const Matrix &a, const Matrix &b);	// 0x00502680, name: inferred - the same with the first one turned round
	void SetRotationProduct(const Matrix &a, const Matrix &b);	// 0x00502580
	void GetRotation(Quaternion &q) const;

	union
	{
		float m[4][4];				// +0x00
		unsigned int bits[4][4];	// +0x00, name: inferred - the same as integers, see SetIdentity. 0x506d30 and 0x5075f0 exchange rows and columns so
	};
};

extern int g_nextAxis[3];	// 0x00695ec0, name: inferred - the axis behind each one, see Matrix::GetRotation

bool IsPointInTriangle(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &point);	// 0x005010d0
void GetPlaneSpace(const Vector3 &normal, Vector3 &p, Vector3 &q);	// 0x00502830

// name: inferred - see 0x501b90
extern unsigned short g_oldFloatingPointMode;	// 0x006bfd34, the control word of the FPU
extern int g_hasOldFloatingPointMode;			// 0x006c00c8
unsigned short SetFloatingPointMode();	// 0x00501b90

#endif
