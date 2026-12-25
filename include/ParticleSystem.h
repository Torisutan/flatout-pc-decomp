// Particles of the effects: dirt, water, exhaust with fire, surfaces and debris.
// File name: string - "DirtParticleSystem" and "SurfaceParticleSystem" in the functions 0x46daf0 and 0x479240.
#ifndef PARTICLESYSTEM_H
#define PARTICLESYSTEM_H

#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "Array.h"
#include "Color.h"
#include "LineBatch.h"
#include "Memory.h"
#include "Model.h"
#include "VectorMath.h"

class CameraView;
class Car;
class CarWheel;
struct Contact;

class ConfigRegistry;

// name: inferred - what is drawn of a particle in a frame, 0x476e20 makes four corners of it
struct ParticleSprite
{
	Vector3 m_position;		// +0x00
	float m_size;			// +0x0C
	int m_unk10;			// +0x10, from +0x0C of the particle
	unsigned short m_angle;	// +0x14, 1024 steps for a turn
	DWORD m_color;			// +0x18
};

// name: inferred - particles in one block, in no order: the last one takes the place of a removed one
template <class T> class ParticlePool
{
public:
	ParticlePool(int capacity)
	{
		m_particles = (T *)malloc(capacity * sizeof(T) + 128);	// the reason for the 128 bytes behind the last one is not known
		m_capacity = capacity;
		m_count = 0;
	}
	~ParticlePool() { free(m_particles); }

	void Remove(T *particle)
	{
		m_count--;
		memcpy(particle, &m_particles[m_count], sizeof(T));
	}

	// name: inferred - place for a new particle, the last one is used again when all are taken. Expanded in 0x46e820 and 0x479f50
	T *Add() { return m_count < (unsigned int)m_capacity - 1 ? &m_particles[m_count++] : &m_particles[m_capacity - 1]; }
	// The particle is copied as one block, as in Remove. 0x46e820 and 0x470030 have the copy once for each branch,
	// 0x46f7a0, 0x46f280 and 0x46abe0 choose the place first and copy once
	void Add(const T &particle)
	{
		if (m_count < (unsigned int)m_capacity - 1)
			memcpy(&m_particles[m_count++], &particle, sizeof(T));
		else
			memcpy(&m_particles[m_capacity - 1], &particle, sizeof(T));
	}

	T *m_particles;		// +0x00
	int m_count;		// +0x04
	int m_capacity;		// +0x08
};

// VTABLE: FLATOUT 0x0066282c
// name: string - end of the names "DirtParticleSystem" and "SurfaceParticleSystem"
// INSTANCE: FLATOUT 0x00477910 ??_GParticleSystem@@UAEPAXI@Z
class ParticleSystem
{
public:
	ParticleSystem()
	{
		m_type = 0;
		m_unk44 = 2;
		m_unk3C = 0;
		m_unk48 = 0;
		m_unk50 = 9999999.0f;
		m_unk54 = 100.0f;
		m_car = NULL;
	}
	virtual ~ParticleSystem() {}
	virtual void Reset();
	virtual void UpdateBounds() = 0;
	virtual void Update(float time) = 0;
	virtual void Draw(int a) = 0;
	virtual void Unk14(int a) {}
	virtual void Unk18(int a, const Vector3 &viewX, const Vector3 &viewY) {}

	void SetBounds(const Bounds &bounds, const Vector3 &position);
	void SetColor(const Vector4 &color);

	int m_type;				// +0x04, 1 debris, 2 dirt, 3 water, 4 exhaust, 5 surface
	Bounds m_bounds;		// +0x08
	int m_numParticles;		// +0x30
	DWORD m_color;			// +0x34
	float m_alpha;			// +0x38
	int m_unk3C;			// +0x3C
	Car *m_car;				// +0x40, the constructor of the car makes the debris
	int m_unk44;			// +0x44, 0 to 3, see 0x475ff0
	unsigned int m_unk48;	// +0x48, 0x475ff0 counts it up to 65535
	unsigned int m_numDrawn;	// +0x4C, counted by Draw
	float m_unk50;			// +0x50
	float m_unk54;			// +0x54
};

// name: inferred - particle of the dirt and of the water, 0x46ef20 moves it
struct SmokeParticle
{
	Vector3 m_position;		// +0x00
	int m_unkC;				// +0x0C
	Vector3 m_velocity;		// +0x10
	float m_time;			// +0x1C
	float m_life;			// +0x20
	float m_angle;			// +0x24
	float m_size;			// +0x28
	Color m_color;			// +0x2C
	float m_angleSpeed;		// +0x30
	float m_grow;			// +0x34
	float m_fadePeak;		// +0x38, part of the life
	float m_weight;			// +0x3C
};

// name: inferred - piece that falls off a car
struct DebrisParticle
{
	Vector3 m_position;		// +0x00
	int m_unkC;				// +0x0C
	Vector3 m_velocity;		// +0x10
	float m_time;			// +0x1C
	float m_life;			// +0x20
	float m_angle;			// +0x24
	float m_size;			// +0x28
	Color m_color;			// +0x2C
	float m_angleSpeed;		// +0x30
};

// VTABLE: FLATOUT 0x006622c0
// name: inferred - from "DebrisBoundSize" in 0x469bf0, like the names of the other systems
// INSTANCE: FLATOUT 0x00469bb0 ??_GDebrisParticleSystem@@UAEPAXI@Z
class DebrisParticleSystem : public ParticleSystem
{
public:
	DebrisParticleSystem();
	virtual ~DebrisParticleSystem() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	void AddImpact(Car *car, const Contact &contact);	// 0x0046abe0, name: inferred - at the strongest contact of the car
	void AddSplinters(Car *car, const Contact &contact);	// 0x0046b2e0, name: inferred - at a contact with speed
	// name: inferred - throws splinters and sparks from a place on the car. A member: it takes its arguments from the stack itself (ret 0x18)
	void ThrowSplinters(Car *car, const Vector3 &position, const Vector3 &normal, float speed, float strength);	// 0x0046b370
	void AddGlass(int window, Car *car);	// 0x0046ca80, name: inferred - uses the values "Glass..."
	virtual void UpdateBounds();
	virtual void Update(float time);	// 0x00469f80
	virtual void Draw(int a);
	virtual void Unk18(int a, const Vector3 &viewX, const Vector3 &viewY);

	ParticlePool<DebrisParticle> m_particles;	// +0x58
	ParticlePool<DebrisParticle> m_unk64;		// +0x64
	Vector3 m_position;							// +0x70
};

// VTABLE: FLATOUT 0x006624a4
// name: string - "DirtParticleSystem" in 0x46daf0
// INSTANCE: FLATOUT 0x0046dab0 ??_GDirtParticleSystem@@UAEPAXI@Z
class DirtParticleSystem : public ParticleSystem
{
public:
	DirtParticleSystem();
	virtual ~DirtParticleSystem() {}	// evidence: 0x46dab0 stores the vtable of this class first
	virtual void Reset();
	virtual void UpdateBounds();
	virtual void Update(float time);	// 0x0046e0c0
	virtual void Draw(int a);

	void AddFromWheel(Car *car, int type, CarWheel *wheel);	// 0x0046e820

	ParticlePool<SmokeParticle> m_particles;	// +0x58
	Vector3 m_position;							// +0x64
};

// name: inferred - one of four, the time runs down in 0x46ef20
struct WaterEmitter
{
	void Update(float time)
	{
		if (m_time <= time)
			m_time = 0.0f;
		else
			m_time -= time;
	}

	Vector3 m_position;	// +0x00
	float m_time;		// +0x0C
};

// VTABLE: FLATOUT 0x0066260c
// name: inferred - 0x46ec70 reads "WaterEmitSpeed" and other values for it; the end of the name as in the other classes
// INSTANCE: FLATOUT 0x0046ec30 ??_GWaterParticleSystem@@UAEPAXI@Z
class WaterParticleSystem : public ParticleSystem
{
public:
	WaterParticleSystem() : m_particles(512)
	{
		m_type = 3;
		Reset();
		m_unk3C = 0;
	}
	virtual ~WaterParticleSystem() {}	// evidence: 0x46ec30 stores the vtable of this class first
	virtual void Reset();
	virtual void UpdateBounds();
	virtual void Update(float time);
	virtual void Draw(int a);

	void AddDrops(int index, CarWheel *wheel, Car *car);	// 0x0046f280, name: inferred - at a wheel, "RoadEffect1" or "RoadEffect2" 4
	void AddSpray(Car *car, CarWheel *wheel);	// 0x0046f7a0, name: inferred - at a wheel, "RoadEffect1" or "RoadEffect2" 1 and 3
	void Unk4705c0(CarWheel *wheel, Car *car);	// 0x004705c0, name: unknown - for a wheel in the water, see 0x42ee60
	void AddSplash(Car *car, int a, const Contact &contact);	// 0x00470030, name: inferred - at the strongest contact with water

	ParticlePool<SmokeParticle> m_particles;	// +0x58
	Vector3 m_position;							// +0x64
	WaterEmitter m_emitters[4];					// +0x70
};

// name: inferred - particle of the exhaust and the fire, 0x471410 moves it
struct ExhaustParticle
{
	Vector3 m_position;			// +0x00
	int m_unkC;					// +0x0C
	Vector3 m_velocity;			// +0x10
	float m_time;				// +0x1C
	Vector3 m_targetVelocity;	// +0x20
	float m_life;				// +0x2C
	Vector3 m_drift;			// +0x30
	float m_angle;				// +0x3C
	float m_angleSpeed;			// +0x40
	float m_size;				// +0x44
	Color m_color;				// +0x48
	float m_grow;				// +0x4C
};

// VTABLE: FLATOUT 0x006626e4
// name: inferred - 0x471170 reads "ExhaustLife", "FireLife" and other values for it; the end of the name as in the other classes
// INSTANCE: FLATOUT 0x00471130 ??_GExhaustParticleSystem@@UAEPAXI@Z
class ExhaustParticleSystem : public ParticleSystem
{
public:
	ExhaustParticleSystem();
	virtual ~ExhaustParticleSystem() {}	// evidence: 0x471130 stores the vtable of this class first
	virtual void UpdateBounds();
	virtual void Update(float time);
	virtual void Draw(int a);
	virtual void Unk18(int a, const Vector3 &viewX, const Vector3 &viewY);	// 0x00473490
	void AddSmoke(Car *car, float load);	// 0x004717b0, name: inferred - at the exhausts of the car
	void AddFire(Car *car, const Vector3 &smokePosition, const Vector3 &firePosition, float strength, float b);	// 0x00472490, name: inferred - at the engine of the car

	ParticlePool<ExhaustParticle> m_particles;	// +0x58
	ParticlePool<ExhaustParticle> m_fires;		// +0x64
	Vector3 m_position;							// +0x70
	float m_unk7C;								// +0x7C
};

// name: inferred - particle of a surface, 0x479820 moves it
struct SurfaceParticle
{
	Vector3 m_position;		// +0x00
	int m_unkC;				// +0x0C
	Vector3 m_velocity;		// +0x10
	float m_time;			// +0x1C
	float m_life;			// +0x20
	float m_angle;			// +0x24
	float m_size;			// +0x28
	Color m_color;			// +0x2C
	float m_angleSpeed;		// +0x30
	float m_damping;		// +0x34, name: inferred - from "Damping" in 0x479240, what is left of the speed after a step
};

// VTABLE: FLATOUT 0x00662868
// name: string - "SurfaceParticleSystem" in 0x479240
// INSTANCE: FLATOUT 0x00479200 ??_GSurfaceParticleSystem@@UAEPAXI@Z
class SurfaceParticleSystem : public ParticleSystem
{
public:
	SurfaceParticleSystem();
	virtual ~SurfaceParticleSystem() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	// INSTANCE: FLATOUT 0x0046e090 ?Reset@SurfaceParticleSystem@@UAEXXZ
	virtual void Reset()		// the same code as for the dirt, the linker kept one copy
	{
		ParticleSystem::Reset();
		m_particles.m_count = 0;
		m_position = Vector3(0.0f, 0.0f, 0.0f);
	}
	virtual void UpdateBounds();
	virtual void Update(float time);	// 0x00479820
	virtual void Draw(int a);

	void AddFromWheel(Car *car, int type, CarWheel *wheel);	// 0x00479f50

	ParticlePool<SurfaceParticle> m_particles;	// +0x58
	Vector3 m_position;							// +0x64
};

// name: inferred - from x at 0 to y at 1, expanded in 0x46e820, 0x478390 and 0x479f50 with a random number
inline float GetInRange(const Vector2 &range, float t) { return (range.y - range.x) * t + range.x; }

// name: inferred - 0 to 1 becomes -1 to 1, expanded in 0x478390 and 0x479f50 with a random number
inline float GetSigned(float t) { return t * 2.0f - 1.0f; }

// name: string - the members are named after the values that 0x46daf0 and 0x479240 read
struct ParticleType
{
	float m_propability;	// +0x00
	Vector2 m_lifeTime;	// +0x04
	Vector3 m_emitRateLon;	// +0x0C
	Vector3 m_emitRateLat;	// +0x18
	Vector3 m_emitRateLin;	// +0x24
	Vector3 m_emitRateCom;	// +0x30
	Vector2 m_rotVelInit;	// +0x3C
	Vector2 m_linVelInit;	// +0x44
	Vector2 m_velGainLatOut;	// +0x4C
	Vector2 m_velGainLatIn;	// +0x54
	Vector2 m_velGainLonOut;	// +0x5C
	Vector2 m_velGainLonIn;	// +0x64
	Vector2 m_velAddY;	// +0x6C
	Vector2 m_velGainLinY;	// +0x74
	Vector2 m_velGainLatY;	// +0x7C
	Vector2 m_velGainLonY;	// +0x84
	Vector2 m_velGainComY;	// +0x8C
	Vector2 m_velAddXR;	// +0x94
	Vector2 m_velAddXL;	// +0x9C
	Vector2 m_velAddZF;	// +0xA4
	Vector2 m_velAddZR;	// +0xAC
};

// name: string - the values in the table "Units" of a dirt type, read in 0x46daf0
struct DirtUnit
{
	Vector2 m_size;					// +0x00
	Vector2 m_grow;					// +0x08
	float m_angleSpeed;				// +0x10
	Vector2 m_angleSpeedVelGain;	// +0x14
};

// name: string - the values in the table "Rows" of a surface type, read in 0x479240
struct SurfaceRow
{
	Vector2 m_size;					// +0x00
	Vector2 m_damping;				// +0x08
	float m_angleSpeed;				// +0x10
	Vector2 m_angleSpeedVelGain;	// +0x14
};

enum
{
	NUM_DIRT_TYPES = 4,			// name: inferred - loop of 0x46daf0
	NUM_DIRT_UNITS = 4,
	NUM_SURFACE_TYPES = 8,		// name: inferred - loop of 0x479240
	NUM_SURFACE_ROWS = 4
};

// name: inferred - triangle that turns while it falls, 0x46ca80 makes them with g_glassSize, g_glassAngleSpeed and g_glassLife
struct GlassPiece
{
	Vector3 m_position;		// +0x00
	float m_halfWidth;		// +0x0C
	Vector3 m_velocity;		// +0x10
	float m_halfHeight;		// +0x1C
	Quaternion m_rotation;	// +0x20
	Vector3 m_angleSpeed;	// +0x30
	int m_startStep;		// +0x3C, compared with ParticleRenderer::m_numSteps
	float m_startAge;		// +0x40, seconds
	float m_life;			// +0x44
};

struct GlassVertex
{
	Vector3 m_position;	// +0x0
	DWORD m_color;		// +0xC
};

// name: inferred - thrown by a contact, flies under g_sparkGravity until its life is over
struct Spark
{
	Vector3 m_position;	// +0x00, where it started
	int m_unkC;			// +0x0C, place in the texture, see 0x4771a0
	Vector3 m_velocity;	// +0x10
	int m_step;			// +0x1C, number of the step in which it started
	float m_time;		// +0x20, seconds before that
	float m_life;		// +0x24
	float m_size;		// +0x28
	Color m_color;		// +0x2C
	int m_unk30[4];		// +0x30
};

// name: inferred - a spark at this moment, 0x4771a0 makes a strip along its way from it
struct ParticleStrip
{
	Vector3 m_position;	// +0x00
	float m_size;		// +0x0C
	Vector3 m_velocity;	// +0x10
	DWORD m_color;		// +0x1C
	Vector3 m_gravity;	// +0x20
	int m_unk2C;		// +0x2C, place in the texture, see 0x4771a0
	float m_age;		// +0x30
	int m_unk34;		// +0x34
};

bool EmitWheelParticle(const ParticleType &type, int detail, CarWheel *wheel, Car *car, bool surface, Vector3 *position, Vector3 *velocity);	// 0x00478390

extern ParticlePool<Spark> g_sparks;			// 0x006c0474
extern ParticlePool<GlassPiece> g_glassPieces;	// 0x006c0480

ConfigRegistry *LoadEffectParameters(bool reload);
void DrawGlass(const CameraView *view);	// 0x0046d3d0
void DrawParticleStrips(const CameraView *view);	// 0x0046c850
void DrawStripVertices(const ParticleStrip *strips, int count, const CameraView *view);	// 0x004771a0, name: inferred - contains inline assembly
void UpdateParticleRandoms();
void InitDirtParticles(const char *fileName);
void InitSurfaceTypes(const char *fileName);
void InitWaterParticles();
void InitExhaustParticles();
void InitSurfaceParticles();

// name: inferred - the names of the values are the ones in the file, their bounds are cubes
extern float g_particleSizeScale;		// 0x006b10f0, a particle is drawn up to a distance of its size times this
extern float g_particleFarDistance;		// 0x006b10f4
extern float g_particleNearDistance;	// 0x006b10f8
extern unsigned int g_numParticleSprites;	// 0x006b10fc
extern Vector4 g_particleViewPlane;		// 0x006c2ae0, gives the distance from the camera
extern Array<ParticleSprite> g_particleSprites;	// 0x006c2af0, 0x4764d0 makes place for 4096
extern Array<float> g_particleDistances;		// 0x006c2afc
extern int g_dirtLoaded;			// 0x006c000c
extern char g_dirtFileName[256];	// 0x006b0ee0, length not proven
extern ParticleType g_dirtTypes[NUM_DIRT_TYPES];	// 0x006c0490
extern DirtUnit g_dirtUnits[NUM_DIRT_TYPES][NUM_DIRT_UNITS];	// 0x006c0760
extern int g_surfacesLoaded;		// 0x006c0014
extern char g_surfaceFileName[256];	// 0x006b1100, length not proven
extern ParticleType g_surfaceTypes[NUM_SURFACE_TYPES];	// 0x006c2b18
extern SurfaceRow g_surfaceRows[NUM_SURFACE_TYPES][NUM_SURFACE_ROWS];	// 0x006c30b8
extern float g_dirtDamping;	// 0x0068bd4c, name: inferred - what is left of the speed of the dirt after a step, see 0x46e0c0
extern Bounds g_dirtBounds;	// 0x006c0920
extern int g_unk6C09D4;	// 0x006c09d4
extern float g_unk6C09D8;	// 0x006c09d8
extern const char *g_effectParameterFile;	// 0x0068bd50
extern ConfigRegistry *g_effectParameters;	// 0x006c0010
extern Vector2 g_waterEmitSpeed;	// 0x006c0948
extern float g_waterEmitPosX;	// 0x006c0950
extern Vector2 g_waterEmitPosZ;	// 0x006c0954
extern Vector2 g_waterFollowCar;	// 0x006c095c
extern Vector2 g_waterSplashVelX;	// 0x006c0964
extern Vector2 g_waterSplashVelY;	// 0x006c096c
extern Vector2 g_waterSize;	// 0x006c0974
extern Vector2 g_waterGrow;	// 0x006c097c
extern Vector2 g_waterLife;	// 0x006c0984
extern Vector3 g_waterColor;	// 0x006c098c
extern Vector2 g_waterAlpha;	// 0x006c0998
extern float g_waterFadePeak;	// 0x006c09a0
extern Bounds g_waterBounds;	// 0x006c09ac
extern float g_exhaustPropability;	// 0x006c09dc
extern Vector2 g_exhaustLife;	// 0x006c09e0
extern float g_exhaustAnglespeed;	// 0x006c09e8
extern Vector2 g_exhaustSize;	// 0x006c09ec
extern Vector2 g_exhaustGrow;	// 0x006c09f4
extern float g_fireStart;	// 0x006c0a00
extern int g_fireAmount;	// 0x006c0a04
extern int g_fireIterations;	// 0x006c0a08
extern float g_fireRadius;	// 0x006c0a0c
extern Vector3 g_fireOffset;	// 0x006c0a10
extern Vector2 g_fireSizePerRadius;	// 0x006c0a1c
extern Vector2 g_fireVelocityY;	// 0x006c0a24
extern float g_fireLifePower;	// 0x006c0a2c
extern float g_fireAlpha;	// 0x006c0a30
extern Vector2 g_fireAngleSpeed;	// 0x006c0a34
extern Vector2 g_fireLife;	// 0x006c0a3c
extern float g_fireGrow;	// 0x006c0a44
extern Bounds g_exhaustBounds;	// 0x006c0a48
extern Bounds g_surfaceBounds;	// 0x006c3438

// name: inferred - draws the particle systems of a scene
class ParticleRenderer
{
public:
	ParticleRenderer();
	void Add(ParticleSystem *system);
	void Remove(ParticleSystem *system);
	void Update(int timeStep);
	void ChooseDetail();	// 0x00475ff0
	void Init();
	void FindVisible(const CameraView *view, const Car *hiddenCar);
	void Draw(const CameraView *view, Material *material, float nearDistance, const Car *hiddenCar);
	void DrawSprites(const CameraView *view);	// 0x004767a0
	void DrawSpecial();
	void DrawStrips(const CameraView *view);

	int m_initialized;		// +0x00
	PointerList<ParticleSystem *> m_unk4;		// +0x04, Update moves these
	PointerList<ParticleSystem *> m_systems;	// +0x10, these are drawn
	int m_timeLeft;			// +0x1C, milliseconds
	float m_unk20;			// +0x20, seconds up to the next step
	float m_unk24;			// +0x24, the same as part of a step
	float m_stepTime;		// +0x28
	int m_numSteps;			// +0x2C
};

void DrawParticleSprites(int count, const ParticleSprite *sprites);

extern const float g_particleTexturePlaces[17];	// 0x0068bd58, the texture has 16 x 16 parts
extern ParticleRenderer g_particleRenderer;	// 0x006c022c
extern float g_particleRandoms[32];			// 0x006b0ff0, 0 to 1
extern float g_particleSignedRandoms[32];	// 0x006b1070, -1 to 1
extern DrawCall g_particleDrawCall;		// 0x00694c04
extern DrawCall g_unk694C38;			// 0x00694c38, triangle strips with the same vertices
extern Vector2 g_particleTurns[1024];	// 0x006c0ad8, cosine and sine
extern Vector3 g_particleViewX;			// 0x006c0ab0, the right side of the camera
extern Vector3 g_particleViewY;			// 0x006c0abc
extern Vector3 g_particleViewPosition;	// 0x006c0ac8, 0x476600 copies the position of the camera

#endif
