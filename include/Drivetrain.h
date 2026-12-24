// Drivetrain of a car: engine -> gearbox -> differential.
// File name: inferred (the five vtables 0x65ea04..0x65eb14 share one base layout).
#ifndef DRIVETRAIN_H
#define DRIVETRAIN_H

class Car;
class CarPerformance;

// INSTANCE: FLATOUT 0x00431490 ??_GDrivetrainPart@@UAEPAXI@Z
// name: inferred - common base of Engine, Gearbox and Differential, all three constructors set the same first 0x40 bytes
// VTABLE: FLATOUT 0x0065ea04
class DrivetrainPart
{
public:
	DrivetrainPart()
	{
		m_parent = 0;
		m_children[0] = 0;
		m_children[1] = 0;
		m_performance = 0;
		m_inertia = 0.001f;
		m_invInertia = 1000.0f;
		m_angularVelocity = 0.0f;
		m_angularAcceleration = 0.0f;
		m_ratio = 1.0f;
		m_invRatio = 1.0f;
	}
	virtual ~DrivetrainPart() {}
	virtual void Reset();
	virtual void CalculateTorque() {}	// 0x0044b5a0
	virtual void Process(float time) = 0;
	virtual void CollectTorque();

	void SetInertia(float inertia) { m_inertia = inertia; m_invInertia = 1.0f / inertia; }
	void SetRatio(float ratio) { m_ratio = ratio; m_invRatio = 1.0f / ratio; }
	// name: inferred - expanded in 0x41d6a0, which connects the driven wheels
	void SetChild(int index, DrivetrainPart *part)
	{
		m_children[index] = part;
		part->m_parent = this;
	}
	DrivetrainPart *GetChild(int index) const { return m_children[index]; }	// name: inferred - expanded in 0x430e70 and 0x4311f0
	void UpdateTotalRatio();
	void UpdateTotalInertia();

	DrivetrainPart *m_parent;		// +0x04
	DrivetrainPart *m_children[2];	// +0x08
	CarPerformance *m_performance;	// +0x10
	float m_inertia;				// +0x14
	float m_invInertia;				// +0x18
	float m_ratio;					// +0x1C
	float m_invRatio;				// +0x20
	float m_totalRatio;				// +0x24
	float m_totalInertia;			// +0x28
	float m_angularVelocity;		// +0x2C
	float m_angularAcceleration;	// +0x30
	float m_torque;					// +0x34
	float m_unk38;					// +0x38
	float m_unk3C;					// +0x3C
};

// name: community - nya-common-fo1 "Engine", re-checked: member at CarPerformance+0x08
// VTABLE: FLATOUT 0x0065ea68
class Engine : public DrivetrainPart
{
public:
	Engine();	// 0x004312e0
	virtual void Reset();
	virtual void CalculateTorque();
	virtual void Process(float time);
	void Load();
	float GetEngineSpeed(float rpm);
	// name: inferred - with full throttle, expanded three times in 0x433700
	float GetTorque(float rpm) { return GetEngineSpeed(rpm) * (1.0f - (1.0f - m_health) * 0.1f) * m_torqueMax; }

	float m_friction;				// +0x40
	float m_unk44;					// +0x44
	float m_zeroPowerRpm;			// +0x48
	float m_idleRpm;				// +0x4C
	float m_torqueMax;				// +0x50
	float m_torqueCurve[20][2];		// +0x54
	int m_numTorquePoints;			// +0xF4
	float m_exhaustPeakRpm;			// +0xF8
	float m_unkFC;					// +0xFC
	float m_unk100;					// +0x100
	float m_unk104;					// +0x104
	float m_turbo;					// +0x108
	float m_nitroAcceleration;		// +0x10C
	float m_nitro;					// +0x110
	float m_maxNitro;				// +0x114
	float m_unk118;					// +0x118
	float m_rpm;					// +0x11C
	float m_health;					// +0x120
	float m_unk124;					// +0x124
	float m_unk128;					// +0x128
	float m_mass;					// +0x12C
};

// name: community - nya-common-fo1 "Gearbox", re-checked: string "Gearbox" 0x65ea38, member at CarPerformance+0x138
// VTABLE: FLATOUT 0x0065eb14
class Gearbox : public DrivetrainPart
{
public:
	Gearbox()
	{
		m_clutchEngageTime = 0.25f;
		m_clutchReleaseTime = 0.15f;
	}
	virtual void Reset();
	virtual void Process(float time);
	void Load();
	void ChangeToGear(int gear);
	void ShiftGear(int gear);
	int GetGearForSpeed() const;		// 0x00433880
	void CalculateShiftSpeeds(float wheelRadius);	// 0x00433700
	// name: inferred - 1 when the clutch holds, expanded in 0x450ef0 and 0x430ee0
	float GetClutch() const
	{
		if (m_clutchTimer <= m_clutchReleaseTime)
			return 1.0f - m_clutchTimer / m_clutchReleaseTime;
		return (m_clutchTimer - m_clutchReleaseTime) / m_clutchEngageTime;
	}

	int m_gear;						// +0x40
	int m_unk44;					// +0x44
	int m_nextGear;					// +0x48
	int m_clutchState;				// +0x4C
	float m_clutchTimer;			// +0x50
	int m_numGears;					// +0x54
	float m_gearRatios[8];			// +0x58
	float m_gearInertias[8];		// +0x78
	float m_unk98[8];				// +0x98, up to which speed in km/h the gear before is used, see 0x433880
	float m_clutchEngageTime;		// +0xB8
	float m_clutchReleaseTime;		// +0xBC
};

// name: community - nya-common-fo1 "Differential", re-checked: string "DifferentialLock" 0x65ea40, member at CarPerformance+0x1F8
// VTABLE: FLATOUT 0x0065ea18
class Differential : public DrivetrainPart
{
public:
	Differential()
	{
		m_unk44 = 0;
		m_unk48 = 0;
		m_unk40 = 10.0f;
		SetRatio(3.73f);
		SetInertia(0.18f);
	}
	virtual void Reset();
	virtual void Process(float time);
	void Load();
	void CalculateAcceleration(float torque, float inertia);	// 0x004309f0

	float m_unk40;					// +0x40
	int m_unk44;					// +0x44
	int m_unk48;					// +0x48
	float m_acceleration;			// +0x4C, name: inferred - results of CalculateAcceleration: of the shaft and of both wheels
	float m_wheelAcceleration[2];	// +0x50
};

// name: community - nya-common-fo1 "CarPerformance", re-checked: Car+0x350, holds the three parts above
class CarPerformance
{
public:
	CarPerformance();
	void Reset();
	void UpdateRatios();
	void CalculateTorque();			// 0x00430ee0
	void Process(float time);		// 0x004310e0

	Car *m_car;						// +0x00
	DrivetrainPart *m_root;			// +0x04
	Engine m_engine;				// +0x08
	Gearbox m_gearbox;				// +0x138
	Differential m_differential;	// +0x1F8
	float m_engineInertia;			// +0x250
	float m_gearboxInertia;			// +0x254
	float m_inertiaSum;				// +0x258
	float m_unk25C;					// +0x25C
	float m_unk260;					// +0x260
	float m_unk264;					// +0x264
	float m_unk268;					// +0x268
	float m_unk26C;					// +0x26C
	int m_clutchLocked;				// +0x270
};

#endif
