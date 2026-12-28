// A wheel of the car.
// File name: inferred, see CarWheel in Car.h.
#include <math.h>
#include "Car.h"
#include "FloatToInt.h"
#include "Protection.h"
#include "VectorTools.h"

int g_unk68B718[23] = { 0x69241641, 0, 2, 3, 9, 10, 1, 0x3F000000, 0x800000, 0, 4, 3, 1, 1, 2, 3, 4, 5, 6, 7, 8, 0, 0x73872468 };
WheelGrip g_wheelGrip = { 0, 0, 0.5f, 0.5f };	// 0x0068b774

// FUNCTION: FLATOUT 0x00434a30
// name: inferred - constructor. The copy protection holds the values of m_node and m_unkC, the first wheel also asks it for the grip of all tires
CarWheel::CarWheel()
{
	int place = Unk435C80(Unk435CF0(Unk435E40((int)&g_wheelGrip + 0x50088, (int)&g_wheelGrip + 0x50088), 0x85F23438), 0x40236FEC);
	int *state = (int *)Unk436350(place, place);
	int value = *state;
	value = Unk435E40(value, value);
	if (Unk435D60(value, 0xE273EBF0) != 0xE273EBF0)
	{
		*state = Unk436350(0xE0724EEB, 0xE0724EEB);
		value = Unk435CF0(place, 0x40236FEC);
		int *values = (int *)Unk436350(value, value);
		ProtectedRequest request;
		request.m_unk0 = g_unk68B718;
		request.m_unk4 = &values;
		Unk435DD0(0xED9F746E, Unk4364A0((int)&request, (int)&request));
		place = Unk435C80(Unk435E40((int)values, (int)values), 0x3CF914A4);
		Unk435DD0(0x4C9CF472, Unk4364A0(9, 9));
		Unk435DD0(0x40236FEC, Unk4364A0(2, 2));
		state[2] = *(int *)Unk436350(place, place);
		Unk435DD0(0x6361EEC7, Unk4364A0(10, 10));
	}
	m_node = (ObjectNode *)Unk4363C0(0x5CBEEFBB, 0x5CBEEFBB);
	m_unkC = Unk436430(0x6EA94304, 0x6EA94304);
	m_name = "tire null obj";
	Reset();
	m_unk170 = 0;
	m_unk144 = 0.3f;
	m_unk188 = Vector3(0.0f, 1.0f, 0.0f);
	m_unk194.Clear();
	m_surface = NULL;
	m_brakeHealth = 1.0f;
	m_unk178 = 1.0f;
}

// FUNCTION: FLATOUT 0x00434c50
// name: inferred - destructor, only the bases have something to free
CarWheel::~CarWheel()
{
}

// FUNCTION: FLATOUT 0x00434cb0
// name: inferred - the node of the tire hangs below the wheel
void CarWheel::SetNode(ObjectNode *node)
{
	m_node = node;
	node->SetParent(this);
	m_node->m_matrix.SetIdentity();
	m_node->m_worldMatrix.SetIdentity();
}

// FUNCTION: FLATOUT 0x00434d80
// name: inferred - turns the tire; a damaged wheel is up to five degrees out of its place
void CarWheel::UpdateNode()
{
	Vector3 axis(0.0f, 0.0f, 1.0f);
	Matrix tilt;
	tilt.SetIdentity();
	tilt.SetFromAxisAngle(axis, (1.0f - m_unk178) * 0.0872664675f);
	Matrix rotation;
	rotation.SetFromAngles(m_angle, 0.0f, 0.0f);
	if (m_node)
		m_node->m_matrix.SetRotationProduct(tilt, rotation);
}

// FUNCTION: FLATOUT 0x00434e50
// name: inferred - see DrivetrainPart::Reset
void CarWheel::Reset()
{
	DrivetrainPart::Reset();
	m_unk158 = 0.0f;
	m_brakeTorque = 0.0f;
	m_unk160 = 0.0f;
	m_unk164 = 0.0f;
	m_unk180 = 0;
	m_angle = 0.0f;
	m_unk170 = 0;
	m_unk194.Clear();
	m_unk1A0.Clear();
	m_unk1AC = 0.0f;
	m_unk1D0 = 1.0f;
	m_unk188 = Vector3(0.0f, 1.0f, 0.0f);
	m_surface = NULL;
	m_unk1B8 = 0.0f;
	m_unk1C0 = 0.0f;
	m_unk1BC = 0.0f;
	m_unk1C4 = 0.0f;
	m_unk1C8 = 0.0f;
	m_unk1CC = 1.0f;
}

// FUNCTION: FLATOUT 0x00434ef0
// name: inferred - see DrivetrainPart::CalculateTorque. Force of the tire on the ground from its slip along and across the wheel, on the body and on the
// drivetrain. The original has inline assembly for the turned vectors and the cross products, written in C++, stays OPEN
void CarWheel::CalculateTorque()
{
	RigidBody &body = m_car->m_body;
	m_unk14C = m_radius;
	m_unk1BC = 0.0f;
	m_unk1C4 = 0.0f;
	m_unk1C8 = 0.0f;
	if (m_unk170 && m_unk180 > 0.01f)
	{
		// speed of the wheel over the ground
		Vector3 place;
		{
			Vector3 localPlace = *(const Vector3 *)m_matrix.m[3];
			localPlace.y -= m_unk14C * 0.5f;
			TransformPoint(place, localPlace, body.m_matrix);
		}
		Vector3 speed;
		GetSpeedAt(speed, body, place);

		// directions along and across the wheel on the ground
		Vector3 axis;
		Rotate(axis, *(const Vector3 *)m_matrix.m[0], body.m_matrix);
		Vector3 ahead;
		Rotate(ahead, *(const Vector3 *)m_matrix.m[2], body.m_matrix);
		Vector3 cross;
		SetCross(cross, axis, m_unk188);
		Vector3 forward;
		float lengthSquared = cross.LengthSquared();
		if (lengthSquared < 0.0001f)
			forward = ahead;
		else
			forward.SetScaled(cross, 1.0f / sqrtf(lengthSquared));
		SetCross(cross, m_unk188, ahead);
		Vector3 side = cross;
		lengthSquared = cross.LengthSquared();
		if (lengthSquared < 0.0001f)
			Rotate(side, *(const Vector3 *)m_matrix.m[1], body.m_matrix);
		else
			side.SetScaled(cross, 1.0f / sqrtf(lengthSquared));

		// stiffness and friction of the tire under this load
		const TireDynamics *surface = m_surface;
		float load = m_unk180 * 0.001f;
		float loadSquared = load * load;
		float zStiffness = loadSquared * surface->m_zStiffness[0] + load * surface->m_zStiffness[1];
		float xStiffness = cosf(2.0f * atanf(load / surface->m_xStiffness[1]) - 1.57079637f) * surface->m_xStiffness[0];
		float zFriction = load * surface->m_zFriction.y + surface->m_zFriction.x;
		float xFriction = load * surface->m_xFriction.y + surface->m_xFriction.x;
		float stiffnessRatio = zFriction * xStiffness / (xFriction * zStiffness);
		float inverseGrip = 1.0f / (xFriction * m_unk180);

		// slip along the wheel
		float sideSpeed = speed.Dot(side);
		float forwardSpeed = speed.Dot(forward);
		m_unk164 = sideSpeed;
		m_unk1C8 = sideSpeed;
		float slipSpeed = m_angularVelocity * m_unk14C - forwardSpeed;
		m_unk160 = slipSpeed;
		float rollingSpeed = fabsf(forwardSpeed);
		float relaxation = (rollingSpeed * g_unk6B0458) * m_unk1B4 * 2.0f;
		if (relaxation >= 1.0f)
			m_unk1C0 = slipSpeed / rollingSpeed;
		else
		{
			float previous = m_unk1C0;
			float slip = ((slipSpeed - rollingSpeed * m_unk1C0) * g_unk6B0458) * m_unk1B4 + m_unk1C0;
			m_unk1C0 = slip;
			if (slipSpeed < 0.0f && slip >= 0.0f)
				m_unk1C0 = slip * -0.3f;
			else if (slipSpeed >= 0.0f && slip < 0.0f)
				m_unk1C0 = slip * -0.3f;
			if (previous * m_unk1C0 < 0.0f)
				m_unk1C0 *= 0.3f;
			if (m_unk1C0 > 50.0f)
				m_unk1C0 = 50.0f;
			else if (m_unk1C0 < -20.0f)
				m_unk1C0 = -20.0f;
		}
		m_unk1CC = relaxation;
		m_unk1C4 = slipSpeed;
		float zSlip = zStiffness * m_unk1C0 / (zFriction * m_unk180);

		// slip across the wheel
		float sideRate = m_unk1B0;
		if (relaxation < 1.0f)
			sideRate *= 40.0f - relaxation * 39.0f;
		float tangent = (sideSpeed - rollingSpeed * m_unk1B8) * sideRate * g_unk6B0458 + m_unk1B8;
		m_unk1B8 = tangent;
		float slipAngle = atanf(tangent);
		m_unk1BC = slipAngle;

		// both together give the part of the friction that is used
		float xSlip = inverseGrip * tangent * xStiffness;
		float totalSlip = sqrtf(xSlip * xSlip + zSlip * zSlip);
		m_unk16C = totalSlip;
		float balance;
		if (totalSlip > 6.28318548f)
			balance = 1.0f;
		else
		{
			float half = stiffnessRatio * 0.5f;
			balance = (half + 0.5f) - (0.5f - half) * cosf(totalSlip * 0.5f);
		}
		float u = totalSlip * 0.714f;
		float grip = cosf(atanf(1.2f * u - atanf(u) * 0.2f) * 1.4f - 1.57079637f) * g_wheelGrip.m_grip;
		float length = sqrtf(balance * balance * tangent * tangent + m_unk1C0 * m_unk1C0);
		if (length < 0.001f)
			length = 0.001f;
		float zForce = (m_unk1C0 / length) * grip;
		float rest = grip * grip - zForce * zForce;
		float xForce;
		if (IsNegative(rest))
			xForce = 0.0f;
		else
			xForce = sqrtf(rest);
		if (slipAngle >= 0.0f)
			xForce = -xForce;
		zForce = zForce * m_unk180 * zFriction;
		xForce = xForce * m_unk180 * xFriction;
		xForce += m_inverseRadius * 0.0f;	// evidence: the exe multiplies with 0 and adds the product, as for a camber that is always 0

		// torque of the resistance
		m_unk1A0.z = fabsf(cosf(slipAngle - 1.57079637f) * xForce) * surface->m_inducedDragCoeff;
		if (IsNegative(m_angularVelocity))
			m_unk1A0.z = -m_unk1A0.z;
		m_unk1A0.x = 0.0f;
		m_unk1A0.y = 0.0f;
		m_unk1A0.z += ((1.0f - m_unk178) * (9.81f * 0.002f) + 9.81f * 0.001f) * m_mass * m_angularVelocity;

		// a slow wheel is held against creeping
		if (fabsf(sideSpeed) <= 0.15f)
		{
			float hold = sqrtf(sideRate * m_unk180 * xStiffness * (1.0f / 9.81f)) * sideSpeed * -0.3f;
			xForce += hold;
		}
		if (rollingSpeed <= 0.15f)
		{
			float hold = sqrtf(m_unk180 * zStiffness * m_unk1B4 * (1.0f / 9.81f)) * forwardSpeed * -0.3f;
			zForce += hold;
		}
		m_unk194 = Vector3(xForce, 0.0f, zForce);
		Vector3 force(side.x * xForce + forward.x * zForce, side.y * xForce + forward.y * zForce, side.z * xForce + forward.z * zForce);
		AddForceAt(body, force, place);

		m_unk1AC = m_unk180 * surface->m_rollingResistance;
		float limit = (slipSpeed * m_inertia) * g_unk6B0454 * m_inverseRadius;
		m_unk38 = -(zForce * m_unk14C);
		if (fabsf(m_unk38) > fabsf(limit) && DrivetrainPart::m_parent)
			m_unk38 = -limit;
		m_unk3C = -(m_unk1A0.z * m_unk14C);
		float resistance = m_unk14C * m_unk1AC + m_brakeTorque;
		if (m_angularVelocity < 0.0f)
			m_unk3C += resistance;
		else
			m_unk3C -= resistance;
	}
	else
	{
		m_unk1AC = 0.0f;
		m_unk1C0 = 0.0f;
		m_unk194.Clear();
		m_unk1A0.Clear();
		m_unk1B8 = 0.0f;
		m_unk38 = 0.0f;
		m_unk1CC = 1.0f;
		m_unk1A0.z += ((1.0f - m_unk178) * (9.81f * 0.1f) + 9.81f * 0.001f) * m_mass * m_angularVelocity;
		m_unk3C = -(m_unk1A0.z * m_unk14C);
		float resistance = m_unk14C * m_unk1AC + m_brakeTorque;
		if (m_angularVelocity < 0.0f)
			m_unk3C += resistance;
		else
			m_unk3C -= resistance;
	}
}

// FUNCTION: FLATOUT 0x00435ab0
// name: inferred - speed and angle after the time; a wheel that would turn the other way stops first
void CarWheel::Process(float time)
{
	float previous = m_angularVelocity;
	Differential *differential = (Differential *)DrivetrainPart::m_parent;
	if (differential)
	{
		int side = m_index & 1;
		if (!(differential->m_unk44 & (1 << side)))
		{
			float velocity = time * differential->m_wheelAcceleration[side] + m_angularVelocity;
			m_angularVelocity = velocity;
			if ((previous > 0.0f && velocity < 0.0f) || (previous < 0.0f && velocity > 0.0f))
			{
				if (differential->m_unk48)
					differential->m_unk44 |= 1 << side;
				m_angularVelocity = 0.0f;
			}
		}
	}
	else
	{
		float scale = time * m_invInertia;
		m_angularVelocity += scale * m_unk38;
		float friction = fabsf(m_unk3C) * scale;
		if (friction > fabsf(m_angularVelocity))
			m_angularVelocity = 0.0f;
		else if (m_angularVelocity < 0.0f)
			m_angularVelocity += friction;
		else
			m_angularVelocity -= friction;
		if (previous >= 0.0f && m_angularVelocity < 0.0f)
		{
			m_angularVelocity = -0.0001f;
			m_unk1C0 = 0.0f;
		}
		else if (previous <= 0.0f && m_angularVelocity > 0.0f)
		{
			m_angularVelocity = 0.0001f;
			m_unk1C0 = 0.0f;
		}
	}
	m_angle += time * m_angularVelocity;
	while (m_angle > 6.28318548f)
		m_angle -= 6.28318548f;
	while (m_angle < 0.0f)
		m_angle += 6.28318548f;
}

// FUNCTION: FLATOUT 0x00435c80
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk435C80(int a, int b)
{
	if (g_unk68CC0C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC0C.m_object.m_function;
		__int64 context = g_unk68CC0C.m_object.m_context;
		Arguments435C80 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk435F50(a, b);
}

// FUNCTION: FLATOUT 0x00435cf0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk435CF0(int a, int b)
{
	if (g_unk68CC0C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC0C.m_object.m_function;
		__int64 context = g_unk68CC0C.m_object.m_context;
		Arguments435CF0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4360D0(a, b);
}

// FUNCTION: FLATOUT 0x00435d60
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk435D60(int a, int b)
{
	if (g_unk68CC0C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC0C.m_object.m_function;
		__int64 context = g_unk68CC0C.m_object.m_context;
		Arguments435D60 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk436250(a, b);
}

// FUNCTION: FLATOUT 0x00435dd0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk435DD0(int a, int b)
{
	if (g_unk68CC0C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC0C.m_object.m_function;
		__int64 context = g_unk68CC0C.m_object.m_context;
		Arguments435DD0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4365A0(a, b);
}

// FUNCTION: FLATOUT 0x00435e40
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk435E40(int a, int b)
{
	if (g_unk68CC0C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC0C.m_object.m_function;
		__int64 context = g_unk68CC0C.m_object.m_context;
		Arguments435E40 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk436720(a, b);
}

unsigned int g_unk6955E8[4] = { 0xF18B95E4, 0x772CDCA4, 0x33C22FE4, 0x532CCA64 };	// 0x006955e8
unsigned int g_unk6955F8[4] = { 0xED2FD564, 0x3F88DE24, 0x6F4E2F64, 0x4BA090E4 };	// 0x006955f8
// FUNCTION: FLATOUT 0x00435ec0
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores ebp, which this function never sets or saves, so a compiler has no value there to store
Arguments435C80::Arguments435C80(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, ebp
	}
	PackArguments(m_unk0, g_unk6955E8, g_unk6955F8, 0x4C244241, 0x4C244245, 0x58284A86, a, b, place);
}

// FUNCTION: FLATOUT 0x00436350
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk436350(int a, int b)
{
	if (g_unk68CC0C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC0C.m_object.m_function;
		__int64 context = g_unk68CC0C.m_object.m_context;
		Arguments436350 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4368C0(a, b);
}

// FUNCTION: FLATOUT 0x004363c0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4363C0(int a, int b)
{
	if (g_unk690118.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690118.m_object.m_function;
		__int64 context = g_unk690118.m_object.m_context;
		Arguments4363C0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BE390(a, b);
}

// FUNCTION: FLATOUT 0x00436430
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk436430(int a, int b)
{
	if (g_unk691650.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691650.m_object.m_function;
		__int64 context = g_unk691650.m_object.m_context;
		Arguments436430 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk436AD0(a, b);
}

// FUNCTION: FLATOUT 0x004364a0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4364A0(int a, int b)
{
	if (g_unk68CC0C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68CC0C.m_object.m_function;
		__int64 context = g_unk68CC0C.m_object.m_context;
		Arguments4364A0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk436C50(a, b);
}

unsigned int g_unk695588[4] = { 0x073A91E4, 0x974968E4, 0xAA5849E4, 0x460AEEE4 };	// 0x00695588
unsigned int g_unk695598[4] = { 0x03BAD164, 0x9F417264, 0xE2580964, 0x4EAEEC64 };	// 0x00695598
// FUNCTION: FLATOUT 0x00436510
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores ebp, which this function never sets or saves, so a compiler has no value there to store
Arguments435DD0::Arguments435DD0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, ebp
	}
	PackArguments(m_unk0, g_unk695588, g_unk695598, 0x4C244241, 0x4C244245, 0x188C0212, a, b, place);
}

unsigned int g_unk695568[4] = { 0x9B2A36E4, 0xF18B95E4, 0x772CDCA4, 0x33C22FE4 };	// 0x00695568
unsigned int g_unk695578[4] = { 0xC72E3464, 0xED2FD564, 0x3F88DE24, 0x6F4E2F64 };	// 0x00695578
// FUNCTION: FLATOUT 0x00436690
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments435E40::Arguments435E40(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695568, g_unk695578, 0x4C244241, 0x4C244245, 0x4C244241, a, b, place);
}

unsigned int g_unk695548[4] = { 0xE31DE9A4, 0x7884AE64, 0xE94F6824, 0xA482E6E4 };	// 0x00695548
unsigned int g_unk695558[4] = { 0xFF11E924, 0x6CA4ACE4, 0xE5C372A4, 0xEC26E464 };	// 0x00695558
// FUNCTION: FLATOUT 0x00436830
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments436350::Arguments436350(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695548, g_unk695558, 0x4C244241, 0x4C244245, 0x1C24508D, a, b, place);
}

unsigned int g_unk695508[4] = { 0x10D4DF52, 0xADF51912, 0x7F3E3CD2, 0xB34B06D2 };	// 0x00695508
unsigned int g_unk695518[4] = { 0x04549512, 0xBD791B52, 0x33B62C92, 0xFB675692 };	// 0x00695518
// FUNCTION: FLATOUT 0x00436a40
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores ebp, which this function never sets or saves, so a compiler has no value there to store
Arguments436430::Arguments436430(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, ebp
	}
	PackArguments(m_unk0, g_unk695508, g_unk695518, 0x188450C1, 0x188450C5, 0x1424408D, a, b, place);
}

// FUNCTION: FLATOUT 0x00436bc0
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments4364A0::Arguments4364A0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695568, g_unk695578, 0x4C244241, 0x58284A82, 0x4C244241, a, b, place);
}
