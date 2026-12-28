// The sky around the track: dome, clouds and horizon.
// File name: string - "Skydome ref overflow" 0x664b4c, "Cloud ref overflow" and "Horizon ref overflow" in the functions that build it.
#ifndef SKYDOME_H
#define SKYDOME_H

#include "LineBatch.h"
#include "Material.h"
#include "DeviceTexture.h"
#include "Texture.h"

class CameraView;

// name: inferred - parts of the sky, 0x4d4ab0
enum
{
	SKY_CLOUDS = 1,
	SKY_HIGH_CLOUDS = 2,
	SKY_DOME = 4,
	SKY_HORIZON = 8,
	HORIZON_VERTICES = 520,	// name: inferred - four strips with 65 pairs
	SKY_GRADIENT_SIZE = 512	// name: inferred - 0x4c84a0 stops with "Skydome gradient invalid." above it
};

// name: inferred - vertex of the dome, D3DFVF_XYZ | D3DFVF_DIFFUSE. 0x4d38d0 keeps the number of them in front of the array, so there is a destructor
struct SkyVertex
{
	~SkyVertex() {}

	Vector3 m_position;	// +0x0
	DWORD m_color;		// +0xC
};

// name: string - see above; 0x1BB0 bytes, 0x4d38d0, 0x4d3ef0 and 0x4d47d0 fill the three parts
class SkyDome
{
public:
	SkyDome();
	~SkyDome();

	void GetColor(const Vector3 &direction, Vector3 &color) const;	// 0x004d3770
	void BuildDome();	// 0x004d38d0
	void BuildClouds();	// 0x004d3ef0
	void ScrollClouds(int time, const Vector3 &position);	// 0x004d4750
	void BuildHorizon(const char *texture, float radius, float height, float bottom);	// 0x004d47d0
	void Draw(const CameraView *view, int time, int parts);	// 0x004d4ab0

	// name: inferred - releases the texture before and loads one that is sharp up to the horizon; expanded twice in 0x4c84a0
	void SetCloudTexture(int layer, const char *name)
	{
		if (m_unk1990[layer].m_texture)
		{
			m_unk1990[layer].m_texture->Release();
			m_unk1990[layer].m_texture = NULL;
		}
		DeviceTexture *texture = (DeviceTexture *)g_textureManager->Load(name, 1, 8);
		m_unk1990[layer].m_texture = texture;
		texture->m_unk44 += 1.0f;
		texture->m_unk48 += 4000.0f;
	}

	// The names of the values from the .ini file are the keys that 0x4c84a0 reads.
	int m_numCloudLayers;		// +0x0000, name: inferred - 0x4c84a0 stores 2
	Vector3 m_sunDirection;		// +0x0004, name: inferred - the sky is brighter in this direction
	float m_sunIntensity;		// +0x0010, name: inferred
	int m_domeSides;			// +0x0014
	int m_domeSlices;			// +0x0018
	float m_domeRadius;			// +0x001C
	float m_domeAmbient;		// +0x0020
	int m_gradientSize;			// +0x0024
	Vector3 m_gradient[SKY_GRADIENT_SIZE];	// +0x0028
	int m_unk1828;				// +0x1828
	int m_cloudGridSize;		// +0x182C, vertices on one side
	float m_cloudAltitude;		// +0x1830
	float m_cloudSize;			// +0x1834
	float m_cloudTiling;		// +0x1838
	float m_cloudCurvature;		// +0x183C
	float m_cloudVolume;		// +0x1840, 0x4d4ab0 moves the first cloud layer up by it
	float m_cloudAmbient;		// +0x1844
	int m_parts;				// +0x1848, name: inferred - SKY_ flags of the parts that are built
	DrawCall m_unk184C;			// +0x184C
	Material m_unk1880;			// +0x1880
	DrawCall m_unk1920[2];		// +0x1920
	Material m_unk1990[2];		// +0x1990
	float m_scroll[2];			// +0x1AD0, name: inferred - the same as in g_cloudScroll
	DrawCall m_unk1AD8;			// +0x1AD8
	Material m_unk1B10;			// +0x1B10
};

// name: inferred - owns the sky, constructed between the nodes and the materials of the scene in 0x4b8eb0, destroyed in 0x4b8f40
struct SkyDomeOwner
{
	SkyDomeOwner() : m_sky(new SkyDome) {}
	~SkyDomeOwner()
	{
		delete m_sky;
		m_sky = NULL;
	}

	void Load(const char *directory, const char *name, const Vector3 &sunDirection, float sunIntensity);	// 0x004c84a0
	// name: inferred - with a view volume that reaches 50000 far
	void Draw(CameraView *view, int time, float aspectRatio, int parts);	// 0x004c8a80

	// name: inferred - expanded in 0x4b9250. Called there in its own text, 0x4d47d0 no longer gets the sky in ebx as in the exe
	void BuildHorizon(const char *texture, float radius, float height, float bottom) { m_sky->BuildHorizon(texture, radius, height, bottom); }

	SkyDome *m_sky;			// +0x0
};

extern Vector4 g_cloudScroll;	// 0x006c44c0, name: inferred - constant 32 of the shader of the clouds

#endif
