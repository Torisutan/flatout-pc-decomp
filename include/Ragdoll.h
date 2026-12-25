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

	unsigned int m_frame;	// +0x00
	Vector3 m_position;		// +0x04
	Quaternion m_rotation;	// +0x10
};

// name: inferred - 0xE0 bytes, 0x4be8b0 fills the matrix from a key of the animation
struct Bone
{
	~Bone() {}	// evidence: 0x4be850 frees the array 16 bytes in front of it, so there is a destructor

	unsigned int m_numKeys;	// +0x00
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
	Skeleton(const char *name);	// 0x004be500, reads a .bsa file
	~Skeleton();
	void Animate(int mode, const Dummy *node, float position, Matrix *matrices);
	void UpdateBone(unsigned int index, const Matrix &parent, Matrix *matrices);

	unsigned int m_numBones;	// +0x00
	unsigned int m_firstFrame;	// +0x04
	unsigned int m_endFrame;	// +0x08
	unsigned int m_frameRate;	// +0x0C, frames in a second for modes 2 and 3
	Bone *m_bones;				// +0x10
	unsigned int m_frameStep;	// +0x14, smallest distance between two keys
	unsigned int m_numSteps;	// +0x18
	unsigned char *m_keyNumbers;	// +0x1C, for each step the number of the key of each bone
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
	void Load(const char *name);	// 0x004c3290

	int m_unk0;				// +0x00
	int m_unk4;				// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
	DrawCall *m_unk10;	// +0x10
	Model *m_models;		// +0x14
	ObjectNode *m_nodes;	// +0x18
	Dummy *m_dummies;		// +0x1C
	ModelBuffer *m_buffers;	// +0x20
	MaterialCallback m_makeMaterial;	// +0x24
	void *m_object;			// +0x28, given to the callback
};

// VTABLE: FLATOUT 0x006645e4
// INSTANCE: FLATOUT 0x004bec20 ??_GSkinModel@@UAEPAXI@Z
// name: string - "SkinModelCache: NO SKIN MODEL FOUND!" in 0x4bedb0, which loads one
class SkinModel : public RefCounted
{
public:
	SkinModel();
	~SkinModel();
	void Load(const char *name, const char *textureDirectory);
	Material *AddMaterial(const MaterialRecord *record);
	ObjectNode *CreateNode(const char *texture, const char *textureDirectory);

	String m_name;					// +0x08
	Model *m_model;					// +0x24, the one of the first node
	PointerList<Material *> m_materials;	// +0x28
	ModelBuffer *m_buffers;			// +0x34
	DrawCall *m_unk38;			// +0x38
	Model *m_models;				// +0x3C
	ObjectNode *m_nodes;			// +0x40
	Dummy *m_dummies;				// +0x44
};

// name: string - see SkinModel
class SkinModelCache : public PooledList<SkinModel *>
{
public:
	SkinModelCache() : PooledList<SkinModel *>(16, 0) {}	// the start-up function 0x62f550
};

extern SkinModelCache g_skinModelCache;	// 0x00694ec0

enum
{
	FIRST_RAGDOLL_POSE = 3,		// name: inferred - row of RagdollTemplate::m_matrices
	NUM_RAGDOLL_POSES = 8,		// name: inferred - 0x4bfb90 uses three bits of the random number
	MAX_RAGDOLL_BODIES = 11		// name: inferred - a pose has 0x2C0 bytes
};

// name: string - size and weight of a body, "Dimension" and "Mass" under "Segments"
struct RagdollSegment
{
	Vector3 m_dimension;	// +0x00
	float m_mass;			// +0x0C
	int m_boneIndex;		// +0x10
};

enum
{
	RAGDOLL_JOINT_BALL = 0,		// name: inferred - 0x4bf450 makes a joint with three axes
	RAGDOLL_JOINT_HINGE = 1
};

// name: string - connection of two bodies, the members are named after the keys under "Constraints"
struct RagdollConstraint
{
	int m_type;				// +0x00
	int m_parentId;			// +0x04
	int m_childId;			// +0x08
	Vector3 m_position;		// +0x0C
	Vector3 m_maxForce;		// +0x18
	Vector3 m_axis1;		// +0x24
	Vector3 m_axis2;		// +0x30
	Vector2 m_limit1;		// +0x3C
	Vector2 m_limit2;		// +0x44
};

// name: inferred - body of the driver and its name in the scripts
struct RagdollBodyName
{
	int m_index;			// +0x0
	const char *m_name;		// +0x4
};

extern RagdollBodyName g_ragdollBodyNames[MAX_RAGDOLL_BODIES];	// 0x0068be10

// VTABLE: FLATOUT 0x006649e0
// INSTANCE: FLATOUT 0x004ce6c0 ??_GRagdollTemplate@@UAEPAXI@Z
// name: inferred - what the drivers with the same script share, 0x4ce800 reads "Bones", "Segments" and "EjectPoseSegments"
class RagdollTemplate : public RefCounted
{
public:
	RagdollTemplate();
	~RagdollTemplate();
	void Load(const char *name);	// 0x004ce800

	String m_name;			// +0x0008
	int m_numBodies;		// +0x0024
	int m_numConstraints;	// +0x0028
	// +0x002C, 0x4bf450 takes the first row as places of the bodies, 0x4c0010 reads the second one. The poses from +0x86C, of which 0x4bfb90 takes one by chance,
	// are rows of the same array: 0x4ce800 selects row 3 or row 0 with one index
	Matrix m_matrices[FIRST_RAGDOLL_POSE + NUM_RAGDOLL_POSES][MAX_RAGDOLL_BODIES];
	RagdollSegment m_segments[MAX_RAGDOLL_BODIES];	// +0x1E6C
	RagdollConstraint m_constraints[MAX_RAGDOLL_BODIES - 1];	// +0x1F48
	Skeleton *m_skeleton;	// +0x2240
};

RagdollTemplate *LoadRagdollTemplate(const char *name);

extern PooledList<RagdollTemplate *> g_ragdollTemplates;	// 0x00695004

// name: inferred - the driver of a car, 0x860 bytes
class Ragdoll
{
public:
	Ragdoll();
	~Ragdoll();
	void Load(const char *fileName);	// 0x004bf450, name: inferred - reads "male.ini" or "female.ini"
	void SetContacts(Array<Contact> *contacts);
	void SetRandomPose(const Matrix &matrix);
	void SetSimulated(int isSimulated);
	void SetCollisionGroup(int group);
	int Touches(RigidBody *body);
	void SetReflection(const Scene *scene);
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
	PointerList<Joint *> m_joints;	// +0x008, 0x4bf450 counts the elements with a sign and grows it as 0x4d8700 does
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
void Unk4c0010(float time, void *object);	// 0x004c0010, name: unknown - called after the first body has moved
void StopRagdoll(float time, void *object);	// 0x004c01c0

#endif
