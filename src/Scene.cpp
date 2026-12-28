// File name: inferred (functions of the class with vtable 0x6641c4).
#include "AIDriver.h"
#include "Application.h"
#include "Bfs.h"
#include "Camera.h"
#include "DeviceTexture.h"
#include "DynamicObject.h"
#include "File.h"
#include "Flares.h"
#include "FloatToInt.h"
#include "Image.h"
#include "LoadingScreen.h"
#include "LuaTable.h"
#include "Protection.h"
#include "Random.h"
#include "RenderDevice.h"
#include "TrackCollision.h"
#include "TrackObject.h"
#include "VectorTools.h"
#include "Water.h"

Scene *g_scene;

// FUNCTION: FLATOUT 0x004b8a10
// name: inferred - constructor. The numbers of the loop are encoded
Scene::Scene()
{
	m_unk0 = NULL;
	m_unk4 = NULL;
	m_unk8 = NULL;
	m_shadowMap = NULL;
	m_collision = NULL;
	m_ambientColor.Clear();
	m_ambientBlack.Clear();
	m_skidMarkColor.Clear();
	m_unkD60.Clear();
	m_sunColor.Clear();
	m_sunIntensity = 1.0f;
	m_lightMatrix.SetIdentity();
	m_objects = NULL;
	m_water = NULL;
	m_flares = NULL;
	m_physics = NULL;
	// 0 to NUM_PLANT_KINDS in steps of 1
	for (ProtectedInt4BDD00 i(0x75156AE2); i < ProtectedInt4BDD00(0x7606EADE); i.Increment())
	{
		m_plants.m_minSizes[i.Decode()].x = 0.1f;
		m_plants.m_minSizes[i.Decode()].y = 0.1f;
		m_plants.m_maxSizes[i.Decode()].x = 1.0f;
		m_plants.m_maxSizes[i.Decode()].y = 1.0f;
	}
	m_plants.m_x.m_min = 0.0f;
	m_plants.m_x.m_max = 1.0f;
	m_plants.m_y.m_min = 0.0f;
	m_plants.m_y.m_max = 1.0f;
	m_plants.m_z.m_min = 0.0f;
	m_plants.m_z.m_max = 1.0f;
	m_plants.m_plants = NULL;
	m_plants.m_sectors = NULL;
	m_makeMaterial = NULL;
	m_makeMaterialObject = NULL;
}

// FUNCTION: FLATOUT 0x004b8eb0
// name: inferred - see SceneContents
SceneContents::SceneContents()
{
}

// FUNCTION: FLATOUT 0x004b8f40
// name: inferred - see SceneContents
SceneContents::~SceneContents()
{
}

// FUNCTION: FLATOUT 0x004b9000
// name: inferred - see Scene
Scene::~Scene()
{
	if (m_unk0)
		m_unk0->Release();
	if (m_unk4)
		m_unk4->Release();
	if (m_unk8)
		m_unk8->Release();
	delete m_shadowMap;
	delete m_collision;
	delete m_water;
	delete m_objects;
	delete m_flares;
	delete[] m_plants.m_plants;
	delete[] m_plants.m_sectors;
}

// FUNCTION: FLATOUT 0x004b91e0
// name: inferred - folders of the files, 0x465320 gives "data/Tracks/Menu/", "data/Tracks/Menu/Menu1/" and "data/Tracks/Menu/Menu1/A/"
void Scene::SetFolders(const char *a, const char *b, const char *c)
{
	m_unk1100 = a;
	m_unk111C = b;
	m_path = c;
}

// FUNCTION: FLATOUT 0x004b9250
// name: inferred - light, colors, surfaces, sky, sun, water and the textures that every track needs
void Scene::Load(const char *stage, const char *surfaces, const char *tireDynamics, int weather, int d, LoadingScreen *screen, float progress, int flags)
{
	String atmosphere;
	String horizonTexture;
	String flareFile;
	String reflection;
	LuaState settings("settings");
	if (g_bfsManager)
		g_bfsManager->ReadAhead(stage, 1);
	settings.RunFile(surfaces, 0);
	if (screen)
		screen->AddProgress(progress * 0.1f);
	if (g_bfsManager)
		g_bfsManager->ReadAhead(tireDynamics, 1);
	settings.RunFile(stage, 0);
	if (screen)
		screen->AddProgress(progress * 0.1f);
	m_weather = weather;
	m_unkFD4 = d;
	m_unkDD4 = settings.GetFloat("MaxVisibility");
	if (settings["MaxVisibilitySplit"].IsNil())
		m_maxVisibilitySplit = m_unkDD4;
	else
		m_maxVisibilitySplit = settings.GetFloat("MaxVisibilitySplit");

	LuaValue lighting = settings["Lighting"][weather + 1];
	if (!lighting["Atmosphere"].IsNil())
		atmosphere = lighting.GetString("Atmosphere");
	else
		atmosphere = "Default";
	float horizonRadius;
	float horizonHeight;
	float horizonBase;
	if (!lighting["HorizonTexture"].IsNil())
	{
		horizonTexture = lighting.GetString("HorizonTexture");
		horizonRadius = lighting.GetFloat("HorizonRadius");
		horizonHeight = lighting.GetFloat("HorizonHeight");
		horizonBase = lighting.GetFloat("HorizonBaseY");
	}
	reflection = lighting.GetString("Reflection");

	Vector3 &right = *(Vector3 *)m_lightMatrix.m[0];
	Vector3 &up = *(Vector3 *)m_lightMatrix.m[1];
	Vector3 &direction = *(Vector3 *)m_lightMatrix.m[2];
	Vector3 sunPosition = lighting.GetVector3("SunPosition");
	direction = Vector3(-sunPosition.x, -sunPosition.y, -sunPosition.z);
	direction *= 1.0f / GetLength(direction);
	SetCross(right, up, direction);
	right *= 1.0f / GetLength(right);
	SetCross(up, direction, right);
	Vector3 sunDirection = lighting.GetVector3("SunPosition");
	Normalize(sunDirection);
	flareFile = lighting.GetString("FlareFile");
	Vector3 flarePosition;
	flarePosition = lighting.GetVector3("FlarePosition");

	m_skidMarkColor = lighting.GetVector4("SkidMarkColor");
	Scale(m_skidMarkColor, 1.0f / 255.0f);
	m_unkD60 = lighting.GetVector4("ParticleColor");
	Scale(m_unkD60, 1.0f / 255.0f);
	m_ambientColor = lighting.GetVector3("AmbientColor");
	m_ambientColor.w = 255.0f;
	Scale(m_ambientColor, 1.0f / 255.0f);
	m_ambientBlack = lighting.GetVector3("AmbientBlack");
	m_ambientBlack.w = 255.0f;
	Scale(m_ambientBlack, 1.0f / 255.0f);
	m_sunColor = lighting.GetVector3("SunColor");
	m_sunColor.w = 255.0f;
	Scale(m_sunColor, 1.0f / 255.0f);
	m_sunIntensity = lighting.GetFloat("SunIntensity");
	m_specularColor = lighting.GetVector3("SpecularColor");
	m_specularColor.w = 0.0f;
	Scale(m_specularColor, 1.0f / 255.0f);
	Scale(m_specularColor, lighting.GetFloat("SpecularIntensity"));
	m_fogColor = lighting.GetVector3("FogColor");
	m_fogColor.w = 0.0f;
	m_fogRange = lighting.GetVector2("FogRange");
	lua_settop(settings.m_state, 0);

	LuaState globalDynamics("globaldyn");
	globalDynamics.RunFile(tireDynamics, 0);
	if (screen)
		screen->AddProgress(progress * 0.1f);
	LuaValue dynamics = globalDynamics["GlobalDynamics"];
	int numDynamics = dynamics.GetCount();
	String *names = new String[numDynamics];
	for (int i = 0; i < numDynamics; i++)
		names[i] = dynamics[i + 1]["Name"].ToString();

	m_unkCA4[0][0] = 2.1f;
	m_unkCA4[0][1] = 4.0f;
	m_unkCA4[0][2] = 1.0f / 3.0f;
	m_unkCA4[0][3] = 8.0f;
	m_unkCA4[0][4] = 0.25f;
	m_unkCA4[1][0] = 2.1f;
	m_unkCA4[1][1] = 4.0f;
	m_unkCA4[1][2] = 1.0f / 3.0f;
	m_unkCA4[1][3] = 15.0f;
	m_unkCA4[1][4] = 0.25f;
	m_unkCA4[2][0] = 2.0f;
	m_unkCA4[2][1] = 5.0f;
	m_unkCA4[2][2] = 1.0f / 3.0f;
	m_unkCA4[2][3] = 8.0f;
	m_unkCA4[2][4] = 0.25f;
	m_unkCA4[3][0] = 2.1f;
	m_unkCA4[3][1] = 4.0f;
	m_unkCA4[3][2] = 1.0f / 3.0f;
	m_unkCA4[3][3] = 8.0f;
	m_unkCA4[3][4] = 0.25f;

	LuaValue table = settings["Surfaces"];
	for (int n = 0; n < table.GetCount(); n++)
	{
		LuaStackGuard guard(settings.m_state);
		LuaValue surface = table[n + 1];
		GroundKind &ground = m_groundKinds[n];
		const char *name = surface.GetString("Dynamics");
		for (int k = 0; k < numDynamics; k++)
		{
			if (stricmp(name, names[k].c_str()) == 0)
			{
				ground.m_dynamics = k;
				break;
			}
		}
		ground.m_collisionSound = surface.GetInt("CollisionSound");
		ground.m_surfaceSound = surface.GetInt("SurfaceSound");
		ground.m_kind = surface.GetInt("Reset");
		ground.m_friction = surface.GetFloat("Friction");
		ground.m_bodyFriction = surface.GetFloat("BodyFriction");
		ground.m_wheelRestitution = surface.GetFloat("Stiffness");
		ground.m_roughness = surface.GetFloat("Roughness");
		ground.m_damage = surface.GetFloat("Damage");
		ground.m_sparks = surface["Sparks"].ToBool() != 0;
		ground.m_bodyCollision = surface["BodyCollision"].ToBool() != 0;
		ground.m_cameraCollision = surface["CameraCollision"].ToBool() != 0;
		ground.m_rayCollision = false;
		if (!surface["RayCollision"].IsNil())
			ground.m_rayCollision = surface["RayCollision"].ToInt() != 0;
		LuaValue roadEffect1 = surface["RoadEffect1"];
		ground.m_effects[0][0] = roadEffect1[1].ToInt();
		ground.m_effects[0][1] = roadEffect1[2].ToInt();
		LuaValue roadEffect2 = surface["RoadEffect2"];
		ground.m_effects[1][0] = roadEffect2[1].ToInt();
		ground.m_effects[1][1] = roadEffect2[2].ToInt();
		LuaValue bodyEffect = surface["BodyEffect1"];
		ground.m_bodyEffect[0] = bodyEffect[1].ToInt();
		ground.m_bodyEffect[1] = bodyEffect[2].ToInt();
		ground.m_skidMark = surface.GetInt("SkidMarks");

		SurfaceProperties &properties = m_surfaces[n];
		properties.m_wheelFriction = ground.m_friction;
		properties.m_friction = ground.m_bodyFriction;
		properties.m_restitution = ground.m_wheelRestitution;
		properties.m_collisionSound = ground.m_collisionSound;
		unsigned int collision = 0;
		if (ground.m_bodyCollision)
			collision = SURFACE_BODY_COLLISION;
		if (ground.m_cameraCollision)
			collision |= SURFACE_CAMERA_COLLISION;
		if (ground.m_rayCollision)
			collision |= SURFACE_RAY_COLLISION;
		properties.m_flags = collision;
	}
	delete[] names;

	if (atmosphere.length() > 1)
	{
		m_sky.Load("data/global/atmosphere/", atmosphere.c_str(), sunDirection, m_sunIntensity);
		if (screen)
			screen->AddProgress(progress * 0.2f);
	}
	if (FileExists("data/global/water/water.bed", 0))
	{
		LuaState water("water");
		water.RunFile("data/global/water/water.bed", 0);
		m_waterColorMin = water.GetVector3("WaterColorMin");
		m_waterColorMax = water.GetVector3("WaterColorMax");
		m_waterBackground = water.GetVector2("WaterBackground");
		m_waterVariance = water.GetVector2("WaterVariance");
	}
	else
	{
		m_waterColorMin = Vector3(0.1f, 0.2f, 0.3f);
		m_waterColorMax = Vector3(0.2f, 0.3f, 0.3f);
		m_waterBackground = Vector2(0.2f, 0.5f);
		m_waterVariance = Vector2(0.1f, 0.5f);
	}
	if (flareFile.length() > 1 && !(flags & 1))
	{
		String path;
		path = "data/global/flares/" + flareFile;
		m_flares = new Flares(path.c_str());
		m_flares->m_direction = flarePosition;
		if (screen)
			screen->AddProgress(progress * 0.1f);
	}
	Unk4bb7f0(reflection.c_str());
	if (screen)
		screen->AddProgress(progress * 0.1f);

	String folder = m_path + "textures/";
	String sharedFolder = m_unk1100 + "textures/";
	TextureManager *textures = GetTextureManager();
	TextureManager::SetDirectory(folder.c_str());
	TextureManager::SetSharedDirectory(sharedFolder.c_str());
	if (horizonTexture.length() > 1)
	{
		m_sky.BuildHorizon(horizonTexture.c_str(), horizonRadius, horizonHeight, horizonBase);
		if (screen)
			screen->AddProgress(progress * 0.1f);
	}
	DeviceTexture *texture = (DeviceTexture *)textures->Load("skidmark1.tga", 1, 0);
	m_unkDE0.m_texture = texture;
	texture->m_unk44 += 1.0f;
	texture->m_unk48 += 0.25f;
	m_unkDE0.m_flags = 0x42;
	m_unkDE0.m_unk14 = 1;
	m_unkDE0.m_unk18 = 4;
	m_unkDE0.m_shader = g_renderDevice->GetShader(15);
	texture = (DeviceTexture *)textures->Load("particles.tga", 1, 0);
	m_unkE80.m_texture = texture;
	texture->m_unk44 += 0.125f;
	texture->m_unk48 += 1.0f;
	m_unkE80.m_flags = 0x42;
	m_unkE80.m_unk14 = 1;
	m_unkE80.m_unk18 = 4;
	m_unkE80.m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	texture = (DeviceTexture *)textures->Load("powerline_alpha.tga", 1, 0);
	m_unkF20.m_texture = texture;
	texture->m_unk44 += 1.0f;
	texture->m_unk48 += 0.1f;
	m_unkF20.m_flags = 0x43;
	m_unkF20.m_unk18 = 4;
	m_unkF20.m_unk14 = 1;
	if (screen)
		screen->AddProgress(progress * 0.2f);
}

// FUNCTION: FLATOUT 0x004bafa0
// name: inferred - direction of a ray behind a surface with this refractive index, the mirrored ray when none gets through
Vector3 Refract(Vector3 normal, Vector3 direction, float index)
{
	float cosine = normal.Dot(direction);
	float cosineSquare = cosine * cosine;
	float ratio;
	if (cosine >= 0.0f)
		ratio = index;
	else
		ratio = 1.0f / index;
	float square = 1.0f - (1.0f - cosineSquare) * (ratio * ratio);
	if (square >= 0.0f)
	{
		float factor;
		if (cosine >= 0.0f)
			factor = ratio * cosine - sqrtf(square);
		else
			factor = ratio * cosine + sqrtf(square);
		return normal * factor - direction * ratio;
	}
	return normal * (cosine * 2.0f) - direction;
}

// FUNCTION: FLATOUT 0x004bb0e0
// name: inferred - color of the water in a direction, 0x4bb7f0 fills the picture of the reflection with it
Color Scene::GetWaterColor(const Vector3 &direction, const Vector3 &light)
{
	Vector3 view = direction;
	Vector3 normal(0.0f, 1.0f, 0.0f);
	float waves = m_waterVariance.x;
	float share = m_waterVariance.y;
	if (view.y < 0.0f)
	{
		view.y = -view.y;
		float x = (GetRandomFloat() * 2.0f - 1.0f) * waves;
		float z = (GetRandomFloat() * 2.0f - 1.0f) * waves;
		float factor = 1.0f / sqrtf(x * x + z * z + 1.0f);
		normal = Vector3(x, 1.0f, z);
		normal *= factor;
		normal = normal * (1.0f - share) + view * share;
		float length = normal.Length();
		normal *= 1.0f / length;
	}

	// share of the mirrored light for the refractive index of water
	const float index = 1.33333f;
	float mirrored = pow(1.0f - 1.0f / index, 2.0f) / pow(1.0f + 1.0f / index, 2.0f);
	mirrored += pow(1.0f - fabsf(normal.Dot(view)), 5.0f) * (1.0f - mirrored);
	float alpha = mirrored;

	Vector3 reflection = normal * (normal.Dot(view) * 2.0f) - view;
	if (reflection.y < 0.0f)
		reflection.y = -reflection.y;
	if (reflection.y < 0.01f)
		reflection.y = 0.01f;
	else if (reflection.y > 0.999f)
		reflection.y = 0.999f;
	Vector3 color;
	m_sky.m_sky->GetColor(reflection, color);

	float intensity = m_sunIntensity;
	Vector3 middle = view + light;
	float length = middle.Length();
	middle *= 1.0f / length;
	float shine = middle.Dot(normal);
	if (shine < 0.0f)
		shine = 0.0f;
	shine = pow(shine, 8.0f) * intensity;
	color.x += m_specularColor.x * shine;
	color.y += m_specularColor.y * shine;
	color.z += m_specularColor.z * shine;
	color *= mirrored;

	Vector3 background(0.0f, 0.0f, 0.0f);
	if (view.y >= 0.0f)
	{
		float depth = -Refract(normal, view, 1.0f / index).y;
		float clear = m_waterBackground.x + (m_waterBackground.y - m_waterBackground.x) * depth;
		Vector3 water = m_waterColorMin * depth + m_waterColorMax * (1.0f - depth);
		float rest = 1.0f - mirrored;
		background.SetScaled(water, (1.0f - clear) * rest);
		alpha = 1.0f - clear * rest;
	}

	// darker and clearer close to the horizon, the height of the edge varies
	float edge = (sinf(view.x * 12.34f) + cosf(view.z * 6.28f)) * 0.02f + 0.085f;
	if (view.y < edge)
	{
		float fade = view.y / edge;
		alpha *= fade;
		color *= fade;
	}

	Vector3 sum = background + color;
	// each limit goes into a vector of its own (0x4bb6be to 0x4bb769)
	Vector3 positive;
	positive.x = Maximum(sum.x, 0.0f);
	positive.y = Maximum(sum.y, 0.0f);
	positive.z = Maximum(sum.z, 0.0f);
	Vector3 limited;
	limited.x = Minimum(positive.x, 1.0f);
	limited.y = Minimum(positive.y, 1.0f);
	limited.z = Minimum(positive.z, 1.0f);
	limited *= 255.0f;
	return PackColor((unsigned int)(alpha * 255.0f), (unsigned int)limited.x & 0xFF, (unsigned int)limited.y & 0xFF, (unsigned int)limited.z & 0xFF);
}

// FUNCTION: FLATOUT 0x004bb7f0
// name: inferred - the cube texture of the reflections in "data/tracks/shared/cubemaps" and, for m_unk38, the ones for the light of the sun and
// the color of the water. The numbers of the loops over the sides are encoded
void Scene::Unk4bb7f0(const char *reflection)
{
	RenderDevice *device = g_renderDevice;
	const char *sides[6] = { "_rt.tga", "_lf.tga", "_up.tga", "_dn.tga", "_ft.tga", "_bk.tga" };
	if (((GameApplication *)g_application)->m_unk38)
	{
		unsigned int width = Unk4BD710(0x685D39BC, 0x685D39BC);
		unsigned int height = Unk4BD780(0x31CB1793, 0x31CB1793);
		device->FitTextureSize(&width, &height, 4, 2);
		int flags = TEXTURE_ONE_LEVEL | TEXTURE_TRUE_COLOR | TEXTURE_NOT_COMPRESSED;
		int skyFormat = device->FindTextureFormat(FORMAT_A8R8G8B8, TEXTURE_CUBE, 0, flags);
		int lightFormat = device->FindTextureFormat(FORMAT_A8, TEXTURE_CUBE, 0, flags);
		int waterFormat = device->FindTextureFormat(FORMAT_A8R8G8B8, TEXTURE_CUBE, 0, flags);
		m_unk0 = device->CreateCubeTexture(NULL, width, 1, 0, skyFormat, D3DPOOL_MANAGED);
		m_unk4 = device->CreateCubeTexture(NULL, width, 1, 0, lightFormat, D3DPOOL_MANAGED);
		m_unk8 = device->CreateCubeTexture(NULL, width, 1, 0, waterFormat, D3DPOOL_MANAGED);
		Vector3 light(-m_lightMatrix(2, 0), -m_lightMatrix(2, 1), -m_lightMatrix(2, 2));
		// 0 to 6 in steps of 1
		for (ProtectedInt4BD7F0 i(0, PROTECTED_PLAIN, 0); i < ProtectedInt4BD7F0(0, PROTECTED_ENCODED, 0x591305F9); i.Increment())
		{
			int side = i.Decode();
			String name = "data/tracks/shared/cubemaps/";
			name += reflection;
			name += sides[side];
			Image *skyImage = new Image(name.c_str());
			skyImage->MakeTrueColor(FORMAT_A8R8G8B8);
			skyImage->Resize(width, height, -1);
			Image *lightImage = new Image(width, height, FORMAT_A8R8G8B8);
			Image *waterImage = new Image(width, height, FORMAT_A8R8G8B8);
			unsigned char *sky = skyImage->m_pixels;
			unsigned char *lit = lightImage->m_pixels;
			Color *water = (Color *)waterImage->m_pixels;
			Vector3 place(0.0f, 0.0f, 0.0f);
			switch (side)
			{
			case 0:
				place.x = 1.0f;
				break;
			case 1:
				place.x = -1.0f;
				break;
			case 2:
				place.y = 1.0f;
				break;
			case 3:
				place.y = -1.0f;
				break;
			case 4:
				place.z = 1.0f;
				break;
			case 5:
				place.z = -1.0f;
				break;
			}
			for (int y = 0; y < height; y++)
			{
				UpdateLoadingScreen();
				float v = 1.0f - (y + 0.5f) * 2.0f / height;
				switch (side)
				{
				case 0:
				case 1:
				case 4:
				case 5:
					place.y = v;
					break;
				case 2:
					place.z = -v;
					break;
				case 3:
					place.z = v;
					break;
				}
				for (int x = 0; x < width; x++)
				{
					float u = (x + 0.5f) * 2.0f / width - 1.0f;
					switch (side)
					{
					case 0:
						place.z = -u;
						break;
					case 1:
						place.z = u;
						break;
					case 2:
					case 3:
					case 4:
						place.x = u;
						break;
					case 5:
						place.x = -u;
						break;
					}
					Vector3 direction = place;
					Normalize(direction);
					float shine = direction.Dot(light);
					if (shine < 0.0f)
						shine = 0.0f;
					unsigned int value = (unsigned int)(shine * 255.0f);
					if (value > 255)
						value = 255;
					lit[0] = lit[1] = lit[2] = (unsigned char)value;
					lit[3] = (unsigned char)value;
					lit += 4;
					shine = pow(shine, 8.0f);
					ClampToOne(shine);
					sky[3] = (unsigned char)(unsigned int)(shine * 255.0f);
					sky += 4;
					*water++ = GetWaterColor(direction, light);
				}
			}
			RECT rect = { 0, 0, width, height };
			m_unk0->Load(side, 0, NULL, skyImage->m_pixels, FORMAT_A8R8G8B8, skyImage->m_pitch, &rect);
			UpdateLoadingScreen();
			m_unk4->Load(side, 0, NULL, lightImage->m_pixels, FORMAT_A8R8G8B8, lightImage->m_pitch, &rect);
			UpdateLoadingScreen();
			m_unk8->Load(side, 0, NULL, waterImage->m_pixels, FORMAT_A8R8G8B8, waterImage->m_pitch, &rect);
			UpdateLoadingScreen();
			delete skyImage;
			delete lightImage;
			delete waterImage;
			UpdateLoadingScreen();
		}
	}
	else
	{
		unsigned int width = Unk4BD7F0(0xDFFDEA3B, 0xDFFDEA3B);
		unsigned int height = Unk4BD710(0x685D39BC, 0x685D39BC);
		device->FitTextureSize(&width, &height, 4, 2);
		int format = device->FindTextureFormat(FORMAT_DXT1, TEXTURE_CUBE, 0, TEXTURE_ONE_LEVEL | TEXTURE_COMPRESSED);
		Texture *texture = device->CreateCubeTexture(NULL, width, 0, 0, format, D3DPOOL_MANAGED);
		m_unk0 = texture;
		if (texture)
		{
			// 0 to 6 in steps of 1
			for (ProtectedInt4BD6A0 i(0, PROTECTED_PLAIN, 0); i < ProtectedInt4BD6A0(0, PROTECTED_ENCODED, 0xB247631C); i.Increment())
			{
				int side = i.Decode();
				String name = "data/tracks/shared/cubemaps/";
				name += reflection;
				name += sides[side];
				Image *image = new Image(name.c_str());
				image->MakeTrueColor(FORMAT_X8R8G8B8);
				image->Resize(width, height, -1);
				RECT rect;
				rect.left = 0;
				rect.right = width;
				rect.top = 0;
				rect.bottom = height;
				for (unsigned int level = 0; level < m_unk0->m_numLevels; level++)
					texture->Load(side, level, NULL, image->m_pixels, FORMAT_X8R8G8B8, image->m_pitch, &rect);
				delete image;
			}
		}
	}
}

// FUNCTION: FLATOUT 0x004bc4b0
// name: inferred - the shadow map, the trees for the visibility and everything that stands on the track
void Scene::LoadObjects(const char *stage, const char *objects, float progress, int detail, LoadingScreen *screen)
{
	char shadowMapName[MAX_PATH];
	char sectorName[512];
	char visibilityName[512];
	sprintf(shadowMapName, "%slighting/shadowmap_w%i.dat", m_path.c_str(), GetWeather() + 1);
	sprintf(sectorName, "%sgeometry/track_bvh.gen", m_unk111C.c_str());
	sprintf(visibilityName, "%sgeometry/track_spvs.gen", m_unk111C.c_str());

	if (g_bfsManager)
		g_bfsManager->ReadAhead(sectorName, 1);
	if (FileExists(shadowMapName, 0))
	{
		LoadShadowMap(shadowMapName);
		if (screen)
			screen->AddProgress(progress * 0.15f);
	}
	if (g_bfsManager)
		g_bfsManager->ReadAhead(visibilityName, 1);
	m_nodes.m_sectors.Load(sectorName);
	if (screen)
		screen->AddProgress(progress * 0.1f);
	if (g_bfsManager)
		g_bfsManager->ReadAhead(objects, 1);
	m_nodes.LoadVisibility(visibilityName);
	if (screen)
		screen->AddProgress(progress * 0.15f);

	m_objects = new TrackObjects;
	if (m_makeMaterial)
		m_objects->SetMakeMaterial(m_makeMaterial, m_makeMaterialObject);
	m_objects->SetFolders(m_unk1100.c_str(), m_unk111C.c_str(), m_path.c_str());
	m_objects->Load(&m_nodes, stage, objects, m_weather, 1, 1, detail, screen, progress * 0.6f);
}

// FUNCTION: FLATOUT 0x004bc710
// name: inferred - a square picture without a header, one byte for each texel. The copy protection holds the number of the format
void Scene::LoadShadowMap(const char *name)
{
	File file(name, STREAM_READ | FILE_UNK8);
	int size = file.GetSize();
	int edge = FloatToInt(sqrtf((float)size));
	Image *image = new Image(edge, edge, Unk4BD7F0(0x0ACAE39C, 0x0ACAE39C));
	file.Read(image->m_pixels, size);
	file.Close();
	m_shadowMap = image;
}

// FUNCTION: FLATOUT 0x004bc7f0
// name: inferred - "geometry/track_cdb.gen" in the folder of the track
void Scene::LoadCollision()
{
	String name = m_path + "geometry/track_cdb.gen";
	m_collision = new TrackCollision;
	m_collision->Load(name.c_str());
}

// FUNCTION: FLATOUT 0x004bc860
// name: inferred - the plants of the track and their colors in this weather. The copy protection holds three numbers of the material
void Scene::LoadPlants()
{
	String folder = m_path + "textures/";
	String sharedFolder = m_unk1100 + "textures/";
	TextureManager *textures = GetTextureManager();
	TextureManager::SetDirectory(folder.c_str());
	TextureManager::SetSharedDirectory(sharedFolder.c_str());
	DeviceTexture *texture = (DeviceTexture *)textures->Load("plants.tga", 1, 0);
	m_plants.m_material.m_texture = texture;
	texture->m_unk44 += 0.25f;
	texture->m_unk48 += 1.5f;
	m_plants.m_material.m_flags = Unk4BD710(0x05925081, 0x05925081);
	m_plants.m_material.m_unk14 = Unk4BD780(0xB0C8972A, 0xB0C8972A);
	m_plants.m_material.m_unk18 = Unk4BD7F0(0xEA1E8033, 0xEA1E8033);
	m_plants.m_material.m_shader = g_renderDevice->GetShader(18);

	String treeName = m_unk111C + "geometry/plant_vdb.gen";
	m_nodes.m_plantTree.Load(treeName.c_str());

	String name;
	name = m_unk111C + "geometry/plant_geom.w32";
	File file;
	file.Open(name.c_str(), STREAM_READ | FILE_UNK8);
	int data[8];
	file.Read(data, 2 * sizeof(int));
	file.Read(m_plants.m_minSizes, sizeof(m_plants.m_minSizes));
	file.Read(m_plants.m_maxSizes, sizeof(m_plants.m_maxSizes));
	file.Read(&m_plants.m_x, sizeof(m_plants.m_x));
	file.Read(&m_plants.m_y, sizeof(m_plants.m_y));
	file.Read(&m_plants.m_z, sizeof(m_plants.m_z));
	file.Read(data, sizeof(int));
	int numPlants = data[0];
	Plant *plants = new Plant[numPlants];
	int i;
	for (i = 0; i < numPlants; i++)
	{
		file.Read(&plants[i], 8);
		plants[i].m_color = 0xFFFFFFFF;
	}
	file.Read(data, sizeof(int));
	int numSectors = data[0];
	Sector *sectors = new Sector[numSectors];
	for (i = 0; i < numSectors; i++)
	{
		file.Read(data, 2 * sizeof(int));
		sectors[i].m_numPlants = data[0];
		sectors[i].m_plants = &plants[data[1]];
	}
	file.Close();

	char colorsName[260];
	sprintf(colorsName, "%slighting/plantcolors_w%i.w32", m_path.c_str(), GetWeather() + 1);
	File colors;
	colors.Open(colorsName, STREAM_READ | FILE_UNK8);
	colors.GetSize();
	for (i = 0; i < numPlants; i++)
		colors.Read(&plants[i].m_color, sizeof(plants[i].m_color));
	colors.Close();
	m_plants.m_plants = plants;
	int numBoxes = m_nodes.m_plantTree.m_numBoxes;
	Sector *sector = sectors;
	for (i = 0; i < numBoxes; i++)
		m_nodes.m_plantTree.m_boxes[i].m_sector = sector++;
	m_plants.m_sectors = sectors;
}

// FUNCTION: FLATOUT 0x004bd2b0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4BD2B0(int a, int b)
{
	if (g_unk691958.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691958.m_object.m_function;
		__int64 context = g_unk691958.m_object.m_context;
		Arguments4BD2B0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BD8F0(a, b);
}

// FUNCTION: FLATOUT 0x004bd320
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4BD320(int a, int b)
{
	if (g_unk690118.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690118.m_object.m_function;
		__int64 context = g_unk690118.m_object.m_context;
		Arguments4BD320 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BDA90(a, b);
}

// FUNCTION: FLATOUT 0x004bd6a0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4BD6A0(int a, int b)
{
	if (g_unk691958.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691958.m_object.m_function;
		__int64 context = g_unk691958.m_object.m_context;
		Arguments4BD6A0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BDD90(a, b);
}

// FUNCTION: FLATOUT 0x004bd710
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4BD710(int a, int b)
{
	if (g_unk68C904.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68C904.m_object.m_function;
		__int64 context = g_unk68C904.m_object.m_context;
		Arguments4BD710 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BDF10(a, b);
}

// FUNCTION: FLATOUT 0x004bd780
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4BD780(int a, int b)
{
	if (g_unk68DE3C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68DE3C.m_object.m_function;
		__int64 context = g_unk68DE3C.m_object.m_context;
		Arguments4BD780 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BE090(a, b);
}

// FUNCTION: FLATOUT 0x004bd7f0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4BD7F0(int a, int b)
{
	if (g_unk690118.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690118.m_object.m_function;
		__int64 context = g_unk690118.m_object.m_context;
		Arguments4BD7F0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BE390(a, b);
}

unsigned int g_unk6959A4[4] = { 0xBD1ABA18, 0x91D66198, 0x8FD61518, 0x35CEEE98 };	// 0x006959a4
unsigned int g_unk6959B4[4] = { 0xE91AF89C, 0xC5F2711C, 0xCFF25D9C, 0x39CAB41C };	// 0x006959b4
// FUNCTION: FLATOUT 0x004be000
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments4BD780::Arguments4BD780(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk6959A4, g_unk6959B4, 0x18241885, 0x18241881, 0x58885A89, a, b, place);
}

// FUNCTION: FLATOUT 0x004c6860
// name: inferred - moves the wires of the track, each with its own time step
void Scene::UpdateWires()
{
	if (!m_objects)
		return;
	float time = m_physics->m_seconds;
	Wire **end = m_objects->m_wires.End();
	for (Wire **wire = m_objects->m_wires.Begin(); wire != end; wire++)
	{
		if ((*wire)->m_unk340)
			(*wire)->Update(time);
	}
}

// FUNCTION: FLATOUT 0x004c68b0
// name: inferred - the sky and the sun, afterwards the volume of the view is set again
void Scene::DrawSky(CameraView *view, int time)
{
	m_sky.Draw(view, time, view->m_aspectRatio, 0xFFFF);
	RenderDevice *device = g_renderDevice;
	device->SetState(2, 0);
	device->SetState(3, 8);
	if (m_flares)
		m_flares->DrawSun(view);
	device->SetState(2, 1);
	device->SetState(3, 4);
	g_renderDevice->SetProjection(view->m_volume);
}
