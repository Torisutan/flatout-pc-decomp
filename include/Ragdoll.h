// Driver that moves with its bones: played animations and simulated body parts.
// File name: inferred ("data/drivers/ragdoll/" is the folder of its files, 0x41d6a0 gives it to 0x4c0220).
#ifndef RAGDOLL_H
#define RAGDOLL_H

#include "DynamicObject.h"

#include "GameString.h"
#include "Material.h"
#include "Model.h"
#include "RefCounted.h"

// name: inferred - place of a bone at one time of the animation
struct BoneKey
{
	~BoneKey() {}	// evidence: 0x4be850 frees the arrays 4 bytes in front of them, so there is a destructor

	int m_unk0;				// +0x00
	Vector3 m_position;		// +0x04
	Quaternion m_rotation;	// +0x10
};

// name: inferred - 0xE0 bytes, 0x4be8b0 fills the matrix from a key of the animation
struct Bone
{
	~Bone() {}	// evidence: 0x4be850 frees the array 16 bytes in front of it, so there is a destructor

	int m_unk0;				// +0x00
	unsigned int m_parent;	// +0x04, -1 for a root
	int m_unk8[2];			// +0x08
	Matrix m_inverse;		// +0x10, from the model to the bone, see "ModelToBone" in 0x4ce800
	BoneKey *m_keys;		// +0x50
	int m_unk54[3];			// +0x54
	Matrix m_matrix;		// +0x60, relative to the parent
	Matrix m_worldMatrix;	// +0xA0
};

// name: inferred - bones and their animation
class Skeleton
{
public:
	~Skeleton();
	void Animate(int mode, const Dummy *node, float position, Matrix *matrices);
	void UpdateBone(unsigned int index, const Matrix &parent, Matrix *matrices);

	unsigned int m_numBones;	// +0x00
	unsigned int m_unk4;		// +0x04, first frame
	unsigned int m_unk8;		// +0x08, end of the frames
	unsigned int m_unkC;		// +0x0C, frames in a second for mode 3
	Bone *m_bones;				// +0x10
	unsigned int m_unk14;		// +0x14
	unsigned int m_unk18;		// +0x18
	unsigned char *m_unk1C;		// +0x1C, for each stored frame the number of the key of each bone
};

// name: inferred - only the destructor is known
struct ModelUnk10
{
	~ModelUnk10() {}	// evidence: 0x4bec40 frees the array 4 bytes in front of it, so there is a destructor

	int m_unk0;		// +0x00
};

// name: inferred - a material as the loader of the models describes it
struct MaterialRecord
{
	MaterialRecord();
	~MaterialRecord();

	String m_name;			// +0x00
	String m_textureName;	// +0x1C, given to the texture manager in 0x44fb70
	String m_unk38;			// +0x38, 0x4238a0 loads a second texture when it is not empty
	String m_unk54;			// +0x54
	int m_flags;			// +0x70
	int m_unk74;			// +0x74
	int m_type;				// +0x78
	int m_unk7C[5];			// +0x7C
	float m_unk90[4];		// +0x90
	float m_unkA0[4];		// +0xA0
	float m_unkB0[4];		// +0xB0
	float m_unkC0[4];		// +0xC0
	float m_unkD0;			// +0xD0
};

typedef Material *(*MaterialCallback)(const MaterialRecord *record, void *object);

// name: inferred - what 0x4c3290 reads from a model file
struct ModelFile
{
	ModelFile()
	{
		m_unk0 = 0;
		m_unk4 = 0;
		m_unk8 = 0;
		m_unkC = 0;
		m_unk10 = NULL;
		m_models = NULL;
		m_nodes = NULL;
		m_dummies = NULL;
		m_buffers = NULL;
	}

	int m_unk0;				// +0x00
	int m_unk4;				// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
	ModelUnk10 *m_unk10;	// +0x10
	Model *m_models;		// +0x14
	ObjectNode *m_nodes;	// +0x18
	Dummy *m_dummies;		// +0x1C
	ModelBuffer *m_buffers;	// +0x20
	MaterialCallback m_makeMaterial;	// +0x24
	void *m_object;			// +0x28, given to the callback
};

void LoadModelFile(ModelFile *file, const char *name);	// 0x004c3290

// VTABLE: FLATOUT 0x006645e4
// INSTANCE: FLATOUT 0x004bec20 ??_GSkinModel@@UAEPAXI@Z
// name: string - "SkinModelCache: NO SKIN MODEL FOUND!" in 0x4bedb0, which loads one
class SkinModel : public RefCounted
{
public:
	SkinModel();
	virtual ~SkinModel();
	void Load(const char *name, const char *textureDirectory);
	Material *AddMaterial(const MaterialRecord *record);
	ObjectNode *CreateNode(const char *texture, const char *textureDirectory);

	String m_name;					// +0x08
	Model *m_model;					// +0x24, the one of the first node
	PointerList<Material *> m_materials;	// +0x28
	ModelBuffer *m_buffers;			// +0x34
	ModelUnk10 *m_unk38;			// +0x38
	Model *m_models;				// +0x3C
	ObjectNode *m_nodes;			// +0x40
	Dummy *m_dummies;				// +0x44
};

// name: string - see SkinModel
class SkinModelCache : public PooledList<SkinModel *>
{
public:
	// name: inferred - each file is read once, expanded in 0x4c0220
	SkinModel *Load(const char *name, const char *textureDirectory)
	{
		for (ListNode<SkinModel *> *node = m_next; node != this; node = node->m_next)
		{
			if (!_stricmp(name, node->m_item->m_name.c_str()))
			{
				node->m_item->AddReference();
				return node->m_item;
			}
		}
		SkinModel *skin = new SkinModel;
		skin->Load(name, textureDirectory);
		return skin;
	}
};

extern SkinModelCache g_skinModelCache;	// 0x00694ec0

enum
{
	NUM_RAGDOLL_POSES = 8,		// name: inferred - 0x4bfb90 uses three bits of the random number
	MAX_RAGDOLL_BODIES = 11		// name: inferred - a pose has 0x2C0 bytes
};

// VTABLE: FLATOUT 0x006649e0
// INSTANCE: FLATOUT 0x004ce6c0 ??_GRagdollTemplate@@UAEPAXI@Z
// name: inferred - what the drivers with the same script share, 0x4ce800 reads "Bones", "Segments" and "EjectPoseSegments"
class RagdollTemplate : public RefCounted
{
public:
	RagdollTemplate();
	virtual ~RagdollTemplate();
	void Load(const char *name);	// 0x004ce800

	String m_name;			// +0x0008
	int m_numBodies;		// +0x0024
	int m_unk28[529];		// +0x0028
	Matrix m_poses[NUM_RAGDOLL_POSES][MAX_RAGDOLL_BODIES];	// +0x086C, 0x4bfb90 takes one of them by chance
	int m_unk1E6C[245];		// +0x1E6C
	Skeleton *m_skeleton;	// +0x2240
};

RagdollTemplate *LoadRagdollTemplate(const char *name);

extern PooledList<RagdollTemplate *> g_ragdollTemplates;	// 0x00695004

// name: inferred - picture of the surroundings, only the texture is known
struct ReflectionMap
{
	int m_unk0[5];		// +0x00
	int m_texture;		// +0x14, as in Material::m_unk4
};

// name: inferred - the driver of a car, 0x860 bytes
class Ragdoll
{
public:
	Ragdoll();
	~Ragdoll();
	void SetContacts(Array<Contact> *contacts);
	void SetRandomPose(const Matrix &matrix);
	void SetSimulated(int isSimulated);
	void SetCollisionGroup(int group);
	int Touches(RigidBody *body);
	void SetReflection(const ReflectionMap *map);
	void SetSkin(const char *name, const char *textureDirectory, const char *texture);
	void SetPose(const Matrix &matrix, float position);
	// name: inferred - expanded in 0x42c400
	void SetActive(int active)
	{
		if (active)
		{
			if (!m_isActive)
			{
				m_isActive = 1;
				g_scene->m_nodes.m_list.Add(m_node, -1.0f);
			}
		}
		else if (m_isActive)
		{
			m_isActive = 0;
			g_scene->m_nodes.Remove(m_node);
		}
	}

	RigidBody *m_bodies;	// +0x000, an array
	int m_numBodies;		// +0x004
	Array<Joint *> m_joints;	// +0x008
	RagdollTemplate *m_template;	// +0x014
	int m_unk18;			// +0x018
	int m_collisionGroup;	// +0x01C, see CollisionShape::m_group
	int m_isSimulated;		// +0x020, the bodies are in the world, the driver has left the car, see 0x455a40
	int m_unk24;			// +0x024
	SkinModel *m_skin;		// +0x028
	ObjectNode *m_node;		// +0x02C
	ObjectState m_state;	// +0x030
	Matrix m_boneMatrices[32];	// +0x050
	int m_isActive;			// +0x850
};

extern PooledList<Ragdoll *> g_ragdolls;	// 0x00694e00

void ApplyRagdollForces(float time, void *object);	// 0x004bfe60

#endif
