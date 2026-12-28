// The car. Only the members proven so far; the rest is open.
// File name: inferred (class name from the script table "Car").
#ifndef CAR_H
#define CAR_H

#include "Array.h"
#include "CarShadow.h"
#include "Drivetrain.h"
#include "DynamicObject.h"
#include "EngineSound.h"
#include "Material.h"
#include "NodeSwitch.h"
#include "PackedVector.h"
#include "ParticleSystem.h"
#include "Player.h"
#include "Ragdoll.h"
#include "Replay.h"
#include "SkidMarks.h"
#include "Sound.h"

class CarLid;
struct TireDynamics;
struct CarLight;

// INSTANCE: FLATOUT 0x0065ec30 ??_7CarWheel@@6BDrivetrainPart@@@
// INSTANCE: FLATOUT 0x00434c30 ??_GCarWheel@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00436d40 ??_ECarWheel@@WPA@AEPAXI@Z
// name: inferred - one of the four entries that 0x41c1d0 constructs with 0x434a30 at Car+0x5D0
// The constructor calls the one of Dummy and stores a second vtable at +0x0F0, where the DrivetrainPart begins.
class CarWheel : public Dummy, public DrivetrainPart
{
public:
	CarWheel();						// 0x00434a30
	virtual ~CarWheel();			// 0x00434c50
	virtual void Reset();			// 0x00434e50
	virtual void CalculateTorque();	// 0x00434ef0
	virtual void Process(float time);	// 0x00435ab0
	virtual void CollectTorque() {}	// 0x0044b5a0
	void SetNode(ObjectNode *node);	// 0x00434cb0
	void UpdateNode();				// 0x00434d80

	// name: inferred - expanded in 0x42c120, which reads the radius first and the mass last, as arguments, and stores them the other way round
	void SetTire(float mass, float inertia, float radius)
	{
		m_mass = mass;
		m_inertia = inertia;
		m_invInertia = 1.0f / inertia;
		m_radius = radius;
		m_inverseRadius = 1.0f / radius;
		m_unk1B0 = 1.0f / (radius * 3.14159265f);
		m_unk1B4 = m_unk1B0 * 10.0f;
	}

	Vector3 m_unk130;				// +0x130, starts as the position in WheelSuspension
	Car *m_car;						// +0x13C
	ObjectNode *m_node;				// +0x140, the tire
	float m_unk144;					// +0x144
	float m_radius;					// +0x148
	float m_unk14C;					// +0x14C
	float m_inverseRadius;			// +0x150
	float m_mass;					// +0x154
	float m_unk158;					// +0x158
	float m_brakeTorque;			// +0x15C, set by 0x41aad0
	float m_unk160;					// +0x160
	float m_unk164;					// +0x164
	float m_angle;					// +0x168, 0 to 2 pi
	float m_unk16C;					// +0x16C, 0x478390 takes it as a speed
	int m_unk170;					// +0x170, 0x407ff0 and 0x408160 look for an entry where it is set
	float m_brakeHealth;			// +0x174, 1 is new, half of the torque is left at 0
	float m_unk178;					// +0x178, 1 is new
	int m_index;					// +0x17C, the lowest bit is the side of the axle
	float m_unk180;					// +0x180, load of the wheel for the sounds, see 0x414220
	const TireDynamics *m_surface;	// +0x184, for the kind of ground below the wheel, 0x4092d0 takes the largest values of the four wheels
	Vector3 m_unk188;				// +0x188
	Vector3 m_unk194;				// +0x194
	Vector3 m_unk1A0;				// +0x1A0
	float m_unk1AC;					// +0x1AC
	float m_unk1B0;					// +0x1B0, 1 / (pi * radius)
	float m_unk1B4;					// +0x1B4, ten times that
	float m_unk1B8;					// +0x1B8
	float m_unk1BC;					// +0x1BC
	float m_unk1C0;					// +0x1C0
	float m_unk1C4;					// +0x1C4
	float m_unk1C8;					// +0x1C8
	float m_unk1CC;					// +0x1CC
	float m_unk1D0;					// +0x1D0
	char m_pad1D4[0xC];				// +0x1D4
};

// name: sdk - ODE 0.5 "dBodyAddForceAtPos", expanded twice in 0x419b80 and in 0x418510. The original has inline assembly for the cross product
// evidence: 0x00419b80 and 0x00418510 expand it, as does 0x434ef0, above the limit of the compiler. Only likely: a plain form that matches replaces it
__forceinline void AddForceAt(RigidBody &body, const Vector3 &force, const Vector3 &position)
{
	body.m_force += force;
	Vector3 distance;
	distance.SetDifference(position, *(const Vector3 *)body.m_matrix.m[3]);
	AddCross(body.m_unk140, distance, force);
}

// name: inferred - speed of a point that moves with the body, the job of dBodyGetPointVel in ODE 0.5 (there written out in another order)
// evidence: 0x00428980 and 0x00428a70 expand it and match only so, as a plain inline function the compiler calls it
__forceinline void GetSpeedAt(Vector3 &result, const RigidBody &body, const Vector3 &point)
{
	Vector3 distance;
	distance.SetDifference(point, *(const Vector3 *)body.m_matrix.m[3]);
	SetCross(result, body.m_unk120, distance);
	result += body.m_speed;
}

// name: inferred - speed of a point whose place is given in the space of the body, the job of dBodyGetRelPointVel in ODE 0.5
// evidence: 0x00427e90 and 0x0042d3d0 expand it, as a plain inline function the compiler calls it. Only likely: a plain form that matches replaces it
__forceinline void GetRelSpeedAt(Vector3 &result, const RigidBody &body, const Vector3 &place)
{
	Vector3 arm;
	Rotate(arm, place, body.m_matrix);
	SetCross(result, body.m_unk120, arm);
	result += body.m_speed;
}

// name: inferred - expanded in 0x42ebd0 and 0x42ec60
inline void GetTranslation(const Matrix &matrix, Vector3 &position)
{
	position.x = matrix.m[3][0];
	position.y = matrix.m[3][1];
	position.z = matrix.m[3][2];
}

// name: string - the values that 0x42b920 reads from the equipment "Suspension", for two wheels
struct AxleSuspension
{
	int m_unk0;						// +0x00
	float m_minLength;				// +0x04
	float m_maxLength;				// +0x08
	float m_restLength;				// +0x0C
	float m_springRate;				// +0x10, name: inferred - weight on the wheel for each unit of "DefaultCompression"
	float m_bumpDamp;				// +0x14
	float m_reboundDamp;			// +0x18
	float m_bumperLength;			// +0x1C
	float m_bumperConst;			// +0x20
	float m_bumperRestitution;		// +0x24
	float m_rollBarStiffness;		// +0x28
	float m_camberAngle;			// +0x2C
	float m_camberChangeUp;			// +0x30
	float m_camberChangeDown;		// +0x34
	float m_camberChangeIn;			// +0x38
	float m_camberChangeOut;		// +0x3C
	float m_unk40;					// +0x40, length under the weight of the car, with the lift of the tire
};

// name: string - the values that 0x42af00 reads from the equipment "Tires", for two wheels
struct AxleTires
{
	float m_radius;					// +0x00
	float m_width;					// +0x04
	float m_mass;					// +0x08
	float m_momentOfInertia;		// +0x0C
	float m_suspensionLift;			// +0x10
};

// name: string - entry of the table "GlobalDynamics" in tiredynamics.bed, multiplied with the values of the tires
struct TireDynamics
{
	float m_rollingResistance;		// +0x00
	float m_inducedDragCoeff;		// +0x04
	float m_pneumaticTrail;			// +0x08
	float m_pneumaticOffset;		// +0x0C
	float m_zStiffness[3];			// +0x10
	float m_xStiffness[3];			// +0x1C
	float m_cStiffness[2];			// +0x28
	Vector2 m_zFriction;			// +0x30
	Vector2 m_xFriction;			// +0x38
	float m_slideControl;			// +0x40
	float m_underSteer;				// +0x44
	float m_slowDown;				// +0x48
};

// name: inferred - spring of one wheel, 0x42c120 fills it from AxleSuspension and AxleTires
struct WheelSuspension
{
	// name: inferred - these three are expanded in 0x42c120: the exe reads the values from the last to the first, as arguments, and stores them from the first to the last
	void SetLengths(float restLength, float minLength, float maxLength) { m_restLength = restLength; m_minLength = minLength; m_maxLength = maxLength; }
	void SetDamping(float bumpDamp, float reboundDamp) { m_bumpDamp = bumpDamp; m_reboundDamp = reboundDamp; }
	void SetBumper(float start, float bumperConst) { m_bumperStart = start; m_bumperConst = bumperConst; }

	Vector3 m_position;				// +0x00
	float m_springRate;				// +0x0C
	float m_bumpDamp;				// +0x10
	float m_reboundDamp;			// +0x14
	float m_restLength;				// +0x18, this one and the next two with the lift of the tire
	float m_minLength;				// +0x1C
	float m_maxLength;				// +0x20
	float m_length;					// +0x24, name: inferred - now
	float m_springSpeed;			// +0x28
	float m_bumperStart;			// +0x2C
	float m_bumperConst;			// +0x30
	float m_bumperDepth;			// +0x34, name: inferred - argument of AddContact in 0x41aa20
	float m_bumperRestitution;		// +0x38
	float m_health;					// +0x3C, 1 is new, see 0x416a10
};

// name: inferred - what the car did to one of the other drivers, 0x448ff0 takes the nitro and sets it to 0
struct CarHit
{
	int m_time;						// +0x00, name: inferred - 0x415c20 keeps the strongest hit of half a second
	float m_nitro;					// +0x04
};

extern float g_unk6B0454;	// 0x006b0454, name: inferred - 1 / time step, 0x418510 sets both
extern float g_unk6B0458;	// 0x006b0458, name: inferred - time step in seconds
// name: inferred - the grip of all tires as the constructor of CarWheel leaves it. The file has 0.5, the first wheel asks the protection, which gives 1.0
// (the constructor of the exe in an emulator, 2026-12-26)
struct WheelGrip
{
	int m_unk0;		// +0x0
	int m_unk4;		// +0x4, 1 behind the first wheel
	float m_unk8;	// +0x8
	float m_grip;	// +0xC, name: inferred - factor of the grip, only 0x434ef0 reads it
};
extern WheelGrip g_wheelGrip;	// 0x0068b774
extern int g_unk68B718[23];		// 0x0068b718, a table of the protection like g_unk68B6B8

extern PointerList<CarShadow *> g_carShadows;	// 0x006c0a70, those of the cars in the world

// name: inferred - expanded twice in 0x42db60
inline void RemoveCarShadow(CarShadow *shadow)
{
	for (CarShadow **other = g_carShadows.Begin(); other != g_carShadows.End(); other++)
	{
		if (*other == shadow)
		{
			g_carShadows.Erase(other);
			return;
		}
	}
}

// name: inferred - what 0x416b60 repairs, the cases in the order of its table
enum CarRepair
{
	REPAIR_BODY,
	REPAIR_ENGINE,
	REPAIR_UNK2,
	REPAIR_UNK3,
	REPAIR_WHEELS,
	REPAIR_SUSPENSION,
	REPAIR_BRAKES,
	REPAIR_WINDOWS,
	REPAIR_LIGHTS
};

// name: string - 0x41d6a0 looks for the materials "window_front", "window_rear", "window_left" and "window_right"
struct CarWindow
{
	// name: inferred - expanded in 0x41c1d0
	CarWindow()
	{
		m_material = NULL;
		m_texture = NULL;
		m_brokenTexture = NULL;
		m_isBroken = false;
		m_part = NULL;
	}

	Material *m_material;			// +0x00
	Texture *m_texture;				// +0x04, first texture of the material
	Texture *m_brokenTexture;		// +0x08, 0x416990 puts it into the material
	bool m_isBroken;				// +0x0C
	ObjectPart *m_part;				// +0x10, part with this material
};

// name: inferred - why a car is put back on the track, named after the settings "ResetTimeAir" to "ResetTimeIllegal1" that 0x42c280 compares
enum ResetReason
{
	RESETREASON_NONE,
	RESETREASON_AIR,
	RESETREASON_JAM,
	RESETREASON_OUT_OF_TRACK,
	RESETREASON_ILLEGAL
};

// name: inferred - damage of a car in bytes, 255 is new; 0x42a980 fills it and 0x42ab70 reads it
struct CarDamageData
{
	int m_time;						// +0x00
	unsigned char m_brakes[4];		// +0x04
	unsigned char m_unk8[4];		// +0x08, Car::m_unk376C
	unsigned char m_unkC[4];		// +0x0C, CarWheel::m_unk178
	unsigned char m_engine;			// +0x10
	unsigned char m_unk11;			// +0x11, Engine::m_unk124
	unsigned char m_unk12;			// +0x12, Engine::m_unk128
};

class LoadingScreen;
Material *MakeCarMaterial(const MaterialRecord *record, void *object);
struct RagdollMessage;
struct CarState;

// name: community - nya-common-fo1 "Car", re-checked: the constructor 0x41c1d0 builds CarPerformance at +0x350
class Car
{
public:
	// name: inferred - inlined in 0x406cf0
	void SetThrottle(float throttle, float value)
	{
		m_throttle = throttle;
		m_unk12B4 = value;
	}
	void SetBrake(float brake);		// 0x0041b990

	Car(Player *player, int flags, LoadingScreen *screen);	// 0x0041c1d0
	~Car();	// 0x0041cf90
	void Load(LoadingScreen *screen);	// 0x0041d6a0
	void Unk41e540(RaceTrack *track);	// 0x0041e540
	void Reset();			// 0x0041e910, name: inferred - slots 2 and 3 of the vtable of Player call it first
	void Unk418290();		// 0x00418290
	void Unk413750(float time);	// 0x00413750, name: inferred - see its source
	void Unk42e020();		// 0x0042e020, name: inferred - see its source
	void GetDamage(CarDamageData *data) const;	// 0x0042a980
	void SetDamage(const CarDamageData *data);	// 0x0042ab70
	void LoadModel(const char *directory, LoadingScreen *screen);	// 0x00424490
	void CollideBumpers();	// 0x0041aa20
	void LoadTires(ModelFile *file, const char *fileName, int mesh);	// 0x00423d30
	void LoadWipers(ModelFile *file, const char *directory);	// 0x00424110
	void UpdateForces(int time, Controller *controller);	// 0x0041ba00
	void LoadSounds();	// 0x00413f90
	void StartSounds();	// 0x004141a0
	void Unk414220(int time);	// 0x00414220
	void SetRecorderState(int state);	// 0x00428e30
	void WriteState(CarState *state);	// 0x00428ee0, name: inferred - place and movement for the other machines
	void ReadState(const CarState *state);	// 0x00429d90, name: inferred - the opposite of WriteState
	void ReleaseRagdoll(const RagdollMessage *message);	// 0x00415580
	int BreakWindow(int index, int playSound);	// 0x00416990
	void AddToWorld(PhysicsWorld *world, ActiveNodes *nodes);		// 0x0042d760, name: inferred - see 0x42c400
	void RemoveFromWorld(ActiveNodes *nodes, PhysicsWorld *world);	// 0x0042db60
	void Unk42c400(bool active);	// 0x0042c400
	void LoadLights(const char *directory);	// 0x00422e50
	void UpdateLights();	// 0x004235b0
	void Unk418120(int a, int timeStep);	// 0x00418120
	void Unk414580(float strength);	// 0x00414580, the driver leaves the car
	void Unk41a7a0();	// 0x0041a7a0, finds the ground below the wheels
	void Unk4150f0(float speed, float angle);	// 0x004150f0, end of a jump in a stunt event, called by 0x448600
	void Unk419920(PhysicsWorld *world, bool a);	// 0x00419920, called by 0x448f70
	float Unk416e40() const;	// 0x00416e40
	void UpdateDamping(int wheel);	// 0x00416a10
	void SetDamping(const Vector2 &damping) { m_damping = Vector2(damping.x, damping.y); }	// name: inferred - "Damping" in 0x422520
	void RepairAll();		// 0x00416a60
	void Repair(int what);	// 0x00416b60
	void CollectContacts();	// 0x00415b00
	void UpdateDamage();	// 0x00415c20
	void UpdateBrakes();	// 0x0041aad0
	Material *AddMaterial(const MaterialRecord *record);	// 0x004238a0
	void Unk41ab90(const Vector3 &position, const Matrix &matrix);	// 0x0041ab90, back to a start place
	void Unk42efe0();	// 0x0042efe0
	void LoadTextures(const String &directory);	// 0x0041e400
	void UpdateWheelAxes(float time);	// 0x00417bd0, the time is not used, but 0x419810 loads it
	void Unk4133b0();		// 0x004133b0, name: inferred - see its source
	void Unk414460();		// 0x00414460
	void Unk41a040();		// 0x0041a040, name: inferred - see its source
	void Unk413260();		// 0x00413260, name: inferred - see its source
	void Unk419b80();		// 0x00419b80, name: unknown - after the resistance of the air, see 0x418510
	void Unk4189d0();		// 0x004189d0, name: inferred - forces of the wheels on the body
	void Unk418510(PhysicsWorld *world, bool a);	// 0x00418510
	void Unk419700();			// 0x00419700
	void Unk419780();			// 0x00419780
	void Unk419810(PhysicsWorld *world);	// 0x00419810
	void Unk419890();			// 0x00419890
	void CheckReset(float time);	// 0x0042c280
	void Unk42ed00();			// 0x0042ed00
	void Unk42ee60();			// 0x0042ee60
	void Unk42f100();			// 0x0042f100
	void Unk42f190();			// 0x0042f190
	void SetReflection(int a, Texture *texture);	// 0x0041ed30
	DynamicObject *FindPart(const char *name) const;	// 0x0041ed90
	void UpdateMeshes();			// 0x0042acc0
	void LoadBody();				// 0x00422520
	void LoadTires();				// 0x0042af00
	void LoadSuspension();			// 0x0042b920
	void SetUpWheels();				// 0x0042c120
	void SetEngineMesh(int mesh);	// 0x0042e850
	void SetTireMesh(int mesh);		// 0x0042e9a0
	void ShowUnk1098(int index);	// 0x0042eaf0
	void UpdateNodes();				// 0x0042e490
	void SetViewMode(int mode);		// 0x0042e680
	void FindExhausts();			// 0x0042ebd0
	void FindEnginePlaces();		// 0x0042ec60

	int m_unk0[10];					// +0x0000, counters, 0x41d6a0 clears them and 0x41b9d0 counts them up
	CarHit m_hits[8];				// +0x0028, one for each driver
	int m_unk68;					// +0x0068
	bool m_unk6C;					// +0x006C
	char m_pad6D[3];				// +0x006D
	float m_unk70;					// +0x0070, part of the brakes for the front wheels
	float m_unk74;					// +0x0074, copy of m_tireTurnAngleIn
	float m_unk78;					// +0x0078, copy of m_tireTurnAngleOut
	String m_name;					// +0x007C, name: inferred - 0x45b670 prints it in the table of results
	String m_unk98;					// +0x0098, 0x41d6a0 gives it to the loader of the model 0x424490
	CenterBox m_startBox;			// +0x00B4, 0x416b60 copies it and the next four vectors back when the body is repaired
	CenterBox m_startBoxes[2];		// +0x00CC, name: inferred - copied to m_boxes for a new body
	CenterBox m_box;				// +0x00FC
	CenterBox m_boxes[2];			// +0x0114, name: inferred - given to RigidBody::m_boxes
	char m_pad144[0xC];				// +0x0144
	RigidBody m_body;				// +0x0150
	CenterBox m_unk330;				// +0x0330, a third copy of m_startBox
	Dummy *m_rootNode;				// +0x0348, 0x41c1d0 makes it, all nodes of the car hang on it
	PhysicsWorld *m_world;			// +0x034C, name: inferred - 0x42d760 puts the car into it
	CarPerformance m_performance;	// +0x0350
	char m_pad5C4[0xC];				// +0x05C4
	CarWheel m_wheels[4];			// +0x05D0
	WheelSuspension m_wheelSuspension[4];	// +0x0D50
	ObjectNode *m_unkE50;			// +0x0E50, node with the body of the car
	ObjectNode *m_unkE54;			// +0x0E54, a second one
	// the names of the nodes in the model of the car, 0x424490 finds them. The wheels are in the order of m_wheels
	ObjectNode *m_wheelHubs[4];		// +0x0E58, name: string - "wheelhub_fl"
	ObjectNode *m_driveshaft;		// +0x0E68, name: string
	ObjectNode *m_suspension[2];	// +0x0E6C, name: string - "susp_front" and "susp_rear"
	ObjectNode *m_springs[4];		// +0x0E74, name: string - "susp_fl"
	ObjectNode *m_shocks[4];		// +0x0E84, name: string - "shock_fl"
	ObjectNode *m_dash;				// +0x0E94, name: string - "dash_lo"
	char m_padE98[8];				// +0x0E98
	Vector4 m_shockShape[4];		// +0x0EA0, name: inferred - for the parts of m_shocks: length, distance from the hub, 0x42e020 sets w to the stretch
	Vector4 m_springShape[4];		// +0x0EE0, name: inferred - the same for m_springs
	Vector4 m_driveshaftShape;		// +0x0F20, name: inferred - for the parts of m_driveshaft
	NodeSwitch m_tires[4];			// +0x0F30, one for each wheel, see 0x42e9a0
	NodeSwitch m_unkFC0[4];			// +0x0FC0, the same number is chosen as in m_tires
	NodeSwitch m_engine;			// +0x1050, see 0x42e850
	NodeSwitch m_unk1074;			// +0x1074, the same number is chosen as in m_engine
	NodeSwitch m_unk1098;			// +0x1098
	PointerList<DynamicObject *> m_parts;	// +0x10BC, 0x41ed90 looks for one by the name of its node
	DynamicObject *m_lids[2];		// +0x10C8, name: inferred - 0x429d90 keeps their places in the car, the doors, the second one is "door_r"
	CarLid *m_hood;					// +0x10D0, name: string
	CarLid *m_trunk;				// +0x10D4, name: string
	ObjectParts *m_unk10D8;			// +0x10D8, 0x422e50 looks for the part behind a light here
	int m_unk10DC;					// +0x10DC
	PointerList<Dummy *> m_dummies;	// +0x10E0, places in the model of the car
	Array<Material *> m_materials;	// +0x10EC, 0x41d6a0 looks for the windows here
	PointerList<Material *> m_skinMaterials;	// +0x10F8, name: inferred - the ones with shader 5, 0x4238a0 gives them the damaged skin
	Array<ObjectNode *> m_unk1104;	// +0x1104, more nodes of the car, see 0x42d760
	// these members up to m_brakePower have the names of the entries in the script table of the body, see 0x422520
	float m_wheelDisplacement;		// +0x1110, name: string
	Vector2 m_wheelAligningTorqueLimits;	// +0x1114, name: string
	Vector3 m_driverPlace;			// +0x111C, name: string - "DriverLoc"
	int m_driverType;				// +0x1128, name: string
	float m_mass;					// +0x112C, name: string - "Mass", a quarter of it times 9.81 is the weight on a wheel
	float m_unk1130;				// +0x1130, 0x42c120 uses it in the same way
	float m_bodyMass;				// +0x1134, name: inferred - 0x41d6a0 gives it and the next one to m_body
	Vector3 m_inertia;				// +0x1138, name: string - "MomentOfInertia"
	Vector3 m_centerOfMass;			// +0x1144, name: string, taken off the places of the parts in the model, its y is a height
	Vector3 m_unk1150;				// +0x1150, a copy of m_centerOfMass
	Vector3 m_aeroDrag;				// +0x115C, name: string
	Vector3 m_aeroDragPlace;		// +0x1168, name: string - "AeroDragLoc"
	Vector2 m_damping;				// +0x1174, name: string
	Vector3 m_centerOfDownForce;	// +0x117C, name: string
	float m_downForceConst;			// +0x1188, name: string
	Vector2 m_steeringSpeeds;		// +0x118C, name: string
	float m_steeringLimit;			// +0x1194, name: string
	float m_steeringReduction;		// +0x1198, name: string
	float m_tireTurnAngleIn;		// +0x119C, name: string, in radians
	float m_tireTurnAngleOut;		// +0x11A0, name: string, in radians
	float m_tireCenteringSpeed;		// +0x11A4, name: string
	Vector3 m_brakeBalance;			// +0x11A8, name: string
	float m_brakeTorque;			// +0x11B4, name: string
	float m_handBrakeTorque;		// +0x11B8, name: string
	int m_frontTraction;			// +0x11BC, name: string
	int m_rearTraction;				// +0x11C0, name: string, the rear wheels are driven when it is set, the front wheels when not
	float m_frictionNominalLoad;	// +0x11C4, name: string - "FFFrictionNominalLoad"
	float m_frictionOffset;			// +0x11C8, name: string - "FFFrictionOffset"
	float m_centeringNominalLoad;	// +0x11CC, name: string - "FFCenteringNominalLoad"
	float m_centeringOffset;		// +0x11D0, name: string - "FFCenteringOffset"
	AxleSuspension m_axleSuspension[2];	// +0x11D4, name: string - "Front" and "Rear"
	AxleTires m_axleTires[2];		// +0x125C, the second one is a copy of the first
	Vector3 m_steerBalanceFactor;	// +0x1284, name: string, "ProSteerBalanceFactor" with flag 0x10
	Vector3 m_steerBalanceRate;		// +0x1290, name: string, "ProSteerBalanceRate" with flag 0x10
	float m_brakePower;				// +0x129C, name: string, 0 when the table has no such entry
	float m_unk12A0;				// +0x12A0, 0x44c570 gives the computer driver his extra push there
	bool m_unk12A4;					// +0x12A4, full brake
	float m_throttle;				// +0x12A8
	float m_brake;					// +0x12AC
	float m_unk12B0;				// +0x12B0, 0x44a5f0 looks at it together with the nitro
	float m_unk12B4;				// +0x12B4
	float m_steering;				// +0x12B8
	float m_unk12BC;				// +0x12BC, time step
	float m_unk12C0;				// +0x12C0, 0x419780 multiplies the change of the speed by it
	Vector3 m_unk12C4;				// +0x12C4, change of the speed for each second, 0x418290
	Vector3 m_previousSpeed;		// +0x12D0, m_body.m_speed before the update
	Vector3 m_acceleration;			// +0x12DC, name: inferred - change of the speed for each second, 0x419780; the speed before the update until then
	Vector3 m_unk12E8;				// +0x12E8, 0x4133b0 makes a change of the speed for each second for the place of the driver of it, the speed of this place until then
	Vector3 m_unk12F4;				// +0x12F4, m_acceleration smoothed over the updates
	Vector3 m_unk1300;				// +0x1300, m_unk12E8 smoothed over the updates, 0x413750 moves the driver with it
	RaceTrack *m_track;				// +0x130C, given to DriverResult::Update
	TireDynamics m_tireDynamics[30];	// +0x1310, name: inferred - one for each kind of ground
	int m_wheelSurfaces[4];			// +0x1BF8, kind of the ground below each wheel
	Vector3 m_groundNormals[4];		// +0x1C08, name: inferred - 0x41aa20 gives them to AddContact as normals
	Vector3 m_groundPoints[4];		// +0x1C38, name: inferred - 0x41aa20 gives them to AddContact as points
	int m_unk1C68;					// +0x1C68, argument of 0x42e680
	int m_drivenAxle;				// +0x1C6C, name: inferred - 1 for the rear wheels, 2 for the front wheels
	bool m_unk1C70;					// +0x1C70, the car is in the world, see 0x42c400
	bool m_unk1C71;					// +0x1C71
	ObjectState m_state;		// +0x1C74, all nodes of the car point to it, 0x416b60 gives it to the parts
	CarShadow *m_shadow;			// +0x1C88
	CarShadow *m_driverShadow;	// +0x1C8C, only for a local player
	Material m_shadowMaterial;		// +0x1C90, 0x41e400 gives it "shadow.tga"
	ObjectNode *m_unk1D30;			// +0x1D30, moves with m_unkE50
	WaterParticleSystem *m_unk1D34;	// +0x1D34
	SurfaceParticleSystem *m_unk1D38;	// +0x1D38
	DebrisParticleSystem *m_debris;	// +0x1D3C, name: inferred - see 0x46ca80
	DirtParticleSystem m_dirt;		// +0x1D40
	ExhaustParticleSystem m_exhaustSmoke;	// +0x1DB0
	ObjectNode *m_unk1E30;			// +0x1E30
	int m_unk1E34;					// +0x1E34, 0x414580 sets it when the driver leaves the car, 0x433d70 records at once while it is set
	int m_unk1E38;					// +0x1E38, goes into the recorded state once like m_unk1E34, the driver is back in the car
	int m_unk1E3C;					// +0x1E3C, ends the turn of a stunt event, see 0x455a40
	int m_unk1E40;					// +0x1E40
	float m_unk1E44;				// +0x1E44, second argument of 0x4150f0
	Vector3 m_unk1E48;				// +0x1E48, 0x4562a0 compares its place with the bar of the high jump
	char m_pad1E54[0xC];			// +0x1E54
	unsigned long m_releaseSeed;	// +0x1E60, name: inferred - 0x414580 seeds the random numbers with it, a replay repeats them
	char m_pad1E64[0xC];			// +0x1E64
	Matrix m_releaseMatrix;			// +0x1E70, name: inferred - place, speed and strength with which the driver leaves the car, sent to other machines
	Vector3 m_releasePosition;		// +0x1EB0
	Vector3 m_releaseSpeed;			// +0x1EBC
	Vector3 m_releaseDirection;		// +0x1EC8, name: inferred - 0x414580 stores the direction of the car, 0x428ee0 sends it in place of the angular speed
	float m_releaseStrength;		// +0x1ED4, argument of 0x414580
	char m_pad1ED8[8];				// +0x1ED8
	Ragdoll m_ragdoll;				// +0x1EE0, the driver
	ObjectNode *m_unk2740;			// +0x2740, the steering wheel, 0x413750 turns it
	Vector2 m_unk2744;				// +0x2744
	char m_pad274C[0x18];			// +0x274C
	float m_unk2764;				// +0x2764, tremble of the steering wheel, see 0x413750
	Vector3 m_unk2768;				// +0x2768, m_unk1300 in the space of the car, smoothed in 0x413750, the next one more slowly
	Vector3 m_unk2774;				// +0x2774
	Vector3 m_unk2780;				// +0x2780
	Vector3 m_unk278C;				// +0x278C
	int m_numExhausts;				// +0x2798
	Vector3 m_exhausts[2];			// +0x279C, places of the exhausts
	Vector3 m_firePosition;			// +0x27B4, where the engine burns
	Vector3 m_smokePosition;		// +0x27C0
	ObjectNode *m_wipers[2];		// +0x27CC, name: string - "wiper_left" and "wiper_right"
	Skeleton *m_wiperAnimations[2];	// +0x27D4, name: string - "wiper_left.bsa" and "wiper_right.bsa"
	Vector3 m_wiperPositions[2];	// +0x27DC
	float m_wiperTime;				// +0x27F4, name: inferred - 0x413750 adds to it
	Matrix m_wiperBones[2][4];		// +0x27F8, name: inferred - 0x413750 lets the animation of each wiper fill them, the number of matrices follows from the size
	SkidMarks m_skidMarks[4];		// +0x29F8, one for each wheel
	Texture *m_damagedSkin;			// +0x3698, name: string - "skin%i_damaged.tga"
	Texture *m_damagedLights;		// +0x369C, name: string - "lights_damaged.tga"
	Texture *m_lightTexture;			// +0x36A0, second texture of a light that is off, as in Material::m_unk8
	Texture *m_litTexture;			// +0x36A4, the same for a light that is on
	Array<Material *> m_reflecting;	// +0x36A8, materials that 0x41ed30 changes
	Array<Material *> m_unk36B4;	// +0x36B4, materials with other shaders, see 0x4238a0
	Array<DrawCall *> m_windowParts;	// +0x36C0, parts whose material has a name that starts with "window"
	CarWindow m_windows[4];			// +0x36CC
	PointerList<CarLight *> m_lights;	// +0x371C
	Player *m_player;				// +0x3728
	MotionTrack m_driverRecorder;	// +0x372C, 0x418510 gives it to 0x433fd0 with the ragdoll
	ControlTrack m_recorder;		// +0x3748
	int m_recorderState;			// +0x3764, a RecorderState, a computer driver does nothing while the car is played back
	unsigned int m_flags;			// +0x3768, 1: the driver is recorded too, 0x40: the lights are on
	float m_unk376C[4];				// +0x376C, 1 is new, one for each wheel, sent with the health of the brakes
	float m_unk377C;				// +0x377C, damage of the body
	int m_unk3780;					// +0x3780
	int m_unk3784;					// +0x3784
	int m_unk3788;					// +0x3788
	int m_unk378C;					// +0x378C
	int m_unk3790;					// +0x3790
	int m_unk3794;					// +0x3794, time since m_unk3790 was set
	int m_unk3798;					// +0x3798
	int m_unk379C;					// +0x379C, time since m_unk3798 was set
	float m_unk37A0;					// +0x37A0, a copy of the setting at +0x38
	Player *m_unk37A4;				// +0x37A4, the player whose car hit this one hard, forgotten after three seconds
	int m_unk37A8;					// +0x37A8, time of that hit
	int m_unk37AC;					// +0x37AC, set when the driver falls out because of that hit
	bool m_unk37B0;					// +0x37B0, Player::m_unk2CC and m_unk2CD
	bool m_unk37B1;					// +0x37B1
	char m_pad37B2[2];				// +0x37B2
	int m_resetReason;				// +0x37B4, a ResetReason
	float m_resetTime;				// +0x37B8, for how long it has lasted
	int m_unk37BC;					// +0x37BC, first argument of 0x418120
	int m_timeStep;					// +0x37C0, in ms
	float m_timeStepSeconds;		// +0x37C4
	int m_unk37C8;					// +0x37C8, first argument of 0x418120
	bool m_unk37CC;					// +0x37CC, 0x44bc20 leaves out four updates while it is set
	// name: inferred - from here to +0x37F4 for the forces of the steering wheel, see 0x41ba00
	int m_forceTime;				// +0x37D0, time since the last update of the forces, in ms
	int m_hitTime;					// +0x37D4, time since the last hit was played, in ms
	float m_hitStrength;			// +0x37D8, the strongest contact of the body since then, set by 0x415c20
	Vector3 m_hitNormal;			// +0x37DC, its normal
	float m_unk37E8;				// +0x37E8, the strongest contact so far times 0.02
	unsigned int m_forceIndex;		// +0x37EC, index of the next effect for a wheel that gets one at a time
	float m_hitForce;				// +0x37F0, push to the side that a hit gives to the wheel
	float m_hitForceFading;			// +0x37F4, factor of the push for each update
	EngineSound m_engineSound;		// +0x37F8
	CarSoundEffects m_soundEffects;	// +0x4258
	Array<Contact> m_contacts;		// +0x4FD4, those of this update
	Array<Contact> m_allContacts;	// +0x4FE0, 0x415b00 collects at most 64 here
	Array<Contact> m_unk4FEC;		// +0x4FEC, 0x414460 looks at them and clears the list
	BodyRecord m_unk4FF8;			// +0x4FF8, name: unknown - 0x41ab90 fills it for m_body with a distance of 1
	PointerList<ModelBuffer *> m_modelBuffers;	// +0x5020, this and the next four: the arrays of all model files of the car
	PointerList<DrawCall *> m_modelUnk10;		// +0x502C
	PointerList<Model *> m_models;				// +0x5038
	PointerList<ObjectNode *> m_modelNodes;		// +0x5044
	PointerList<Dummy *> m_modelDummies;		// +0x5050
	int m_unk505C;					// +0x505C, 0x491d40 waits after it before it moves the car to the place of the message
};

// speeds of the parts of the driver along the car
extern const float g_ragdollSpeeds[11];	// 0x0065dbec, for 0x415580
extern const float g_launchSpeeds[11];	// 0x0065dc18, for 0x4150f0
extern const float g_ejectSpeeds[11];	// 0x0065dc44, for 0x414580

void CountCarContact(RigidBody *body, void *object);
void CollideCarBumpers(float time, void *object);	// 0x0041b9c0

#endif
