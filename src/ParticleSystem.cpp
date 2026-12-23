// Particles of the effects.
// File name: string - "DirtParticleSystem" and "SurfaceParticleSystem" in the functions 0x46daf0 and 0x479240.
#include "ParticleSystem.h"
#include "Camera.h"
#include "ConfigRegistry.h"
#include "LuaTable.h"
#include "Random.h"
#include "Setup.h"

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
			g_dirtUnits[i][j].m_size = row.GetVector2("Size");
			g_dirtUnits[i][j].m_grow = row.GetVector2("Grow");
			g_dirtUnits[i][j].m_angleSpeed = row.GetFloat("AngleSpeed");
			g_dirtUnits[i][j].m_angleSpeedVelGain = row.GetVector2("AngleSpeedVelGain");
		}
	}
	g_dirtBounds.SetSize(50.0f);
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
	float time = g_particleRenderer.m_unk20;
	float step = g_particleRenderer.m_unk24;
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float nearDistance = g_particleNearDistance;
	float farDistance = g_particleFarDistance;
	SmokeParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		float back = -step;
		Vector3 position(particle->m_velocity.x * back + particle->m_position.x, particle->m_velocity.y * back + particle->m_position.y, particle->m_velocity.z * back + particle->m_position.z);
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
				sprite->m_size = particle->m_size - particle->m_grow * step;
				int alpha = 255 - (int)((particle->m_time - time) / particle->m_life * 255.0f);
				sprite->m_color = alpha << 24 | (particle->m_color & 0xFFFFFF);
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
	g_waterBounds.SetSize(parameters->Find("DustBoundSize")->m_float[0]);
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
		float back = -step;
		Vector3 position(particle->m_velocity.x * back + particle->m_position.x, particle->m_velocity.y * back + particle->m_position.y, particle->m_velocity.z * back + particle->m_position.z);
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
				sprite->m_size = particle->m_size - particle->m_grow * step;
				float peak = particle->m_fadePeak * particle->m_life;
				float age = particle->m_time - time;
				int alpha = particle->m_color >> 24;
				if (age < peak)
					alpha = (int)(alpha / peak * age);
				else
					alpha -= (int)((age - peak) * alpha / (particle->m_life - peak));
				sprite->m_color = alpha << 24 | (particle->m_color & 0xFFFFFF);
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
	m_unk40 = NULL;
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
	g_exhaustBounds.SetSize(parameters->Find("ExhaustBoundSize")->m_float[0]);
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
			Vector3 velocity = particle->m_velocity * 0.9f + particle->m_targetVelocity * (1.0f - 0.9f) + particle->m_drift;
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
	float time = g_particleRenderer.m_unk20;
	float step = g_particleRenderer.m_unk24;
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float nearDistance = g_particleNearDistance;
	float farDistance = g_particleFarDistance;
	ExhaustParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		float back = -step;
		Vector3 position(particle->m_velocity.x * back + particle->m_position.x, particle->m_velocity.y * back + particle->m_position.y, particle->m_velocity.z * back + particle->m_position.z);
		float distance = g_particleViewPlane.x * position.x + g_particleViewPlane.y * position.y + g_particleViewPlane.z * position.z + g_particleViewPlane.w;
		if (distance > nearDistance + particle->m_size)
		{
			float maxDistance = g_particleSizeScale * particle->m_size;
			if (!(maxDistance < farDistance))
				maxDistance = farDistance;
			if (distance < maxDistance)
			{
				g_particleDistances[numSprites] = distance;
				sprite->m_angle = (unsigned short)(particle->m_angle - particle->m_angleSpeed * step) & 1023;
				sprite->m_size = particle->m_size - particle->m_grow * step;
				unsigned int alpha = particle->m_color >> 24;
				float peak = particle->m_life * 0.1f;
				float age = particle->m_time - time;
				if (peak > particle->m_time)
					alpha = (unsigned int)(age / peak * alpha);
				else
					alpha = (unsigned int)((1.0f - (age - peak) / (particle->m_life - peak)) * alpha);
				sprite->m_color = alpha << 24 | (particle->m_color & 0xFFFFFF);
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
ParticleRenderer::ParticleRenderer()
{
	m_unk4.Reserve(64);
	m_systems.Reserve(64);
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

// FUNCTION: FLATOUT 0x00476150
// name: inferred - moves the particles in steps of 40 milliseconds
void ParticleRenderer::Update(int timeStep)
{
	m_timeLeft += timeStep;
	if (m_timeLeft >= 40)
	{
		m_timeLeft -= 40;
		m_numSteps++;
		ParticleSystem **end = m_unk4.m_end;
		for (ParticleSystem **system = m_unk4.m_begin; system != end; system++)
			(*system)->Update(0.04f);
	}
	m_unk20 = (40 - m_timeLeft) * 0.001f;
	m_unk24 = m_unk20 * 25.0f;
	UpdateParticleRandoms();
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

// FUNCTION: FLATOUT 0x00476cd0
// name: inferred - calls Unk18 for the systems that have bit 1 of m_unk3C
void ParticleRenderer::DrawSpecial()
{
	g_displayAdapter->BeginMaterial(g_particleDrawCall.m_material);
	g_displayAdapter->BeginPass(0);
	for (ParticleSystem **system = m_systems.m_begin; system != m_systems.m_end; system++)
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
	g_displayAdapter->SetCameraMatrix(view->m_matrix);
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
			g_surfaceRows[i][j].m_size = row.GetVector2("Size");
			g_surfaceRows[i][j].m_damping = row.GetVector2("Damping");
			g_surfaceRows[i][j].m_angleSpeed = row.GetFloat("AngleSpeed");
			g_surfaceRows[i][j].m_angleSpeedVelGain = row.GetVector2("AngleSpeedVelGain");
		}
	}
}

// FUNCTION: FLATOUT 0x00479770
// name: inferred - reads "SurfaceSysBoundSize"
void InitSurfaceParticles()
{
	g_surfaceBounds.SetSize(LoadEffectParameters(false)->Find("SurfaceSysBoundSize")->m_float[0]);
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
	unsigned int numSprites = g_numParticleSprites;
	ParticleSprite *sprite = &g_particleSprites[numSprites];
	float nearDistance = g_particleNearDistance;
	float farDistance = g_particleFarDistance;
	SurfaceParticle *particle = m_particles.m_particles;
	for (unsigned int i = m_particles.m_count; i != 0; i--)
	{
		float back = -step;
		Vector3 position(particle->m_velocity.x * back + particle->m_position.x, particle->m_velocity.y * back + particle->m_position.y, particle->m_velocity.z * back + particle->m_position.z);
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
				sprite->m_color = particle->m_color;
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
