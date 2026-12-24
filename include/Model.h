// Shape of a drawn object: parts with one material each.
// File name: string - "SkinModelCache: NO SKIN MODEL FOUND!" 0x664608 calls the shape in a skin a model (0x4bedb0).
#ifndef MODEL_H
#define MODEL_H

#include "Array.h"
#include "LineBatch.h"
#include "RefCounted.h"
#include "VectorMath.h"

class IndexBuffer;
class Material;
class VertexBuffer;

// name: inferred - "Invalid stream in file" 0x6613f0 is the error for another type
enum ModelBufferType
{
	BUFFER_VERTICES = 1,
	BUFFER_INDICES = 2,
	BUFFER_MEMORY = 3,
	BUFFER_MEMORY2 = 4	// name: inferred - freed like the third one, no function that makes it is known
};

// INSTANCE: FLATOUT 0x0041d590 ??_EModelBuffer@@QAEPAXI@Z
// name: inferred - vertices or indices, 0x14 bytes, a switch in the destructor selects what is released
struct ModelBuffer
{
	// INSTANCE: FLATOUT 0x00461680 ??0ModelBuffer@@QAE@XZ
	ModelBuffer() : m_type(0) {}
	~ModelBuffer();	// 0x004c2c20

	int m_type;			// +0x00
	int m_count;		// +0x04
	int m_elementSize;	// +0x08
	int m_format;		// +0x0C
	union
	{
		VertexBuffer *m_vertices;	// +0x10
		IndexBuffer *m_indices;		// +0x10
		char *m_memory;				// +0x10
	};
};

// name: inferred - box and sphere around something
struct Bounds
{
	// name: inferred - a cube around the origin, expanded in 0x46ec70, 0x471170 and 0x479770
	void SetSize(float size)
	{
		m_min.x = -size;
		m_min.y = -size;
		m_min.z = -size;
		m_max.x = size;
		m_max.y = size;
		m_max.z = size;
		m_center.x = 0.0f;
		m_center.y = 0.0f;
		m_center.z = 0.0f;
		float x = m_min.x - m_max.x;
		float y = m_min.y - m_max.y;
		float z = m_min.z - m_max.z;
		m_radius = sqrtf(x * x + y * y + z * z) * 0.5f;
	}

	Vector3 m_min;		// +0x00
	Vector3 m_max;		// +0x0C
	Vector3 m_center;	// +0x18
	float m_radius;		// +0x24
};

class CameraView;
class Model;
class ObjectNode;

// name: inferred - changes a model before it is drawn, 0x4ef570 calls it
class ModelUpdater : public RefCounted
{
public:
	virtual void Update(int frame, ObjectNode *node, Model *model, const CameraView *view) = 0;
};

// INSTANCE: FLATOUT 0x004f2a30 ??0Model@@QAE@XZ
// INSTANCE: FLATOUT 0x00667014 ??_7Model@@6B@
// INSTANCE: FLATOUT 0x004c47c0 ??_EModel@@UAEPAXI@Z
// name: inferred - 0x40 bytes
class Model : public RefCounted
{
public:
	Model() : m_updater(NULL) {}
	virtual ~Model() { delete m_updater; }

	Bounds m_bounds;				// +0x08
	Array<DrawCall *> m_parts;		// +0x30
	ModelUpdater *m_updater;		// +0x3C
};

#endif
