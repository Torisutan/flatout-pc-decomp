// Particles of the effects.
// File name: string - "DirtParticleSystem" and "SurfaceParticleSystem" in the functions 0x46daf0 and 0x479240.
#include "ParticleSystem.h"
#include "RadixSort.h"
#include "Camera.h"
#include "Car.h"
#include "DebrisParticles.h"
#include "DynamicObject.h"
#include "Material.h"
#include "ConfigRegistry.h"
#include "LuaTable.h"
#include "Random.h"
#include "Setup.h"
#include "VectorTools.h"
#include <malloc.h>

const char *g_effectParameterFile = "data/particle/effectparams.txt";
ConfigRegistry *g_effectParameters;

float g_particleSizeScale;
float g_particleFarDistance;
float g_particleNearDistance;
unsigned int g_numParticleSprites;
DrawCall g_particleDrawCall;
DrawCall g_unk694C38;
Vector3 g_particleViewX;
Vector3 g_particleViewY;
Vector3 g_particleViewPosition;
Vector2 g_particleTurns[1024];
Vector4 g_particleViewPlane;
Array<ParticleSprite> g_particleSprites;
Array<float> g_particleDistances;
ParticlePool<Spark> g_sparks(384);
ParticlePool<GlassPiece> g_glassPieces(256);
static Material s_glassMaterial;
static DrawCall s_glassCall;
const float g_particleTexturePlaces[17] =
{
	0.0f, 0.0625f, 0.125f, 0.1875f, 0.25f, 0.3125f, 0.375f, 0.4375f, 0.5f,
	0.5625f, 0.625f, 0.6875f, 0.75f, 0.8125f, 0.875f, 0.9375f, 1.0f
};
ParticleRenderer g_particleRenderer;
float g_particleRandoms[32];
float g_particleSignedRandoms[32];
int g_dirtLoaded;
char g_dirtFileName[256];
ParticleType g_dirtTypes[NUM_DIRT_TYPES];
DirtUnit g_dirtUnits[NUM_DIRT_TYPES][NUM_DIRT_UNITS];
int g_surfacesLoaded;
char g_surfaceFileName[256];
ParticleType g_surfaceTypes[NUM_SURFACE_TYPES];
SurfaceRow g_surfaceRows[NUM_SURFACE_TYPES][NUM_SURFACE_ROWS];
Bounds g_dirtBounds;		// 0x006c0920
Vector2 g_waterEmitSpeed;
float g_waterEmitPosX;
Vector2 g_waterEmitPosZ;
Vector2 g_waterFollowCar;
Vector2 g_waterSplashVelX;
Vector2 g_waterSplashVelY;
Vector2 g_waterSize;
Vector2 g_waterGrow;
Vector2 g_waterLife;
Vector3 g_waterColor;
Vector2 g_waterAlpha;
float g_waterFadePeak;
Bounds g_waterBounds;
int g_unk6C09D4;
float g_unk6C09D8;
float g_exhaustPropability;
Vector2 g_exhaustLife;
float g_exhaustAnglespeed;
Vector2 g_exhaustSize;
Vector2 g_exhaustGrow;
float g_fireStart;
int g_fireAmount;
int g_fireIterations;
float g_fireRadius;
Vector3 g_fireOffset;
Vector2 g_fireSizePerRadius;
Vector2 g_fireVelocityY;
float g_fireLifePower;
float g_fireAlpha;
Vector2 g_fireAngleSpeed;
Vector2 g_fireLife;
float g_fireGrow;
Bounds g_exhaustBounds;
Bounds g_surfaceBounds;

// FUNCTION: FLATOUT 0x00469b10
// name: inferred - constructor, called by the constructor of the car
DebrisParticleSystem::DebrisParticleSystem() : m_particles(256), m_unk64(256)
{
	m_car = NULL;
	m_type = 1;
	Reset();
	m_particles.m_count = 0;
	m_unk64.m_count = 0;
	m_position = Vector3(0.0f, 0.0f, 0.0f);
	m_unk3C = 3;
}

// FUNCTION: FLATOUT 0x0046a9f0
// name: inferred - the bounds follow the car
void DebrisParticleSystem::UpdateBounds()
{
	if (m_car)
	{
		m_position.x = m_car->m_body.m_matrix.m[3][0];
		m_position.y = m_car->m_body.m_matrix.m[3][1];
		m_position.z = m_car->m_body.m_matrix.m[3][2];
	}
	SetBounds(g_debrisBounds, m_position);
	m_numParticles = m_particles.m_count;
}

// FUNCTION: FLATOUT 0x0046aa30
// name: inferred - adds a sprite for every particle that can be seen
void DebrisParticleSystem::Draw(int a)
{
	float step = g_particleRenderer.m_unk24;
	float time = g_particleRenderer.m_unk20;
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float nearDistance = g_particleNearDistance;
	float farDistance = g_particleFarDistance;
	float *distances = &g_particleDistances[0];
	DebrisParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		Vector3 position;
		position.SetScaledSum(particle->m_velocity, -step, particle->m_position);
		float distance = g_particleViewPlane.x * position.x + g_particleViewPlane.y * position.y + g_particleViewPlane.z * position.z + g_particleViewPlane.w;
		if (distance > nearDistance)
		{
			float maxDistance = g_particleSizeScale * particle->m_size;
			if (!(maxDistance < farDistance))
				maxDistance = farDistance;
			if (distance < maxDistance)
			{
				distances[numSprites] = distance;
				sprite->m_size = particle->m_size;
				sprite->m_angle = (unsigned short)(particle->m_angle - particle->m_angleSpeed * step) & 1023;
				unsigned char alpha = particle->m_color.m_alpha;
				sprite->m_color = (alpha - (int)((particle->m_time - time) / particle->m_life * alpha)) << 24 | (particle->m_color.m_value & 0xFFFFFF);
				sprite->m_unk10 = particle->m_unkC;
				sprite->m_position = position;
				sprite++;
				numSprites++;
			}
		}
		particle++;
	}
	m_numDrawn += numSprites - g_numParticleSprites;
	g_numParticleSprites = numSprites;
}

// FUNCTION: FLATOUT 0x0046b2e0
// name: inferred - see ThrowSplinters, the place lies a little inside the car
void DebrisParticleSystem::AddSplinters(Car *car, const Contact &contact)
{
	Vector3 position = contact.m_position * 0.85f;
	Vector3 normal = contact.m_normal;
	ThrowSplinters(this, car, position, normal, contact.m_unk18.Length(), contact.m_strength * car->m_body.m_inverseMass);
}

// FUNCTION: FLATOUT 0x0046c720
// name: inferred - draws the particles of the second pool at once
void DebrisParticleSystem::Unk18(int a, const Vector3 &viewX, const Vector3 &viewY)
{
	float step = g_particleRenderer.m_unk24;
	float time = g_particleRenderer.m_unk20;
	int count = m_unk64.m_count;
	if (count > 0)
	{
		DebrisParticle *particle = m_unk64.m_particles;
		// the exe reserves 0x38 bytes for each particle, twice the size of a sprite; inferred - the size was taken over from DrawParticleStrips
		ParticleSprite *sprites = (ParticleSprite *)_alloca(count * sizeof(ParticleStrip));
		ParticleSprite *sprite = sprites;
		for (int i = count; i != 0; i--)
		{
			float age = particle->m_time - time;
			float left = (particle->m_life - age) / particle->m_life;
			Vector3 position = particle->m_position;
			position -= particle->m_velocity * step;
			sprite->m_position = position;
			sprite->m_size = (left * left * left * 0.9f + 0.1f) * particle->m_size;
			sprite->m_angle = (unsigned short)(particle->m_angle - particle->m_angleSpeed * age) & 1023;
			sprite->m_color = (int)(particle->m_color.m_alpha * left) << 24 | (particle->m_color.m_value & 0xFFFFFF);
			sprite->m_unk10 = particle->m_unkC;
			particle++;
			sprite++;
		}
		DrawParticleSprites(count, sprites);
	}
}

// FUNCTION: FLATOUT 0x0046c850
// name: inferred - moves the sparks to where they are now and draws those within 50 meters; the old ones are removed
void DrawParticleStrips(const CameraView *view)
{
	int count = g_sparks.m_count;
	if (count <= 0)
		return;
	ParticleStrip *strips = (ParticleStrip *)_alloca(count * sizeof(ParticleStrip));
	int numStrips = count;
	float stepTime = g_particleRenderer.m_stepTime;
	float offset = stepTime - g_particleRenderer.m_unk20;
	ParticleStrip *strip = strips;
	Spark *spark = g_sparks.m_particles;
	for (int i = count; i != 0; i--)
	{
		float age = (g_particleRenderer.m_numSteps - spark->m_step) * stepTime + spark->m_time + offset;
		if (*(int *)&age < *(int *)&spark->m_life)
		{
			Vector3 distance = spark->m_position - *(const Vector3 *)view->m_matrix.m[3];
			if (distance.LengthSquared() < 2500.0f)
			{
				float share = age / spark->m_life;
				Vector3 gravity(0.0f, g_sparkGravity, 0.0f);
				strip->m_unkC = spark->m_unk28;
				strip->m_velocity = gravity * age + spark->m_velocity;
				strip->m_position = spark->m_velocity * age + spark->m_position + gravity * 0.5f * (age * age);
				strip->m_age = age;
				strip->m_gravity = gravity;
				unsigned char alpha = spark->m_color.m_alpha;
				strip->m_color = (alpha - (int)(share * share * alpha)) << 24 | (spark->m_color.m_value & 0xFFFFFF);
				strip->m_size = spark->m_size;
				strip++;
			}
			else
				numStrips--;
			spark++;
		}
		else
		{
			g_sparks.Remove(spark);
			numStrips--;
		}
	}
	if (numStrips > 0)
		DrawStripVertices(strips, numStrips, view);
}

// FUNCTION: FLATOUT 0x0046d3d0
// name: inferred - draws the pieces of broken glass and removes the old ones, "Glass..." are the names of their values in the effect file
void DrawGlass(const CameraView *view)
{
	int count = g_glassPieces.m_count;
	if (count == 0)
		return;

	s_glassMaterial.m_texture = NULL;
	s_glassMaterial.m_unk50 = Vector4(0.0f, 0.0f, 0.0f, 0.0f);
	s_glassMaterial.m_unk20 = Vector4(0.0f, 0.0f, 0.0f, 0.0f);
	s_glassMaterial.m_flags = 1;
	s_glassMaterial.m_unk14 = 3;
	s_glassMaterial.m_unk18 = 0;
	s_glassCall.m_material = &s_glassMaterial;
	s_glassCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE;
	s_glassCall.m_vertexSize = sizeof(GlassVertex);
	s_glassCall.m_primitiveType = D3DPT_TRIANGLELIST;
	s_glassCall.m_vertexBuffer = g_displayAdapter->GetDynamicVertexBuffer(D3DFVF_XYZ | D3DFVF_DIFFUSE, sizeof(GlassVertex));
	s_glassCall.m_indexBuffer = NULL;
	s_glassMaterial.m_shader = g_renderDevice->GetShader(16);
	g_displayAdapter->BeginMaterial(s_glassCall.m_material);
	g_displayAdapter->BeginPass(0);

	Vector3 viewPosition = *(const Vector3 *)view->m_worldMatrix.m[3];
	float stepTime = g_particleRenderer.m_stepTime;
	float offset = stepTime - g_particleRenderer.m_unk20;
	int step = g_particleRenderer.m_numSteps;
	GlassPiece *piece = g_glassPieces.m_particles;
	VertexBuffer *vertexBuffer = s_glassCall.m_vertexBuffer;
	while (count != 0)
	{
		int number = count;
		if (number > 341)
			number = 341;
		int numFree = vertexBuffer->m_freeVertices / 3;
		if (numFree < number && numFree >= 2)
			number = numFree;
		GlassVertex *target = (GlassVertex *)vertexBuffer->Lock(number * 3 * sizeof(GlassVertex));
		if (target)
		{
			for (int i = 0; i < number; i++)
			{
				float age = (step - piece->m_startStep) * stepTime + piece->m_startAge + offset;
				if (*(int *)&age < *(int *)&piece->m_life)
				{
					Quaternion rotation;
					rotation.x = piece->m_rotation.x;
					rotation.y = piece->m_rotation.y;
					rotation.z = piece->m_rotation.z;
					rotation.w = piece->m_rotation.w;
					float half = age * 0.5f;
					float x = (rotation.z * piece->m_angleSpeed.y + rotation.w * piece->m_angleSpeed.x - rotation.y * piece->m_angleSpeed.z) * half;
					float y = (rotation.x * piece->m_angleSpeed.z + rotation.w * piece->m_angleSpeed.y - rotation.z * piece->m_angleSpeed.x) * half;
					float z = (rotation.y * piece->m_angleSpeed.x - rotation.x * piece->m_angleSpeed.y + rotation.w * piece->m_angleSpeed.z) * half;
					float w = (-(rotation.x * piece->m_angleSpeed.x) - rotation.y * piece->m_angleSpeed.y - rotation.z * piece->m_angleSpeed.z) * half;
					rotation.x += x;
					rotation.y += y;
					rotation.z += z;
					rotation.w += w;
					float scale = 1.0f / sqrtf(rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z + rotation.w * rotation.w);
					rotation.x *= scale;
					rotation.y *= scale;
					rotation.z *= scale;
					rotation.w *= scale;
					Matrix matrix;
					matrix.SetFromQuaternion(rotation);
					Vector3 right = *(const Vector3 *)matrix.m[0] * piece->m_halfWidth;
					Vector3 up = *(const Vector3 *)matrix.m[1] * piece->m_halfHeight;
					Vector3 position = piece->m_position + piece->m_velocity * age;
					position.y -= age * age * 4.0f;
					GlassVertex vertices[3];
					vertices[0].m_position = position + up;
					vertices[1].m_position = position - up + right;
					vertices[2].m_position = position - up - right;
					Vector3 direction = viewPosition - position;
					float square = direction.LengthSquared();
					if (square >= 1.0f)
						direction *= 1.0f / sqrtf(square);
					float shade = 1.0f - fabsf(((const Vector3 *)matrix.m[2])->Dot(direction));
					float shade2 = shade * shade;
					shade = shade2 * shade2 * shade * 0.8f + 0.2f;
					unsigned char value = (unsigned char)(unsigned int)(shade * 255.0f);
					DWORD color = (((((value << 8) | value) << 8) | value) << 8) | value;
					vertices[0].m_color = color;
					vertices[1].m_color = color;
					vertices[2].m_color = color;
					memcpy(target, vertices, sizeof(vertices));
					target += 3;
					piece++;
				}
				else
				{
					g_glassPieces.Remove(piece);
					memset(target, 0, 3 * sizeof(GlassVertex));
					target += 3;
				}
			}
			s_glassCall.m_numVertices = number * 3;
			s_glassCall.m_numPrimitives = number;
			s_glassCall.m_numIndices = 0;
			s_glassCall.m_firstVertex = vertexBuffer->m_firstVertex;
			s_glassCall.m_unk20 = 0;
			vertexBuffer->Unlock();
			g_displayAdapter->Draw(&s_glassCall, 0);
		}
		count -= number;
	}
	g_displayAdapter->EndMaterial();
}

// FUNCTION: FLATOUT 0x0046da30
// name: string - constructor of DirtParticleSystem, see the class
DirtParticleSystem::DirtParticleSystem() : m_particles(256)
{
	m_type = 2;
	Reset();
	m_unk3C = 1;
}

// FUNCTION: FLATOUT 0x0046daf0
// name: inferred - reads the types of dirt from a script, only once for the same file
void InitDirtParticles(const char *fileName)
{
	if (g_dirtLoaded && !stricmp(fileName, g_dirtFileName))
		return;
	g_dirtLoaded = 1;
	strcpy(g_dirtFileName, fileName);
	LuaState lua("unnamed");
	lua.RunFile(g_dirtFileName, 0);
	for (int i = 0; i < NUM_DIRT_TYPES; i++)
	{
		LuaStackGuard guard(lua.m_state);
		LuaValue type = lua["DirtParticleSystem"][i + 1];
		g_dirtTypes[i].m_propability = type.GetFloat("Propability");
		g_dirtTypes[i].m_lifeTime = type.GetVector2("LifeTime");
		g_dirtTypes[i].m_emitRateLon = type.GetVector3("EmitRateLon");
		g_dirtTypes[i].m_emitRateLat = type.GetVector3("EmitRateLat");
		g_dirtTypes[i].m_emitRateLin = type.GetVector3("EmitRateLin");
		g_dirtTypes[i].m_emitRateCom = type.GetVector3("EmitRateCom");
		g_dirtTypes[i].m_rotVelInit = type.GetVector2("RotVelInit");
		g_dirtTypes[i].m_linVelInit = type.GetVector2("LinVelInit");
		g_dirtTypes[i].m_velGainLatOut = type.GetVector2("VelGainLatOut");
		g_dirtTypes[i].m_velGainLatIn = type.GetVector2("VelGainLatIn");
		g_dirtTypes[i].m_velGainLonOut = type.GetVector2("VelGainLonOut");
		g_dirtTypes[i].m_velGainLonIn = type.GetVector2("VelGainLonIn");
		g_dirtTypes[i].m_velAddY = type.GetVector2("VelAddY");
		g_dirtTypes[i].m_velGainLinY = type.GetVector2("VelGainLinY");
		g_dirtTypes[i].m_velGainLatY = type.GetVector2("VelGainLatY");
		g_dirtTypes[i].m_velGainLonY = type.GetVector2("VelGainLonY");
		g_dirtTypes[i].m_velGainComY = type.GetVector2("VelGainComY");
		g_dirtTypes[i].m_velAddXR = type.GetVector2("VelAddXR");
		g_dirtTypes[i].m_velAddXL = type.GetVector2("VelAddXL");
		g_dirtTypes[i].m_velAddZF = type.GetVector2("VelAddZF");
		g_dirtTypes[i].m_velAddZR = type.GetVector2("VelAddZR");
		for (int j = 0; j < NUM_DIRT_UNITS; j++)
		{
			LuaStackGuard rowGuard(lua.m_state);
			LuaValue row = type["Units"][j + 1];
			DirtUnit &unit = g_dirtUnits[i][j];
			unit.m_size = row.GetVector2("Size");
			unit.m_grow = row.GetVector2("Grow");
			unit.m_angleSpeed = row.GetFloat("AngleSpeed");
			unit.m_angleSpeedVelGain = row.GetVector2("AngleSpeedVelGain");
		}
	}
	g_dirtBounds.m_min = Vector3(-50.0f, -50.0f, -50.0f);
	g_dirtBounds.m_max = Vector3(50.0f, 50.0f, 50.0f);
	g_dirtBounds.m_center = Vector3(0.0f, 0.0f, 0.0f);
	g_dirtBounds.m_radius = (g_dirtBounds.m_min - g_dirtBounds.m_max).Length() * 0.5f;
}

// FUNCTION: FLATOUT 0x0046e090
// name: inferred - removes all particles
void DirtParticleSystem::Reset()
{
	ParticleSystem::Reset();
	m_particles.m_count = 0;
	m_position = Vector3(0.0f, 0.0f, 0.0f);
}

// FUNCTION: FLATOUT 0x0046e660
// name: inferred - moves the bounds to the position of the system
void DirtParticleSystem::UpdateBounds()
{
	SetBounds(g_dirtBounds, m_position);
	m_numParticles = m_particles.m_count;
}

// FUNCTION: FLATOUT 0x0046e680
// name: inferred - adds a sprite for every particle that can be seen
void DirtParticleSystem::Draw(int a)
{
	float step = g_particleRenderer.m_unk24;
	float time = g_particleRenderer.m_unk20;
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float *distances = &g_particleDistances[0];
	SmokeParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		Vector3 position;
		position.SetScaledSum(particle->m_velocity, -step, particle->m_position);
		float distance = g_particleViewPlane.x * position.x + g_particleViewPlane.y * position.y + g_particleViewPlane.z * position.z + g_particleViewPlane.w;
		if (distance > g_particleNearDistance)
		{
			float maxDistance = g_particleSizeScale * particle->m_size;
			if (!(maxDistance < g_particleFarDistance))
				maxDistance = g_particleFarDistance;
			if (distance < maxDistance)
			{
				distances[numSprites] = distance;
				sprite->m_angle = (unsigned short)(particle->m_angle - particle->m_angleSpeed * step) & 1023;
				sprite->m_size = particle->m_size - particle->m_grow * step;
				Color color = particle->m_color;
				color.m_alpha = 255 - (int)((particle->m_time - time) / particle->m_life * 255.0f);
				sprite->m_color = color.m_value;
				sprite->m_unk10 = particle->m_unkC;
				sprite->m_position = position;
				sprite++;
				numSprites++;
			}
		}
		particle++;
	}
	m_numDrawn += numSprites - g_numParticleSprites;
	g_numParticleSprites = numSprites;
}

// FUNCTION: FLATOUT 0x0046ec70
// name: inferred - reads the values of the water
void InitWaterParticles()
{
	ConfigRegistry *parameters = LoadEffectParameters(false);
	float size = parameters->Find("DustBoundSize")->m_float[0];
	g_waterBounds.m_min = Vector3(-size, -size, -size);
	g_waterBounds.m_max = Vector3(size, size, size);
	g_waterBounds.m_center = Vector3(0.0f, 0.0f, 0.0f);
	g_waterBounds.m_radius = (g_waterBounds.m_min - g_waterBounds.m_max).Length() * 0.5f;
	g_waterEmitSpeed = parameters->Find("WaterEmitSpeed")->GetVector2();
	g_waterEmitPosX = parameters->Find("WaterEmitPosX")->m_float[0];
	g_waterEmitPosZ = parameters->Find("WaterEmitPosZ")->GetVector2();
	g_waterFollowCar = parameters->Find("WaterFollowCar")->GetVector2();
	g_waterSplashVelX = parameters->Find("WaterSplashVelX")->GetVector2();
	g_waterSplashVelY = parameters->Find("WaterSplashVelY")->GetVector2();
	g_waterSize = parameters->Find("WaterSize")->GetVector2();
	g_waterGrow = parameters->Find("WaterGrow")->GetVector2();
	g_waterLife = parameters->Find("WaterLife")->GetVector2();
	g_waterColor = parameters->Find("WaterColor")->GetVector3();
	g_waterAlpha = parameters->Find("WaterAlpha")->GetVector2();
	g_waterFadePeak = parameters->Find("WaterFadePeak")->m_float[0];
}

// FUNCTION: FLATOUT 0x0046eea0
// name: inferred - removes all particles and stops the emitters
void WaterParticleSystem::Reset()
{
	ParticleSystem::Reset();
	m_particles.m_count = 0;
	m_position = Vector3(0.0f, 0.0f, 0.0f);
	for (int i = 0; i < 4; i++)
	{
		m_emitters[i].m_position = Vector3(0.0f, 0.0f, 0.0f);
		m_emitters[i].m_time = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x0046ef20
// name: inferred - moves the particles and removes the old ones
void WaterParticleSystem::Update(float time)
{
	float fall = time * time * 9.81f;
	SmokeParticle *particle = m_particles.m_particles;
	for (int i = m_particles.m_count; i != 0; i--)
	{
		particle->m_time += time;
		if (particle->m_time < particle->m_life)
		{
			Vector3 velocity = particle->m_velocity * 0.975f;
			velocity.y -= fall * particle->m_weight;
			particle->m_velocity = velocity;
			particle->m_position += velocity;
			particle->m_angle += particle->m_angleSpeed;
			particle->m_size += particle->m_grow;
			particle++;
		}
		else
			m_particles.Remove(particle);
	}
	m_emitters[0].Update(time);
	m_emitters[1].Update(time);
	m_emitters[2].Update(time);
	m_emitters[3].Update(time);
}

// FUNCTION: FLATOUT 0x0046f0a0
// name: inferred - moves the bounds to the position of the system
void WaterParticleSystem::UpdateBounds()
{
	SetBounds(g_waterBounds, m_position);
	m_numParticles = m_particles.m_count;
}

// FUNCTION: FLATOUT 0x0046f0c0
// name: inferred - adds a sprite for every particle that can be seen
void WaterParticleSystem::Draw(int a)
{
	float time = g_particleRenderer.m_unk20;
	float step = g_particleRenderer.m_unk24;
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float nearDistance = g_particleNearDistance;
	float farDistance = g_particleFarDistance;
	SmokeParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		Vector3 position;
		position.SetScaledSum(particle->m_velocity, -step, particle->m_position);
		float distance = g_particleViewPlane.x * position.x + g_particleViewPlane.y * position.y + g_particleViewPlane.z * position.z + g_particleViewPlane.w;
		if (distance > nearDistance)
		{
			if (distance < farDistance)
			{
				g_particleDistances[numSprites] = distance;
				sprite->m_angle = (unsigned short)(particle->m_angle - particle->m_angleSpeed * step) & 1023;
				sprite->m_size = particle->m_size - particle->m_grow * step;
				float peak = particle->m_fadePeak * particle->m_life;
				float age = particle->m_time - time;
				int alpha;
				if (age < peak)
					alpha = (int)(particle->m_color.m_alpha / peak * age);
				else
				{
					int fade = (int)((age - peak) * particle->m_color.m_alpha / (particle->m_life - peak));
					alpha = particle->m_color.m_alpha - fade;
				}
				sprite->m_color = alpha << 24 | (particle->m_color.m_value & 0xFFFFFF);
				sprite->m_unk10 = particle->m_unkC;
				sprite->m_position = position;
				sprite++;
				numSprites++;
			}
		}
		particle++;
	}
	m_numDrawn += numSprites - g_numParticleSprites;
	g_numParticleSprites = numSprites;
}

// FUNCTION: FLATOUT 0x00471090
// name: inferred - constructor
ExhaustParticleSystem::ExhaustParticleSystem() : m_particles(128), m_fires(128)
{
	m_car = NULL;
	m_type = 4;
	Reset();
	m_particles.m_count = 0;
	m_fires.m_count = 0;
	m_position = Vector3(0.0f, 0.0f, 0.0f);
	m_unk7C = 0;
	m_unk3C = 10;
}

// FUNCTION: FLATOUT 0x00471170
// name: inferred - reads the values of the exhaust and the fire
void InitExhaustParticles()
{
	ConfigRegistry *parameters = LoadEffectParameters(false);
	float size = parameters->Find("ExhaustBoundSize")->m_float[0];
	g_exhaustBounds.m_min = Vector3(-size, -size, -size);
	g_exhaustBounds.m_max = Vector3(size, size, size);
	g_exhaustBounds.m_center = Vector3(0.0f, 0.0f, 0.0f);
	g_exhaustBounds.m_radius = (g_exhaustBounds.m_min - g_exhaustBounds.m_max).Length() * 0.5f;
	g_unk6C09D4 = 1;
	g_unk6C09D8 = 0.5f;
	g_exhaustPropability = parameters->Find("ExhaustPropability")->m_float[0];
	g_exhaustLife = parameters->Find("ExhaustLife")->GetVector2();
	g_exhaustAnglespeed = parameters->Find("ExhaustAnglespeed")->m_float[0];
	g_exhaustSize = parameters->Find("ExhaustSize")->GetVector2();
	g_exhaustGrow = parameters->Find("ExhaustGrow")->GetVector2();
	g_fireStart = parameters->Find("FireStart")->m_float[0];
	g_fireIterations = parameters->Find("FireIterations")->m_int;
	g_fireRadius = parameters->Find("FireRadius")->m_float[0];
	g_fireOffset = parameters->Find("FireOffset")->GetVector3();
	g_fireSizePerRadius = parameters->Find("FireSizePerRadius")->GetVector2();
	g_fireVelocityY = parameters->Find("FireVelocityY")->GetVector2();
	g_fireLifePower = parameters->Find("FireLifePower")->m_float[0];
	g_fireAlpha = parameters->Find("FireAlpha")->m_float[0];
	g_fireAngleSpeed = parameters->Find("FireAngleSpeed")->GetVector2();
	g_fireLife = parameters->Find("FireLife")->GetVector2();
	g_fireGrow = parameters->Find("FireGrow")->m_float[0];
	g_fireAmount = parameters->Find("FireAmount")->m_int;
}

// FUNCTION: FLATOUT 0x00471410
// name: inferred - moves the particles and removes the old ones
void ExhaustParticleSystem::Update(float time)
{
	ExhaustParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		particle->m_time += time;
		if (particle->m_time < particle->m_life)
		{
			Vector3 velocity = particle->m_velocity;
			velocity = particle->m_targetVelocity * (1.0f - 0.9f) + velocity * 0.9f;
			velocity += particle->m_drift;
			particle->m_velocity = velocity;
			particle->m_position += velocity;
			particle->m_angle += particle->m_angleSpeed;
			particle->m_size += particle->m_grow;
			particle++;
		}
		else
			m_particles.Remove(particle);
	}
	ExhaustParticle *fire = m_fires.m_particles;
	for (unsigned int n = m_fires.m_count; n > 0; n--)
	{
		fire->m_time += time;
		if (fire->m_time < fire->m_life)
			fire++;
		else
			m_fires.Remove(fire);
	}
}

// FUNCTION: FLATOUT 0x00471590
// name: inferred - moves the bounds to the position of the system
void ExhaustParticleSystem::UpdateBounds()
{
	SetBounds(g_exhaustBounds, m_position);
	m_numParticles = m_particles.m_count;
}

// FUNCTION: FLATOUT 0x004715b0
// name: inferred - adds a sprite for every particle that can be seen
void ExhaustParticleSystem::Draw(int a)
{
	float step = g_particleRenderer.m_unk24;
	float time = g_particleRenderer.m_unk20;
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float nearDistance = g_particleNearDistance;
	float farDistance = g_particleFarDistance;
	float *distances = &g_particleDistances[0];
	ExhaustParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		Vector3 position;
		position.SetScaledSum(particle->m_velocity, -step, particle->m_position);
		float distance = g_particleViewPlane.x * position.x + g_particleViewPlane.y * position.y + g_particleViewPlane.z * position.z + g_particleViewPlane.w;
		if (distance > nearDistance + particle->m_size)
		{
			float maxDistance = g_particleSizeScale * particle->m_size;
			if (!(maxDistance < farDistance))
				maxDistance = farDistance;
			if (distance < maxDistance)
			{
				distances[numSprites] = distance;
				unsigned int alpha = particle->m_color.m_alpha;
				sprite->m_angle = (unsigned short)(particle->m_angle - particle->m_angleSpeed * step) & 1023;
				sprite->m_size = particle->m_size - particle->m_grow * step;
				float peak = particle->m_life * 0.1f;
				if (peak > particle->m_time)
					alpha = (unsigned int)((particle->m_time - time) / peak * alpha);
				else
					alpha = (unsigned int)((1.0f - (particle->m_time - time - peak) / (particle->m_life - peak)) * alpha);
				sprite->m_color = alpha << 24 | (particle->m_color.m_value & 0xFFFFFF);
				sprite->m_unk10 = particle->m_unkC;
				sprite->m_position = position;
				sprite++;
				numSprites++;
			}
		}
		particle++;
	}
	m_numDrawn += numSprites - g_numParticleSprites;
	g_numParticleSprites = numSprites;
}

// FUNCTION: FLATOUT 0x00476450
// name: inferred - loads the file with the values of all effects
ConfigRegistry *LoadEffectParameters(bool reload)
{
	if (g_effectParameters)
	{
		if (reload)
			g_effectParameters->Load(g_effectParameterFile);
	}
	else
	{
		g_effectParameters = new ConfigRegistry;
		g_effectParameters->Load(g_effectParameterFile);
	}
	return g_effectParameters;
}

// FUNCTION: FLATOUT 0x00475d00
// name: inferred - constructor, 0x6c022c is the only object
ParticleRenderer::ParticleRenderer() : m_unk4(64), m_systems(64)
{
	m_initialized = 0;
	m_timeLeft = 0;
	m_unk20 = 0.04f;
	m_unk24 = 1.0f;
	m_stepTime = 0.04f;
	m_numSteps = 0;
	UpdateParticleRandoms();
}

// FUNCTION: FLATOUT 0x00475d70
// name: inferred - new random numbers for the next particles
void UpdateParticleRandoms()
{
	for (int i = 0; i < 32; i++)
		g_particleRandoms[i] = GetRandomFloat();
	for (int j = 0; j < 32; j++)
		g_particleSignedRandoms[j] = GetRandomFloat() * 2.0f - 1.0f;
}

// FUNCTION: FLATOUT 0x00475e60
// name: inferred - puts a system behind those with the same or a lower type
void ParticleRenderer::Add(ParticleSystem *system)
{
	system->m_unk48 = 0;
	system->m_numDrawn = 0;
	system->m_unk50 = 999999999.0f;
	system->m_unk44 = 2;
	for (ParticleSystem **other = m_unk4.Begin(); other != m_unk4.End(); other++)
	{
		if ((*other)->m_type > system->m_type)
		{
			m_unk4.Insert(other, system);
			return;
		}
	}
	m_unk4.Add(system);
}

// FUNCTION: FLATOUT 0x00475fa0
// name: inferred - takes a system away
void ParticleRenderer::Remove(ParticleSystem *system)
{
	for (ParticleSystem **other = m_unk4.Begin(); other != m_unk4.End(); other++)
	{
		if (*other == system)
		{
			m_unk4.Erase(other);
			return;
		}
	}
}

// FUNCTION: FLATOUT 0x00476150
// name: inferred - moves the particles in steps of 40 milliseconds
void ParticleRenderer::Update(int timeStep)
{
	m_timeLeft += timeStep;
	if (m_timeLeft >= 40)
	{
		m_timeLeft -= 40;
		m_numSteps++;
		for (ParticleSystem **system = m_unk4.Begin(); system != m_unk4.End(); system++)
			(*system)->Update(0.04f);
	}
	m_unk20 = (40 - m_timeLeft) * 0.001f;
	m_unk24 = m_unk20 * 25.0f;
	UpdateParticleRandoms();
}

// FUNCTION: FLATOUT 0x00475ff0
// name: inferred - decides after drawing how much of each system is worked on: the nearest and last seen ones get all until 512 particles are reached
void ParticleRenderer::ChooseDetail()
{
	float keys[1024];
	unsigned int i;
	for (i = 0; i < m_unk4.GetCount(); i++)
		keys[i] = m_unk4[i]->m_unk50;
	RadixSort(keys, (void **)m_unk4.Begin(), m_unk4.GetCount(), 0);
	for (i = 0; i < m_unk4.GetCount(); i++)
		((unsigned int *)keys)[i] = m_unk4[i]->m_unk48;
	RadixSort((unsigned int *)keys, (void **)m_unk4.Begin(), m_unk4.GetCount(), 0);
	unsigned int numParticles = 0;
	ParticleSystem **next;
	for (next = m_unk4.Begin(); next != m_unk4.End(); next++)
	{
		ParticleSystem *system = *next;
		if (system->m_unk48 > 16)
			system->m_unk44 = system->m_unk48 <= 100;
		else if (*(int *)&system->m_unk50 < *(int *)&system->m_unk54)
		{
			system->m_unk44 = 2;
			if (system->m_numDrawn > 0 && system->m_unk3C & 1)
			{
				unsigned int count = numParticles + system->m_numParticles;
				if (count < 512 || numParticles == 0)
				{
					system->m_unk44 = 3;
					numParticles = count;
				}
			}
		}
		else
			system->m_unk44 = 1;
	}
	for (next = m_unk4.Begin(); next != m_unk4.End(); next++)
	{
		ParticleSystem *system = *next;
		system->m_unk48++;
		if (system->m_unk48 > 65535)
			system->m_unk48 = 65535;
		system->m_unk50 = 1.0e9f;
		system->m_numDrawn = 0;
	}
}

// FUNCTION: FLATOUT 0x004761c0
// name: inferred - lists the systems that the camera can see, without those of one car that have bit 3 of m_unk3C
void ParticleRenderer::FindVisible(const CameraView *view, const Car *hiddenCar)
{
	m_systems.Clear();
	const Matrix &matrix = view->m_worldMatrix;
	Matrix inverse;
	inverse.m[0][0] = matrix.m[0][0];
	inverse.m[1][0] = matrix.m[0][1];
	inverse.m[2][0] = matrix.m[0][2];
	inverse.m[0][1] = matrix.m[1][0];
	inverse.m[1][1] = matrix.m[1][1];
	inverse.m[2][1] = matrix.m[1][2];
	inverse.m[0][2] = matrix.m[2][0];
	inverse.m[1][2] = matrix.m[2][1];
	inverse.m[2][2] = matrix.m[2][2];
	inverse.m[0][3] = 0.0f;
	inverse.m[1][3] = 0.0f;
	inverse.m[2][3] = 0.0f;
	inverse.m[3][0] = -(matrix.m[0][0] * matrix.m[3][0] + matrix.m[0][1] * matrix.m[3][1] + matrix.m[0][2] * matrix.m[3][2]);
	inverse.m[3][1] = -(matrix.m[1][0] * matrix.m[3][0] + matrix.m[1][1] * matrix.m[3][1] + matrix.m[1][2] * matrix.m[3][2]);
	inverse.m[3][2] = -(matrix.m[2][0] * matrix.m[3][0] + matrix.m[2][1] * matrix.m[3][1] + matrix.m[2][2] * matrix.m[3][2]);
	inverse.m[3][3] = 1.0f;
	Matrix projection;
	view->m_volume.GetProjection(projection);
	Matrix product;
	product.SetFullProduct(inverse, projection);
	Frustum frustum;
	frustum.SetPlanes(product);
	for (ParticleSystem **system = m_unk4.Begin(); system != m_unk4.End(); system++)
	{
		ParticleSystem *current = *system;
		if (hiddenCar && current->m_unk3C & 8 && current->m_car == hiddenCar)
			continue;
		Vector3 center = (current->m_bounds.m_max + current->m_bounds.m_min) * 0.5f;
		Vector3 halfSize = current->m_bounds.m_max - center;
		if (frustum.IsVisible(center, halfSize, 63))
			m_systems.Add(current);
	}
}

// FUNCTION: FLATOUT 0x004764d0
// name: inferred - formats of the vertices, table of the turns and place for 4096 sprites
void ParticleRenderer::Init()
{
	m_initialized = 1;
	g_particleDrawCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
	g_particleDrawCall.m_vertexSize = 24;
	g_particleDrawCall.m_primitiveType = D3DPT_TRIANGLELIST;
	g_unk694C38.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
	g_unk694C38.m_vertexSize = 24;
	g_unk694C38.m_primitiveType = D3DPT_TRIANGLESTRIP;
	for (int i = 0; i < 1024; i++)
	{
		float angle = i * 6.2831853f;
		angle /= 1024.0f;
		g_particleTurns[i].x = cosf(angle);
		g_particleTurns[i].y = sinf(angle);
	}
	g_particleSprites.Resize(4096);
	g_particleDistances.Resize(4096);
}

// FUNCTION: FLATOUT 0x00476600
// name: inferred - draws everything that the camera can see
void ParticleRenderer::Draw(const CameraView *view, Material *material, float nearDistance, const Car *hiddenCar)
{
	if (!m_initialized)
		Init();
	FindVisible(view, hiddenCar);
	const Matrix &matrix = view->m_worldMatrix;
	g_particleViewPosition.x = matrix.m[3][0];
	g_particleViewPosition.y = matrix.m[3][1];
	g_particleViewPosition.z = matrix.m[3][2];
	g_particleViewPlane.x = matrix.m[2][0];
	g_particleViewPlane.y = matrix.m[2][1];
	g_particleViewPlane.z = matrix.m[2][2];
	g_particleViewPlane.w = -(matrix.m[2][0] * matrix.m[3][0] + matrix.m[2][1] * matrix.m[3][1] + matrix.m[2][2] * matrix.m[3][2]);
	g_particleNearDistance = nearDistance;
	g_particleFarDistance = view->m_farClipping;
	g_particleViewX.x = matrix.m[0][0];
	g_particleViewX.y = matrix.m[0][1];
	g_particleViewX.z = matrix.m[0][2];
	g_particleViewY.x = matrix.m[1][0];
	g_particleViewY.y = matrix.m[1][1];
	g_particleViewY.z = matrix.m[1][2];
	g_particleDrawCall.m_material = material;
	material->m_unk14 = 1;
	g_displayAdapter->ResetWorldMatrix();
	DrawGlass(view);
	DrawSprites(view);
	g_particleDrawCall.m_vertexBuffer = g_displayAdapter->GetDynamicVertexBuffer(g_particleDrawCall.m_format, g_particleDrawCall.m_vertexSize);
	g_particleDrawCall.m_indexBuffer = g_displayAdapter->GetQuadIndices();
	g_particleDrawCall.m_material->m_unk14 = 3;
	DrawSpecial();
	g_unk694C38.m_material = material;
	g_unk694C38.m_vertexBuffer = g_displayAdapter->GetDynamicVertexBuffer(g_unk694C38.m_format, g_unk694C38.m_vertexSize);
	g_unk694C38.m_indexBuffer = NULL;
	DrawStrips(view);
}

// FUNCTION: FLATOUT 0x004767a0
// name: inferred - collects the sprites of all visible systems and draws them from far to near
void ParticleRenderer::DrawSprites(const CameraView *view)
{
	int numSprites = 0;
	ParticleSystem **begin = m_systems.Begin();
	ParticleSystem **end = m_systems.End();
	ParticleSystem **next;
	for (next = begin; next != end; next++)
	{
		ParticleSystem *system = *next;
		system->m_unk48 = 0;
		Vector3 difference = *(const Vector3 *)view->m_matrix.m[3] - system->m_bounds.m_center;
		float distance = difference.Length() - system->m_bounds.m_radius;
		if (distance < system->m_unk50)
			system->m_unk50 = distance;
		numSprites += system->m_numParticles;
	}
	if (numSprites == 0)
		return;
	if (numSprites > 4096)
		numSprites = 4096;
	g_particleDistances.Clear();
	g_particleSprites.Clear();
	g_particleSprites.Resize(numSprites);
	g_particleDistances.Resize(numSprites);
	g_numParticleSprites = 0;
	float width = g_displayAdapter->m_width * (1.0f / 3.0f);
	g_particleSizeScale = 1.5707964f / view->m_fov * width;
	for (next = begin; next != end; next++)
	{
		if ((int)(g_numParticleSprites + (*next)->m_numParticles) > numSprites)
			break;
		(*next)->Draw(63);
	}
	int count = g_numParticleSprites;
	if (count == 0)
		return;

	ParticleSprite **sprites = (ParticleSprite **)_alloca(count * sizeof(ParticleSprite *));
	ParticleSprite *place = g_particleSprites.m_begin;
	int i;
	for (i = 0; i < count; i++)
		sprites[i] = place++;
	RadixSort(g_particleDistances.m_begin, (void **)sprites, count, 1);
	int first = 0;
	g_displayAdapter->BeginMaterial(g_particleDrawCall.m_material);
	g_displayAdapter->BeginPass(0);
	g_particleDrawCall.m_indexBuffer = g_displayAdapter->GetQuadIndices();
	VertexBuffer *vertexBuffer = g_displayAdapter->GetDynamicVertexBuffer(g_particleDrawCall.m_format, g_particleDrawCall.m_vertexSize);
	g_particleDrawCall.m_vertexBuffer = vertexBuffer;
	while (count != 0)
	{
		int number = count;
		if (number > 1024)
			number = 1024;
		int numFree = vertexBuffer->m_freeVertices >> 2;
		if (numFree < number && numFree >= 32)
			number = numFree;
		SpriteVertex *target = (SpriteVertex *)vertexBuffer->Lock(number * 4 * sizeof(SpriteVertex));
		if (target)
		{
			for (i = 0; i < number; i++)
			{
				const ParticleSprite *sprite = sprites[first + i];
				SpriteVertex vertices[4];
				float cosine = g_particleTurns[sprite->m_angle].x * sprite->m_size;
				Vector3 right = g_particleViewX * cosine;
				float sine = g_particleTurns[sprite->m_angle].y * sprite->m_size;
				right.AddScaled(g_particleViewY, sine);
				Vector3 up = g_particleViewX * -sine;
				up.AddScaled(g_particleViewY, cosine);
				Vector3 sum = right + up;
				Vector3 difference = right - up;
				vertices[0].m_position = sprite->m_position;
				vertices[0].m_position -= difference;
				vertices[0].m_color = sprite->m_color;
				vertices[1].m_position = sprite->m_position;
				vertices[1].m_position += sum;
				vertices[1].m_color = sprite->m_color;
				vertices[2].m_position = sprite->m_position;
				vertices[2].m_position += difference;
				vertices[2].m_color = sprite->m_color;
				vertices[3].m_position = sprite->m_position;
				vertices[3].m_position -= sum;
				vertices[3].m_color = sprite->m_color;
				float left = g_particleTexturePlaces[sprite->m_unk10 & 31];
				float top = g_particleTexturePlaces[(sprite->m_unk10 >> 8) & 31];
				float rightEnd = g_particleTexturePlaces[(sprite->m_unk10 >> 16) & 31];
				float bottom = g_particleTexturePlaces[(sprite->m_unk10 >> 24) & 31];
				vertices[0].m_u = left;
				vertices[0].m_v = top;
				vertices[1].m_u = rightEnd;
				vertices[1].m_v = top;
				vertices[2].m_u = rightEnd;
				vertices[2].m_v = bottom;
				vertices[3].m_u = left;
				vertices[3].m_v = bottom;
				memcpy(target, vertices, sizeof(vertices));
				target += 4;
			}
			g_particleDrawCall.m_numVertices = number * 4;
			g_particleDrawCall.m_numPrimitives = number * 2;
			g_particleDrawCall.m_numIndices = number * 6;
			g_particleDrawCall.m_firstVertex = vertexBuffer->m_firstVertex;
			g_particleDrawCall.m_unk20 = 0;
			vertexBuffer->Unlock();
			g_displayAdapter->Draw(&g_particleDrawCall, 0);
		}
		count -= number;
		first += number;
	}
	g_displayAdapter->EndMaterial();
}

// FUNCTION: FLATOUT 0x00476cd0
// name: inferred - calls Unk18 for the systems that have bit 1 of m_unk3C
void ParticleRenderer::DrawSpecial()
{
	g_displayAdapter->BeginMaterial(g_particleDrawCall.m_material);
	g_displayAdapter->BeginPass(0);
	for (ParticleSystem **system = m_systems.Begin(); system != m_systems.End(); system++)
	{
		if ((*system)->m_unk3C & 2)
			(*system)->Unk18(63, g_particleViewX, g_particleViewY);
	}
	g_displayAdapter->EndMaterial();
}

// FUNCTION: FLATOUT 0x00476d30
// name: inferred - draws the strips of 0x46c850, their corners are given in the space of the camera
void ParticleRenderer::DrawStrips(const CameraView *view)
{
	Matrix identity;
	identity.SetIdentity();
	g_displayAdapter->SetCameraMatrix(identity);
	g_displayAdapter->ResetWorldMatrix();
	int state = g_displayAdapter->GetState(6);
	g_displayAdapter->SetState(6, 0);
	g_displayAdapter->BeginMaterial(g_unk694C38.m_material);
	g_displayAdapter->BeginPass(0);
	DrawParticleStrips(view);
	g_displayAdapter->EndMaterial();
	g_displayAdapter->SetState(6, state);
	g_displayAdapter->SetCameraMatrix(view->m_worldMatrix);
}

// FUNCTION: FLATOUT 0x00476e20
// name: inferred - two triangles for every sprite, turned towards the camera
void DrawParticleSprites(int count, const ParticleSprite *sprites)
{
	VertexBuffer *vertexBuffer = g_particleDrawCall.m_vertexBuffer;
	int first = 0;
	while (count != 0)
	{
		int number = count;
		if (number > 1024)
			number = 1024;
		int numFree = vertexBuffer->m_freeVertices >> 2;
		if (numFree < number && numFree >= 32)
			number = numFree;
		SpriteVertex *target = (SpriteVertex *)vertexBuffer->Lock(number * 4 * sizeof(SpriteVertex));
		if (target)
		{
			const ParticleSprite *sprite = &sprites[first];
			for (int i = 0; i < number; i++)
			{
				const ParticleSprite &source = *sprite++;
				SpriteVertex vertices[4];
				float cosine = g_particleTurns[source.m_angle].x * source.m_size;
				Vector3 right = g_particleViewX * cosine;
				float sine = g_particleTurns[source.m_angle].y * source.m_size;
				right.AddScaled(g_particleViewY, sine);
				Vector3 up = g_particleViewX * -sine;
				up.AddScaled(g_particleViewY, cosine);
				Vector3 sum = right + up;
				Vector3 difference = right - up;
				vertices[0].m_position = source.m_position;
				vertices[0].m_position -= difference;
				vertices[0].m_color = source.m_color;
				vertices[1].m_position = source.m_position;
				vertices[1].m_position += sum;
				vertices[1].m_color = source.m_color;
				vertices[2].m_position = source.m_position;
				vertices[2].m_position += difference;
				vertices[2].m_color = source.m_color;
				vertices[3].m_position = source.m_position;
				vertices[3].m_position -= sum;
				vertices[3].m_color = source.m_color;
				float left = g_particleTexturePlaces[source.m_unk10 & 31];
				float top = g_particleTexturePlaces[(source.m_unk10 >> 8) & 31];
				float rightEnd = g_particleTexturePlaces[(source.m_unk10 >> 16) & 31];
				float bottom = g_particleTexturePlaces[(source.m_unk10 >> 24) & 31];
				vertices[0].m_u = left;
				vertices[0].m_v = top;
				vertices[1].m_u = rightEnd;
				vertices[1].m_v = top;
				vertices[2].m_u = rightEnd;
				vertices[2].m_v = bottom;
				vertices[3].m_u = left;
				vertices[3].m_v = bottom;
				memcpy(target, vertices, sizeof(vertices));
				target += 4;
			}
			g_particleDrawCall.m_numVertices = number * 4;
			g_particleDrawCall.m_numPrimitives = number * 2;
			g_particleDrawCall.m_numIndices = number * 6;
			g_particleDrawCall.m_firstVertex = vertexBuffer->m_firstVertex;
			g_particleDrawCall.m_unk20 = 0;
			vertexBuffer->Unlock();
			g_displayAdapter->Draw(&g_particleDrawCall, 0);
		}
		count -= number;
		first += number;
	}
}

// FUNCTION: FLATOUT 0x00477930
// name: inferred - clears the bounds
void ParticleSystem::Reset()
{
	m_bounds.m_min.Clear();
	m_bounds.m_max.Clear();
	m_numParticles = 0;
}

// FUNCTION: FLATOUT 0x00477950
// name: inferred - takes the bounds of a system at the origin and moves them
void ParticleSystem::SetBounds(const Bounds &bounds, const Vector3 &position)
{
	m_bounds = bounds;
	m_bounds.m_min += position;
	m_bounds.m_max += position;
	m_bounds.m_center += position;
}

// FUNCTION: FLATOUT 0x004779e0
// name: inferred - keeps the color as ARGB
void ParticleSystem::SetColor(const Vector4 &color)
{
	m_color = (((((DWORD)(color.w * 255.0f) << 8) | (DWORD)(color.x * 255.0f)) << 8 | (DWORD)(color.y * 255.0f)) << 8) | (DWORD)(color.z * 255.0f);
	m_alpha = color.w;
}

// FUNCTION: FLATOUT 0x00479180
// name: string - constructor of SurfaceParticleSystem, see the class
SurfaceParticleSystem::SurfaceParticleSystem() : m_particles(32)
{
	m_type = 5;
	Reset();
	m_unk3C = 1;
}

// FUNCTION: FLATOUT 0x00479240
// name: inferred - reads the types of surfaces from a script, only once for the same file
void InitSurfaceTypes(const char *fileName)
{
	if (g_surfacesLoaded && !stricmp(fileName, g_surfaceFileName))
		return;
	g_surfacesLoaded = 1;
	strcpy(g_surfaceFileName, fileName);
	LuaState lua("unnamed");
	lua.RunFile(g_surfaceFileName, 0);
	for (int i = 0; i < NUM_SURFACE_TYPES; i++)
	{
		LuaStackGuard guard(lua.m_state);
		LuaValue type = lua["SurfaceParticleSystem"][i + 1];
		g_surfaceTypes[i].m_propability = type.GetFloat("Propability");
		g_surfaceTypes[i].m_lifeTime = type.GetVector2("LifeTime");
		g_surfaceTypes[i].m_emitRateLon = type.GetVector3("EmitRateLon");
		g_surfaceTypes[i].m_emitRateLat = type.GetVector3("EmitRateLat");
		g_surfaceTypes[i].m_emitRateLin = type.GetVector3("EmitRateLin");
		g_surfaceTypes[i].m_emitRateCom = type.GetVector3("EmitRateCom");
		g_surfaceTypes[i].m_rotVelInit = type.GetVector2("RotVelInit");
		g_surfaceTypes[i].m_linVelInit = type.GetVector2("LinVelInit");
		g_surfaceTypes[i].m_velGainLatOut = type.GetVector2("VelGainLatOut");
		g_surfaceTypes[i].m_velGainLatIn = type.GetVector2("VelGainLatIn");
		g_surfaceTypes[i].m_velGainLonOut = type.GetVector2("VelGainLonOut");
		g_surfaceTypes[i].m_velGainLonIn = type.GetVector2("VelGainLonIn");
		g_surfaceTypes[i].m_velAddY = type.GetVector2("VelAddY");
		g_surfaceTypes[i].m_velGainLinY = type.GetVector2("VelGainLinY");
		g_surfaceTypes[i].m_velGainLatY = type.GetVector2("VelGainLatY");
		g_surfaceTypes[i].m_velGainLonY = type.GetVector2("VelGainLonY");
		g_surfaceTypes[i].m_velGainComY = type.GetVector2("VelGainComY");
		g_surfaceTypes[i].m_velAddXR = type.GetVector2("VelAddXR");
		g_surfaceTypes[i].m_velAddXL = type.GetVector2("VelAddXL");
		g_surfaceTypes[i].m_velAddZF = type.GetVector2("VelAddZF");
		g_surfaceTypes[i].m_velAddZR = type.GetVector2("VelAddZR");
		for (int j = 0; j < NUM_SURFACE_ROWS; j++)
		{
			LuaStackGuard rowGuard(lua.m_state);
			LuaValue row = type["Rows"][j + 1];
			SurfaceRow &surfaceRow = g_surfaceRows[i][j];
			surfaceRow.m_size = row.GetVector2("Size");
			surfaceRow.m_damping = row.GetVector2("Damping");
			surfaceRow.m_angleSpeed = row.GetFloat("AngleSpeed");
			surfaceRow.m_angleSpeedVelGain = row.GetVector2("AngleSpeedVelGain");
		}
	}
}

// FUNCTION: FLATOUT 0x00479770
// name: inferred - reads "SurfaceSysBoundSize"
void InitSurfaceParticles()
{
	ConfigRegistry *parameters = LoadEffectParameters(false);
	float size = parameters->Find("SurfaceSysBoundSize")->m_float[0];
	g_surfaceBounds.m_min = Vector3(-size, -size, -size);
	g_surfaceBounds.m_max = Vector3(size, size, size);
	g_surfaceBounds.m_center = Vector3(0.0f, 0.0f, 0.0f);
	g_surfaceBounds.m_radius = (g_surfaceBounds.m_min - g_surfaceBounds.m_max).Length() * 0.5f;
}

// FUNCTION: FLATOUT 0x00479dd0
// name: inferred - moves the bounds to the position of the system
void SurfaceParticleSystem::UpdateBounds()
{
	SetBounds(g_surfaceBounds, m_position);
	m_numParticles = m_particles.m_count;
}

// FUNCTION: FLATOUT 0x00479df0
// name: inferred - adds a sprite for every particle that can be seen
void SurfaceParticleSystem::Draw(int a)
{
	float step = g_particleRenderer.m_unk24;
	SurfaceParticle *particle = m_particles.m_particles;
	unsigned int count = m_particles.m_count;
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float nearDistance = g_particleNearDistance;
	float farDistance = g_particleFarDistance;
	for (unsigned int i = count; i != 0; i--)
	{
		Vector3 position;
		position.SetScaledSum(particle->m_velocity, -step, particle->m_position);
		float distance = g_particleViewPlane.x * position.x + g_particleViewPlane.y * position.y + g_particleViewPlane.z * position.z + g_particleViewPlane.w;
		if (distance > nearDistance)
		{
			float maxDistance = g_particleSizeScale * particle->m_size;
			if (!(maxDistance < farDistance))
				maxDistance = farDistance;
			if (distance < maxDistance)
			{
				g_particleDistances[numSprites] = distance;
				sprite->m_angle = (unsigned short)(particle->m_angle - particle->m_angleSpeed * step) & 1023;
				sprite->m_size = particle->m_size;
				sprite->m_color = particle->m_color.m_value;
				sprite->m_unk10 = particle->m_unkC;
				sprite->m_position = position;
				sprite++;
				numSprites++;
			}
		}
		particle++;
	}
	m_numDrawn += numSprites - g_numParticleSprites;
	g_numParticleSprites = numSprites;
}

// FUNCTION: FLATOUT 0x00478390
// name: inferred - decides by chance whether a wheel throws a particle of this type, and from where and how fast. Contains inline assembly in the
// original (the place in the world and the speed of a turning body), so it stays open
bool EmitWheelParticle(const ParticleType &type, int detail, CarWheel *wheel, Car *car, bool surface, Vector3 *position, Vector3 *velocity)
{
	const float chances[4] = { 0.05f, 0.1f, 1.0f, 1.0f };
	float chance = chances[detail] * type.m_propability;
	float speed = car->m_body.m_speed.Length();
	float lateral = fabsf(wheel->m_unk164);
	float longitudinal = fabsf(wheel->m_unk160);
	float combined = wheel->m_unk16C;

	float rate = 0.0f;
	if (speed < type.m_emitRateLin.y)
	{
		if (speed > type.m_emitRateLin.x)
			rate = (speed - type.m_emitRateLin.x) * type.m_emitRateLin.z / (type.m_emitRateLin.y - type.m_emitRateLin.x);
	}
	else
		rate = type.m_emitRateLin.z;
	if (lateral < type.m_emitRateLat.y)
	{
		if (speed > type.m_emitRateLat.x)	// evidence: 0x47845e loads the speed of the car here, not that of the wheel
			rate += (lateral - type.m_emitRateLat.x) * type.m_emitRateLat.z / (type.m_emitRateLat.y - type.m_emitRateLat.x);
	}
	else
		rate += type.m_emitRateLat.z;
	if (longitudinal < type.m_emitRateLon.y)
	{
		if (longitudinal > type.m_emitRateLon.x)
			rate += (longitudinal - type.m_emitRateLon.x) * type.m_emitRateLon.z / (type.m_emitRateLon.y - type.m_emitRateLon.x);
	}
	else
		rate += type.m_emitRateLon.z;
	if (combined < type.m_emitRateCom.y)
	{
		if (combined > type.m_emitRateCom.x)
			rate += (combined - type.m_emitRateCom.x) * type.m_emitRateCom.z / (type.m_emitRateCom.y - type.m_emitRateCom.x);
	}
	else
		rate += type.m_emitRateCom.z;
	if (rate > 1.0f)
		rate = 1.0f;
	if (rate * chance <= GetRandomFloat())
		return false;

	Vector3 local(wheel->m_matrix.m[3][0], wheel->m_matrix.m[3][1] - wheel->m_radius, wheel->m_matrix.m[3][2]);
	local.x += (GetRandomFloat() * 2.0f - 1.0f) * 0.05f;
	const Matrix &matrix = car->m_body.m_matrix;
	Vector3 point(local.x * matrix.m[0][0] + local.y * matrix.m[1][0] + local.z * matrix.m[2][0] + matrix.m[3][0],
		local.x * matrix.m[0][1] + local.y * matrix.m[1][1] + local.z * matrix.m[2][1] + matrix.m[3][1],
		local.x * matrix.m[0][2] + local.y * matrix.m[1][2] + local.z * matrix.m[2][2] + matrix.m[3][2]);

	float factor = GetRandomFloat();
	float turn = GetInRange(type.m_rotVelInit, factor);
	factor = GetRandomFloat();
	float linear = GetInRange(type.m_linVelInit, factor);
	Vector3 arm(point.x - matrix.m[3][0], point.y - matrix.m[3][1], point.z - matrix.m[3][2]);
	Vector3 turning;
	SetCross(turning, car->m_body.m_unk120, arm);
	Vector3 result = car->m_body.m_speed * linear + turning * turn;
	factor = GetRandomFloat();
	float up = GetInRange(type.m_velAddY, factor);
	factor = GetRandomFloat();
	up += GetInRange(type.m_velGainLinY, factor) * speed;
	factor = GetRandomFloat();
	up += GetInRange(type.m_velGainLatY, factor) * lateral;
	factor = GetRandomFloat();
	up += GetInRange(type.m_velGainLonY, factor) * longitudinal;
	factor = GetRandomFloat();
	up += GetInRange(type.m_velGainComY, factor) * combined;

	float side;
	float forward;
	if (surface)
	{
		const Vector2 *sideGain;
		const Vector2 *forwardGain;
		int index = wheel->m_index;
		if (index == 1 || index == 2)
			sideGain = wheel->m_unk164 > 0.0f ? &type.m_velGainLatOut : &type.m_velGainLatIn;
		else
			sideGain = wheel->m_unk164 > 0.0f ? &type.m_velGainLatIn : &type.m_velGainLatOut;
		if (index == 0 || index == 1)
			forwardGain = wheel->m_unk160 > 0.0f ? &type.m_velGainLonIn : &type.m_velGainLonOut;
		else
			forwardGain = wheel->m_unk160 > 0.0f ? &type.m_velGainLonOut : &type.m_velGainLonIn;
		factor = GetRandomFloat();
		side = wheel->m_unk164 * GetInRange(*sideGain, factor);
		factor = GetRandomFloat();
		forward = -(wheel->m_unk160 * GetInRange(*forwardGain, factor));
		switch (index)
		{
		case 0:
			factor = GetRandomFloat();
			side += GetInRange(type.m_velAddXL, factor);
			factor = GetRandomFloat();
			forward += GetInRange(type.m_velAddZF, factor);
			break;
		case 1:
			factor = GetRandomFloat();
			side += GetInRange(type.m_velAddXR, factor);
			factor = GetRandomFloat();
			forward += GetInRange(type.m_velAddZF, factor);
			break;
		case 2:
			factor = GetRandomFloat();
			side += GetInRange(type.m_velAddXR, factor);
			factor = GetRandomFloat();
			forward += GetInRange(type.m_velAddZR, factor);
			break;
		case 3:
			factor = GetRandomFloat();
			side += GetInRange(type.m_velAddXL, factor);
			factor = GetRandomFloat();
			forward += GetInRange(type.m_velAddZR, factor);
			break;
		}
	}
	else
	{
		float strength = sqrtf(wheel->m_unk160 * wheel->m_unk160 + wheel->m_unk164 * wheel->m_unk164) * 0.3f;
		float angle = atan2f(-wheel->m_unk160, wheel->m_unk164);
		factor = GetRandomFloat();
		angle += GetSigned(factor) * (3.1415927f / 18.0f);
		side = cosf(angle) * strength;
		forward = cosf(angle - HALF_PI) * strength;
	}
	*position = point;
	result += Vector3(matrix.m[0][0] * side, matrix.m[0][1] * side, matrix.m[0][2] * side);
	result += Vector3(matrix.m[2][0] * forward, matrix.m[2][1] * forward, matrix.m[2][2] * forward);
	*velocity = result + wheel->m_unk188 * up;
	return true;
}

// FUNCTION: FLATOUT 0x0046e820
// name: inferred - a wheel of the car throws dirt, called in 0x42ed00 with the number in "RoadEffect1" or "RoadEffect2"
void DirtParticleSystem::AddFromWheel(Car *car, int type, CarWheel *wheel)
{
	m_position.x = car->m_body.m_matrix.m[3][0];
	m_position.y = car->m_body.m_matrix.m[3][1];
	m_position.z = car->m_body.m_matrix.m[3][2];
	if (!m_unk44)
		return;
	Vector3 position;
	Vector3 velocity;
	const ParticleType &dirt = g_dirtTypes[type];
	if (!EmitWheelParticle(dirt, m_unk44, wheel, car, false, &position, &velocity))
		return;
	SmokeParticle particle;
	particle.m_time = g_particleRenderer.m_unk20;
	float factor = GetRandomFloat();
	particle.m_life = GetInRange(dirt.m_lifeTime, factor);
	unsigned int random = GetRandomInt() & 0xFFFF;
	unsigned int column = (random & 2) | (type * 4);
	unsigned int row = ((random & 4) | 0x10) >> 1;
	particle.m_unkC = (row + 2) << 24 | (column + 2) << 16 | row << 8 | column;
	particle.m_color.m_value = m_color;
	const DirtUnit &unit = g_dirtUnits[type][((column >> 1) & 1) + (row & 2)];
	factor = GetRandomFloat();
	float size = GetInRange(unit.m_size, factor);
	factor = GetRandomFloat();
	particle.m_grow = GetInRange(unit.m_grow, factor) * g_particleRenderer.m_stepTime;
	particle.m_angle = (float)(GetRandomInt() & 0x3FF);
	factor = GetRandomFloat();
	particle.m_angleSpeed = (factor * 2.0f - 1.0f) * unit.m_angleSpeed * g_particleRenderer.m_stepTime;
	particle.m_size = (1.0f - g_particleRenderer.m_unk24) * particle.m_grow + size;
	particle.m_position = velocity * g_particleRenderer.m_unk20 + position;
	particle.m_velocity = velocity * g_particleRenderer.m_stepTime;
	m_particles.Add(particle);
}

// FUNCTION: FLATOUT 0x00479f50
// name: inferred - a wheel of the car throws a particle of the surface, called in 0x42ed00 like the one for the dirt
void SurfaceParticleSystem::AddFromWheel(Car *car, int type, CarWheel *wheel)
{
	m_position.x = car->m_body.m_matrix.m[3][0];
	m_position.y = car->m_body.m_matrix.m[3][1];
	m_position.z = car->m_body.m_matrix.m[3][2];
	if ((unsigned int)m_unk44 < 2)
		return;
	Vector3 position;
	Vector3 velocity;
	const ParticleType &surface = g_surfaceTypes[type];
	if (!EmitWheelParticle(surface, 0, wheel, car, true, &position, &velocity))
		return;
	SurfaceParticle *particle = m_particles.Add();
	particle->m_time = g_particleRenderer.m_unk20;
	float factor = GetRandomFloat();
	particle->m_life = GetInRange(surface.m_lifeTime, factor);
	unsigned int random = GetRandom();
	unsigned int column = (type & 3) << 2 | (random & 3);
	unsigned int row = (((random >> 2) ^ type) & 3) ^ type;
	particle->m_unkC = (row + 1) << 24 | (column + 1) << 16 | row << 8 | column;
	particle->m_color.m_value = m_color | 0xFF000000;
	const SurfaceRow &values = g_surfaceRows[type][row & 3];
	factor = GetRandomFloat();
	particle->m_size = GetInRange(values.m_size, factor);
	factor = GetRandomFloat();
	particle->m_damping = 1.0f - GetInRange(values.m_damping, factor) * g_particleRenderer.m_stepTime;
	particle->m_angle = (float)(GetRandom() & 0x3FF);
	factor = GetRandomFloat();
	particle->m_angleSpeed = GetSigned(factor) * values.m_angleSpeed * g_particleRenderer.m_stepTime;
	particle->m_position = velocity * g_particleRenderer.m_unk20 + position;
	particle->m_velocity = velocity;
	particle->m_velocity *= g_particleRenderer.m_stepTime;
}
