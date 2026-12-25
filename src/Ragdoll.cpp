// File name: inferred, see Ragdoll.h.
#include "AIDriver.h"
#include "Application.h"
#include "BallJoint.h"
#include "File.h"
#include "LuaTable.h"
#include "Material.h"
#include "Protection.h"
#include "Random.h"
#include "NodeTree.h"
#include "VectorTools.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "Texture.h"

SkinModelCache g_skinModelCache;
PooledList<RagdollTemplate *> g_ragdollTemplates(16, 0);
PooledList<Ragdoll *> g_ragdolls(16, 0);
RagdollBodyName g_ragdollBodyNames[MAX_RAGDOLL_BODIES] =
{
	{ 0, "head" },
	{ 1, "upper_torso" },
	{ 2, "lower_torso" },
	{ 3, "upper_arm_l" },
	{ 4, "lower_arm_l" },
	{ 5, "upper_arm_r" },
	{ 6, "lower_arm_r" },
	{ 7, "upper_leg_l" },
	{ 8, "lower_leg_l" },
	{ 9, "upper_leg_r" },
	{ 10, "lower_leg_r" }
};

// FUNCTION: FLATOUT 0x004be500
// name: inferred - reads the animation from a file. The frames of the keys are stored with the greatest step that leaves none of them out
Skeleton::Skeleton(const char *name)
{
	File file(name, STREAM_READ | FILE_UNK8);
	int version;
	file.Read(&version, sizeof(version));
	file.Read(&m_numBones, sizeof(m_numBones));
	file.Read(&m_firstFrame, sizeof(m_firstFrame));
	file.Read(&m_endFrame, sizeof(m_endFrame));
	file.Read(&m_frameRate, sizeof(m_frameRate));
	m_bones = new Bone[m_numBones];
	unsigned int step = 0x7FFFFFFF;
	unsigned int i;
	for (i = 0; i < m_numBones; i++)
	{
		Bone &bone = m_bones[i];
		file.Read(&bone.m_numKeys, sizeof(bone.m_numKeys));
		file.Read(&bone.m_parent, sizeof(bone.m_parent));
		file.Read(&bone.m_inverse, sizeof(bone.m_inverse));
		bone.m_keys = new BoneKey[bone.m_numKeys];
		unsigned int previous = 0;
		for (unsigned int j = 0; j < bone.m_numKeys; j++)
		{
			BoneKey &key = bone.m_keys[j];
			file.Read(&key.m_frame, sizeof(key.m_frame));
			file.Read(&key.m_position, sizeof(key.m_position));
			file.Read(&key.m_rotation, sizeof(key.m_rotation));
			unsigned int difference = key.m_frame - previous;
			if (difference != 0 && difference < step)
				step = difference;
			previous = key.m_frame;
		}
	}
	m_frameStep = step;
	m_numSteps = (m_endFrame - m_firstFrame) / step + 1;
	m_keyNumbers = new unsigned char[m_numSteps * m_numBones];
	for (i = 0; i < m_numSteps; i++)
	{
		unsigned int frame = m_firstFrame + i * m_frameStep;
		unsigned char *keys = &m_keyNumbers[i * m_numBones];
		for (unsigned int j = 0; j < m_numBones; j++)
		{
			const Bone &bone = m_bones[j];
			unsigned int key;
			for (key = 0; key < bone.m_numKeys; key++)
			{
				if (bone.m_keys[key].m_frame > frame)
					break;
			}
			keys[j] = key - 1;
		}
	}
}

// FUNCTION: FLATOUT 0x004be850
// name: inferred - frees the animation
Skeleton::~Skeleton()
{
	free(m_keyNumbers);
	for (unsigned int i = 0; i < m_numBones; i++)
	{
		delete[] m_bones[i].m_keys;
		m_bones[i].m_keys = NULL;
	}
	delete[] m_bones;
}

// FUNCTION: FLATOUT 0x004be8b0
// name: inferred - places all bones as one frame of the animation has them; the mode says what the position means
void Skeleton::Animate(int mode, const Dummy *node, float position, Matrix *matrices)
{
	unsigned int frame = 0;
	unsigned int count = m_endFrame - m_firstFrame;
	switch (mode)
	{
	case 0:
		if (position < 0.0f)
			position = 0.0f;
		else if (position > 1.0f)
			position = 1.0f;
		frame = (unsigned int)floor((count - 1) * position);
		break;
	case 1:
		frame = (unsigned int)(count * position);
		break;
	case 2:
	case 3:
		frame = (unsigned int)(m_frameRate * position);
		break;
	}
	if (mode == 1 || mode == 3)
		frame %= count;
	frame = (frame - m_firstFrame) / m_frameStep % m_numSteps;
	unsigned char *keys = &m_keyNumbers[frame * m_numBones];
	unsigned int i;
	for (i = 0; i < m_numBones; i++)
	{
		Bone &bone = m_bones[i];
		unsigned char key = keys[i];
		Matrix matrix;
		matrix.SetFromQuaternion(bone.m_keys[key].m_rotation);
		matrix.bits[3][0] = 0;
		matrix.bits[3][1] = 0;
		matrix.bits[3][2] = 0;
		matrix.bits[3][3] = 0x3F800000;
		Vector3 place = bone.m_keys[key].m_position;
		bone.m_matrix = matrix;
		SetTranslation(bone.m_matrix, place);
	}
	for (i = 0; i < m_numBones; i++)
	{
		if (m_bones[i].m_parent == -1)
			UpdateBone(i, node->m_worldMatrix, matrices);
	}
}

// FUNCTION: FLATOUT 0x004bea80
// name: inferred - places the bone and all bones below it, the results take points from the model at rest to the world
void Skeleton::UpdateBone(unsigned int index, const Matrix &parent, Matrix *matrices)
{
	Bone &bone = m_bones[index];
	bone.m_worldMatrix = bone.m_matrix;
	bone.m_worldMatrix *= parent;
	matrices[index] = bone.m_inverse;
	matrices[index] *= bone.m_worldMatrix;
	for (unsigned int i = 0; i < m_numBones; i++)
	{
		if (m_bones[i].m_parent == index)
			UpdateBone(i, bone.m_worldMatrix, matrices);
	}
}

// FUNCTION: FLATOUT 0x004beb30
// name: inferred - 0x4c3290 calls it for each material of the file
Material *MakeSkinMaterial(const MaterialRecord *record, void *object)
{
	return ((SkinModel *)object)->AddMaterial(record);
}

// FUNCTION: FLATOUT 0x004beb40
// name: inferred - empty, but already in the cache
SkinModel::SkinModel()
{
	m_model = NULL;
	m_buffers = NULL;
	m_unk38 = NULL;
	m_models = NULL;
	m_nodes = NULL;
	m_dummies = NULL;
	g_skinModelCache.Add(this);
}

// FUNCTION: FLATOUT 0x004bec40
// name: inferred - takes it out of the cache and deletes all parts
SkinModel::~SkinModel()
{
	g_skinModelCache.Remove(this);
	for (Material **p = m_materials.Begin(); p != m_materials.End(); p++)
		delete *p;
	delete[] m_buffers;
	delete[] m_unk38;
	delete[] m_models;
	delete[] m_nodes;
	delete[] m_dummies;
	m_model = NULL;
}

// FUNCTION: FLATOUT 0x004bedb0
// name: inferred - reads the file and gives the model a box that holds a person
void SkinModel::Load(const char *name, const char *textureDirectory)
{
	m_name = name;
	TextureManager::SetDirectory(textureDirectory);
	g_sharedTextureDirectory[0] = '\0';
	ModelFile file;
	file.m_makeMaterial = MakeSkinMaterial;
	file.m_object = this;
	file.Load(name);
	m_buffers = file.m_buffers;
	m_unk38 = file.m_unk10;
	m_models = file.m_models;
	m_nodes = file.m_nodes;
	m_dummies = file.m_dummies;
	Model *model = NULL;
	if (m_nodes)
		model = m_nodes->m_lods.m_lods[0].m_model;
	if (model)
	{
		model->m_bounds.m_min = Vector3(-1.5f, -1.0f, -1.5f);
		model->m_bounds.m_max = Vector3(1.5f, 1.5f, 1.5f);
		model->m_bounds.m_center.Clear();
		m_model = model;
		model->m_bounds.m_radius = 2.0f;
	}
	else
	{
		m_model = NULL;
		FatalError("SkinModelCache: NO SKIN MODEL FOUND!");
	}
}

// FUNCTION: FLATOUT 0x004beea0
// name: inferred - a material of the game with the values of the file
Material *SkinModel::AddMaterial(const MaterialRecord *record)
{
	Material *material = new Material;
	material->m_name = record->m_name;
	material->m_unk14 = record->m_unk74;
	material->m_flags = record->m_flags;
	int type = record->m_type;
	material->m_shader = g_renderDevice->GetShader(type);
	material->m_unk8C = type;
	material->m_unk90 = record->m_unk74 ? g_renderDevice->GetUnk2CC(type) : g_renderDevice->GetUnk2C8(type);
	material->m_unk20.x = record->m_unkA0[0];
	material->m_unk20.y = record->m_unkA0[1];
	material->m_unk20.z = record->m_unkA0[2];
	material->m_unk20.w = record->m_unkA0[3];
	material->m_unk40.x = record->m_unkB0[0];
	material->m_unk40.y = record->m_unkB0[1];
	material->m_unk40.z = record->m_unkB0[2];
	material->m_unk40.w = record->m_unkB0[3];
	material->m_unk50.x = record->m_unk90[0];
	material->m_unk50.y = record->m_unk90[1];
	material->m_unk50.z = record->m_unk90[2];
	material->m_unk50.w = record->m_unk90[3];
	material->m_unk30.x = record->m_unkC0[0];
	material->m_unk30.y = record->m_unkC0[1];
	material->m_unk30.z = record->m_unkC0[2];
	material->m_unk30.w = record->m_unkC0[3];
	material->m_unk60 = record->m_unkD0;
	m_materials.Add(material);
	return material;
}

// FUNCTION: FLATOUT 0x004beff0
// name: inferred - new node with the shape of the skin and a texture of its own
ObjectNode *SkinModel::CreateNode(const char *texture, const char *textureDirectory)
{
	TextureManager *textures = g_textureManager;
	textures->SetDirectory(textureDirectory);
	g_sharedTextureDirectory[0] = '\0';
	Material *material = new Material(*m_materials[0]);
	material->m_texture = textures->Load(texture, 2, 0);
	DrawCall *part = new DrawCall;
	part->Copy(*m_model->m_parts[0]);
	part->m_material = material;
	Model *model = new Model;
	model->m_parts.Add(part);
	model->m_bounds = m_model->m_bounds;
	ObjectNode *node = new ObjectNode;
	node->m_lods.Add(model, 0.0f);
	node->m_lods.SetFixedLod(0);
	node->SetBounds(m_model->m_bounds);
	return node;
}

// FUNCTION: FLATOUT 0x004bf200
// name: inferred - empty, but already in the list
Ragdoll::Ragdoll()
{
	m_bodies = NULL;
	m_template = NULL;
	m_skin = NULL;
	m_isSimulated = 0;
	m_isActive = 0;
	m_unk24 = 0;
	m_collisionGroup = 0;
	m_node = NULL;
	g_ragdolls.Add(this);
}

// FUNCTION: FLATOUT 0x004bf2f0
// name: inferred - the node, its model and the material of the first part were made for this driver alone
Ragdoll::~Ragdoll()
{
	g_ragdolls.Remove(this);
	delete[] m_bodies;
	for (Joint **joint = m_joints.m_begin; joint != m_joints.m_end; joint++)
		delete *joint;
	if (m_template)
		m_template->Release();
	if (m_skin)
		m_skin->Release();
	if (m_node)
	{
		Model *model = m_node->m_lods.m_lods[0].m_model;
		DrawCall *part = model->m_parts[0];
		delete part->m_material;
		delete part;
		delete model;
		delete m_node;
	}
}

// FUNCTION: FLATOUT 0x004bf450
// name: inferred - makes the bodies and joints after the template of the driver
// Stays open: the greatest moment of inertia is taken with fcomi and fcmovb, which the compiler does not write without inline assembly.
void Ragdoll::Load(const char *fileName)
{
	m_template = LoadRagdollTemplate(fileName);
	int numBodies = m_template->m_numBodies;
	m_numBodies = numBodies;
	m_bodies = new RigidBody[numBodies];
	int i;
	for (i = 0; i < numBodies; i++)
	{
		RigidBody &body = m_bodies[i];
		const RagdollSegment &segment = m_template->m_segments[i];
		Vector3 halfSize = segment.m_dimension * 0.5f;
		Vector3 inertia;
		inertia.x = (segment.m_dimension.y * segment.m_dimension.y + segment.m_dimension.z * segment.m_dimension.z) * segment.m_mass * (1.0f / 12.0f);
		inertia.y = (segment.m_dimension.x * segment.m_dimension.x + segment.m_dimension.z * segment.m_dimension.z) * segment.m_mass * (1.0f / 12.0f);
		inertia.z = (segment.m_dimension.x * segment.m_dimension.x + segment.m_dimension.y * segment.m_dimension.y) * segment.m_mass * (1.0f / 12.0f);
		// a thin body would turn too easily about its long axis
		float smallest = Maximum(Maximum(inertia.x, inertia.y), inertia.z) * 0.1f;
		if (inertia.x < smallest)
			inertia.x = smallest;
		if (inertia.y < smallest)
			inertia.y = smallest;
		if (inertia.z < smallest)
			inertia.z = smallest;
		body.SetMatrix(m_template->m_matrices[0][i]);
		body.SetMass(segment.m_mass);
		body.SetBox(Vector3(0.0f, 0.0f, 0.0f), halfSize);
		body.m_restitution = 0.35f;
		body.SetInertia(inertia);
		body.m_shape.m_category = 16;
		body.m_shape.m_mask = 28;
		body.m_object = &body;
		body.m_ragdoll = this;
		body.m_applyForces = ApplyRagdollForces;
		body.m_unk1A4 = StopRagdoll;
		body.m_flags |= 8;
	}
	m_bodies[0].m_moved = Unk4c0010;

	int numConstraints = m_template->m_numConstraints;
	m_joints.Reserve(numConstraints);
	for (i = 0; i < numConstraints; i++)
	{
		const RagdollConstraint &constraint = m_template->m_constraints[i];
		switch (constraint.m_type)
		{
		case RAGDOLL_JOINT_BALL:
			{
				BallJoint *joint = new BallJoint;
				joint->Init();
				joint->m_links[0].m_body = &m_bodies[constraint.m_parentId];
				joint->m_links[1].m_body = &m_bodies[constraint.m_childId];
				m_bodies[constraint.m_parentId].m_links.Add(&joint->m_links[1]);
				m_bodies[constraint.m_childId].m_links.Add(&joint->m_links[0]);
				joint->SetAnchor(constraint.m_position);
				joint->SetFirstAxis(constraint.m_axis1);
				joint->SetSecondAxis(constraint.m_axis2);
				joint->m_motors[0].m_low = constraint.m_limit1.x;
				joint->m_motors[0].m_high = constraint.m_limit1.y;
				joint->m_motors[1].m_low = Maximum(constraint.m_limit1.x, -1.4959966f);
				joint->m_motors[1].m_high = Minimum(constraint.m_limit1.y, 1.4959966f);
				joint->m_motors[2].m_low = constraint.m_limit2.x;
				joint->m_motors[2].m_high = constraint.m_limit2.y;
				joint->m_motors[0].m_unk24 = 0.1f;
				joint->m_motors[1].m_unk24 = 0.1f;
				joint->m_motors[2].m_unk24 = 0.1f;
				joint->m_motors[0].m_unk20 = 0.8f;
				joint->m_motors[1].m_unk20 = 0.8f;
				joint->m_motors[2].m_unk20 = 0.8f;
				joint->m_motors[0].m_unkC = constraint.m_maxForce.x;
				joint->m_motors[1].m_unkC = constraint.m_maxForce.y;
				joint->m_motors[2].m_unkC = constraint.m_maxForce.z;
				joint->SetStartAxes();
				m_joints.Add(joint);
			}
			break;
		case RAGDOLL_JOINT_HINGE:
			{
				HingeJoint *joint = new HingeJoint;
				joint->Init();
				joint->m_links[0].m_body = &m_bodies[constraint.m_parentId];
				joint->m_links[1].m_body = &m_bodies[constraint.m_childId];
				m_bodies[constraint.m_parentId].m_links.Add(&joint->m_links[1]);
				m_bodies[constraint.m_childId].m_links.Add(&joint->m_links[0]);
				joint->SetAnchor(constraint.m_position);
				joint->SetAxis(constraint.m_axis1);
				joint->m_motor.m_unkC = constraint.m_maxForce.x;
				joint->m_motor.m_low = constraint.m_limit1.x;
				joint->m_motor.m_high = constraint.m_limit1.y;
				joint->m_motor.m_unk20 = 0.8f;
				joint->m_motor.m_unk24 = 0.1f;
				joint->SetStartRotation();
				m_joints.Add(joint);
			}
			break;
		}
	}
}

// FUNCTION: FLATOUT 0x004bfb40
// name: inferred - the bodies report what they touch to the list of the car and count as bonus 1000
void Ragdoll::SetContacts(Array<Contact> *contacts)
{
	for (int i = 0; i < m_template->m_numBodies; i++)
	{
		RigidBody &body = m_bodies[i];
		body.m_flags |= 0x2000;
		body.m_contacts = contacts;
		body.m_bonusType = 1000;
	}
}

// FUNCTION: FLATOUT 0x004bfb90
// name: inferred - places the bodies as one of the poses of the script "EjectPoseSegments" has them
void Ragdoll::SetRandomPose(const Matrix &matrix)
{
	int count = m_template->m_numBodies;
	m_state.m_unk0 = true;
	m_state.m_unk4 = 0;
	const Matrix *pose = m_template->m_matrices[FIRST_RAGDOLL_POSE + (GetRandom() & (NUM_RAGDOLL_POSES - 1))];
	for (int i = 0; i < count; i++)
	{
		Matrix place;
		place.SetProduct(pose[i], matrix);
		m_bodies[i].SetMatrix(place);
		m_bodies[i].ClearMotion();
	}
}

// FUNCTION: FLATOUT 0x004bfc90
// name: inferred - puts the bodies into the world and the node into the scene or takes them out
void Ragdoll::SetSimulated(int isSimulated)
{
	if (m_isSimulated == isSimulated)
		return;
	m_isSimulated = isSimulated;
	PhysicsWorld *physics = g_scene->m_physics;
	ActiveNodes &nodes = g_scene->m_nodes;
	if (isSimulated)
	{
		int count = m_template->m_numBodies;
		for (int i = 0; i < count; i++)
		{
			physics->Add(&m_bodies[i]);
			physics->Activate(&m_bodies[i]);
		}
		if (!m_isActive)
			nodes.m_list.Add(m_node, -1.0f);
	}
	else
	{
		int count = m_template->m_numBodies;
		for (int i = 0; i < count; i++)
		{
			physics->Deactivate(&m_bodies[i]);
			physics->Remove(&m_bodies[i]);
		}
		nodes.Remove(m_node);
		m_isActive = 0;
	}
}

// FUNCTION: FLATOUT 0x004bfd60
// name: inferred - the bodies pass through the shapes of this group
void Ragdoll::SetCollisionGroup(int group)
{
	if (group == m_collisionGroup)
		return;
	int count = m_template->m_numBodies;
	m_collisionGroup = group;
	for (int i = 0; i < count; i++)
		m_bodies[i].m_shape.m_group = group;
}

// FUNCTION: FLATOUT 0x004bfd90
// name: inferred - 1 when a body of the driver overlaps the other one, whose second box counts when it has two
int Ragdoll::Touches(RigidBody *body)
{
	int count = m_template->m_numBodies;
	if (body->m_flags & 0x80)
	{
		const CenterBox &box = body->m_boxes[1];
		for (int i = 0; i < count; i++)
		{
			if (m_bodies[i].m_box.Overlaps(m_bodies[i].m_matrix, box, body->m_matrix))
				return 1;
		}
	}
	else
	{
		const CenterBox &box = body->m_box;
		for (int i = 0; i < count; i++)
		{
			if (m_bodies[i].m_box.Overlaps(m_bodies[i].m_matrix, box, body->m_matrix))
				return 1;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004bfe60
// name: inferred - gravity and the resistance of the air, which depends on the side of the box that is turned to the wind
void ApplyRagdollForces(float time, void *object)
{
	RigidBody *body = (RigidBody *)object;
	Vector3 force = body->m_force + Vector3(0.0f, body->m_mass * -9.81f, 0.0f);
	body->m_force = force;
	float speedSquared = body->m_speed.LengthSquared();
	if (speedSquared > 1.0f)
	{
		Vector3 direction = body->m_speed;
		direction *= 1.0f / direction.Length();
		float x = body->m_matrix.m[0][0] * direction.x + body->m_matrix.m[0][1] * direction.y + body->m_matrix.m[0][2] * direction.z;
		float y = body->m_matrix.m[1][0] * direction.x + body->m_matrix.m[1][1] * direction.y + body->m_matrix.m[1][2] * direction.z;
		float z = body->m_matrix.m[2][0] * direction.x + body->m_matrix.m[2][1] * direction.y + body->m_matrix.m[2][2] * direction.z;
		float area = body->m_box.m_halfSize.x * body->m_box.m_halfSize.y * 4.0f * z * z;
		area += body->m_box.m_halfSize.x * body->m_box.m_halfSize.z * 4.0f * y * y;
		area += body->m_box.m_halfSize.z * body->m_box.m_halfSize.y * 4.0f * x * x;
		float drag = -(area * speedSquared * 0.30125f);
		body->m_force = force + direction * drag;
	}
}

// FUNCTION: FLATOUT 0x004c0010
// name: inferred - gives the places of the bodies to the skin and to the node that is drawn, and stops all bodies when they are slow.
// The original has inline assembly for the center in the world, written in C++, stays OPEN
void Unk4c0010(float time, void *object)
{
	RigidBody *body = (RigidBody *)object;
	Ragdoll *ragdoll = body->m_ragdoll;
	ragdoll->m_state.m_unk0 = true;
	TransformPoint(ragdoll->m_state.m_unk8, body->m_matrix, body->m_box.m_center);
	const RagdollTemplate *source = ragdoll->m_template;
	int i;
	for (i = 0; i < ragdoll->m_numBodies; i++)
	{
		int bone = source->m_segments[i].m_boneIndex;
		ragdoll->m_boneMatrices[bone].SetProduct(source->m_matrices[1][bone], ragdoll->m_bodies[i].m_matrix);
	}
	ObjectNode *node = ragdoll->m_node;
	node->m_matrix = ragdoll->m_bodies[0].m_matrix;
	node->m_worldMatrix = ragdoll->m_bodies[0].m_matrix;
	node->m_bones.m_count = ragdoll->m_numBodies;
	node->m_bones.m_matrices = ragdoll->m_boneMatrices;
	AddFlaggedNode(node);
	node->m_flags |= 0x200;
	if (ragdoll->m_unk24)
	{
		for (i = 0; i < ragdoll->m_numBodies; i++)
		{
			if (ragdoll->m_bodies[i].m_unk15C < 0.2f)
				return;
		}
		PhysicsWorld *physics = g_scene->m_physics;
		for (i = 0; i < ragdoll->m_numBodies; i++)
			physics->Deactivate(&ragdoll->m_bodies[i]);
	}
}

// FUNCTION: FLATOUT 0x004c01c0
// name: inferred - callback of a body: when it touched something, all bodies of the driver stop until they are moved again
void StopRagdoll(float time, void *object)
{
	Ragdoll *ragdoll = ((RigidBody *)object)->m_ragdoll;
	PhysicsWorld *physics = g_scene->m_physics;
	for (int i = 0; i < ragdoll->m_numBodies; i++)
	{
		RigidBody &body = ragdoll->m_bodies[i];
		if (!(body.m_flags & 1))
		{
			body.CollectLinks();
			body.m_unk12C = 0;
			physics->Activate(&body);
		}
		body.m_flags &= ~0x40;
	}
}

// FUNCTION: FLATOUT 0x004c0220
// name: inferred - "data/drivers/ragdoll/" is the folder of the name, see 0x41d6a0
void Ragdoll::SetSkin(const char *name, const char *textureDirectory, const char *texture)
{
	SkinModel *skin = NULL;
	for (ListNode<SkinModel *> *node = g_skinModelCache.m_next; node != &g_skinModelCache; node = node->m_next)
	{
		if (!_stricmp(name, node->m_item->m_name.c_str()))
		{
			skin = node->m_item;
			skin->AddReference();
			break;
		}
	}
	if (!skin)
	{
		skin = new SkinModel;
		skin->Load(name, textureDirectory);
	}
	m_skin = skin;
	m_node = skin->CreateNode(texture, textureDirectory);
	m_node->m_state = &m_state;
}

// FUNCTION: FLATOUT 0x004c02d0
// name: inferred - gives the texture to all materials, as Car::SetReflection does for the car
void Ragdoll::SetReflection(const Scene *scene)
{
	if (m_node && ((GameApplication *)g_application)->m_unk38)
	{
		Model *model = m_node->m_lods.m_lods[0].m_model;
		for (unsigned int i = 0; i < model->m_parts.GetCount(); i++)
		{
			m_node->m_lods.m_lods[0].m_model->m_parts[i]->m_material->m_unk4 = (int)scene->m_unk4;
			m_node->m_lods.m_lods[0].m_model->m_parts[i]->m_material->m_flags |= 0x30;
		}
	}
}

// FUNCTION: FLATOUT 0x004c0340
// name: inferred - shows the played animation instead of the simulated body, the position goes from -1 to 1
void Ragdoll::SetPose(const Matrix &matrix, float position)
{
	if (!m_isActive)
		return;
	ObjectNode *node = m_node;
	node->m_worldMatrix = matrix;
	node->m_matrix = matrix;
	AddFlaggedNode(node);
	m_state.m_unk0 = true;
	node->m_flags |= 0x200;
	m_state.m_unk8 = *(const Vector3 *)matrix.m[3];
	m_template->m_skeleton->Animate(0, m_node, (position + 1.0f) * 0.5f, m_boneMatrices);
	m_node->m_bones.m_matrices = m_boneMatrices;
	m_node->m_bones.m_count = m_numBodies;
}

// FUNCTION: FLATOUT 0x004ce5f0
// name: inferred - empty, but already in the list
RagdollTemplate::RagdollTemplate() : m_skeleton(NULL)
{
	g_ragdollTemplates.Add(this);
}

// FUNCTION: FLATOUT 0x004ce6e0
// name: inferred - takes it out of the list
RagdollTemplate::~RagdollTemplate()
{
	g_ragdollTemplates.Remove(this);
	delete m_skeleton;
	m_skeleton = NULL;
}

// FUNCTION: FLATOUT 0x004ce780
// name: inferred - each script is read once
RagdollTemplate *LoadRagdollTemplate(const char *name)
{
	for (ListNode<RagdollTemplate *> *node = g_ragdollTemplates.m_next; node != &g_ragdollTemplates; node = node->m_next)
	{
		if (!_stricmp(name, node->m_item->m_name.c_str()))
		{
			node->m_item->AddReference();
			return node->m_item;
		}
	}
	RagdollTemplate *ragdoll = new RagdollTemplate;
	ragdoll->Load(name);
	return ragdoll;
}

// FUNCTION: FLATOUT 0x004ce800
// name: inferred - reads bones, bodies, poses and joints of a driver from a script
void RagdollTemplate::Load(const char *name)
{
	m_name = name;
	LuaState lua("unnamed");
	lua.RunFile(name, 0);
	m_numBodies = Unk4D0290(0x604DEBA3, 0x604DEBA3);
	m_numConstraints = Unk4D0300(0xE8DA75EA, 0xE8DA75EA);

	LuaValue bones = lua["Bones"];
	for (ProtectedInt4D0290 boneNumber(0xE0403A6C); boneNumber != ProtectedInt4D0290(0x604DEBA3); boneNumber.Increment())
	{
		LuaStackGuard guard(lua);
		m_matrices[1][boneNumber.Decode()].SetIdentity();
		LuaValue bone = bones[boneNumber.GetNext()];
		Vector3 position = bone.GetVector3("Position");
		Vector4 orientation = bone.GetVector4("Orientation");
		Quaternion rotation;
		rotation.x = orientation.x;
		rotation.y = orientation.y;
		rotation.z = orientation.z;
		rotation.w = orientation.w;
		m_matrices[1][boneNumber.Decode()].SetFromQuaternion(rotation);
		m_matrices[1][boneNumber.Decode()].SetPosition(position);
		LuaValue modelToBone = bone["ModelToBone"];
		Matrix &matrix = m_matrices[1][boneNumber.Decode()];
		*(Vector4 *)matrix.m[0] = modelToBone[1].ToVector4();
		*(Vector4 *)matrix.m[1] = modelToBone[2].ToVector4();
		*(Vector4 *)matrix.m[2] = modelToBone[3].ToVector4();
		*(Vector4 *)matrix.m[3] = modelToBone[4].ToVector4();
	}

	LuaValue segments = lua["Segments"];
	for (ProtectedInt4D0300 segmentNumber(0, PROTECTED_PLAIN, 0); segmentNumber != ProtectedInt4D0300(0, PROTECTED_ENCODED, 0x4A99F0C3); segmentNumber.Increment())
	{
		LuaStackGuard guard(lua);
		int index = g_ragdollBodyNames[segmentNumber.Decode()].m_index;
		LuaValue segment = segments[g_ragdollBodyNames[segmentNumber.Decode()].m_name];
		Matrix &matrix = m_matrices[0][index];
		matrix.SetIdentity();
		Vector4 orientation = segment.GetVector4("Orientation");
		Quaternion rotation;
		rotation.x = orientation.x;
		rotation.y = orientation.y;
		rotation.z = orientation.z;
		rotation.w = orientation.w;
		matrix.SetFromQuaternion(rotation);
		int boneIndex = segment.GetInt("BoneIndex") - 1;
		m_segments[index].m_dimension = segment.GetVector3("Dimension");
		m_segments[index].m_mass = segment.GetFloat("Mass");
		*(Vector3 *)matrix.m[3] = segment.GetVector3("Position");
		m_segments[index].m_boneIndex = boneIndex;
		// the bone keeps the way from the model to the bone in the space of its body
		Matrix &bone = m_matrices[1][boneIndex];
		Matrix modelToBone = bone;
		Matrix bodyToModel = matrix;
		Matrix product;
		product.SetProduct(bodyToModel, modelToBone);
		Matrix inverse;
		inverse.SetInverseColumn(0, product);
		inverse.SetInverseColumn(1, product);
		inverse.SetInverseColumn(2, product);
		inverse.SetLastColumn();
		bone.Multiply(inverse);
	}

	int numPoses = 0;
	LuaValue poses = lua["EjectPoseSegments"];
	if (poses.IsTable())
	{
		numPoses = poses.GetCount();
		for (int i = 0; i < numPoses; i++)
		{
			LuaStackGuard guard(lua);
			LuaValue pose = poses[i + 1];
			for (ProtectedInt4D0300 segmentNumber(0, PROTECTED_PLAIN, 0); segmentNumber != ProtectedInt4D0300(0, PROTECTED_ENCODED, 0x4A99F0C3); segmentNumber.Increment())
			{
				int index = g_ragdollBodyNames[segmentNumber.Decode()].m_index;
				LuaValue segment = pose[g_ragdollBodyNames[segmentNumber.Decode()].m_name];
				Matrix &matrix = m_matrices[FIRST_RAGDOLL_POSE + i][index];
				matrix.SetIdentity();
				Vector4 orientation = segment.GetVector4("Orientation");
				Quaternion rotation;
				rotation.x = orientation.x;
				rotation.y = orientation.y;
				rotation.z = orientation.z;
				rotation.w = orientation.w;
				matrix.SetFromQuaternion(rotation);
				*(Vector3 *)matrix.m[3] = segment.GetVector3("Position");
			}
		}
	}
	// the poses that the script leaves out are copies of the first one
	int firstPose = numPoses > 0 ? FIRST_RAGDOLL_POSE : 0;
	for (int i = numPoses; i < NUM_RAGDOLL_POSES; i++)
	{
		for (int j = 0; j < MAX_RAGDOLL_BODIES; j++)
			m_matrices[FIRST_RAGDOLL_POSE + i][j] = m_matrices[firstPose][j];
	}

	LuaValue constraints = lua["Constraints"];
	int numConstraints = constraints.GetCount();
	m_numConstraints = numConstraints;
	for (int j = 0; j < numConstraints; j++)
	{
		LuaStackGuard guard(lua);
		LuaValue table = constraints[j + 1];
		RagdollConstraint &constraint = m_constraints[j];
		constraint.m_parentId = table.GetInt("ParentId");
		constraint.m_childId = table.GetInt("ChildId");
		constraint.m_type = table["Joint"].GetInt("Type");
		constraint.m_position = table["Joint"].GetVector3("Position");
		constraint.m_maxForce = table["Joint"].GetVector3("MaxForce");
		constraint.m_axis1 = table["Joint"].GetVector3("Axis1");
		constraint.m_limit1 = table["Joint"].GetVector2("Limit1");
		constraint.m_limit1.x *= 3.14159265f / 180.0f;
		constraint.m_limit1.y *= 3.14159265f / 180.0f;
		if (constraint.m_type == RAGDOLL_JOINT_BALL)
		{
			constraint.m_axis2 = table["Joint"].GetVector3("Axis2");
			constraint.m_limit2 = table["Joint"].GetVector2("Limit2");
			constraint.m_limit2.x *= 3.14159265f / 180.0f;
			constraint.m_limit2.y *= 3.14159265f / 180.0f;
		}
	}
	m_skeleton = new Skeleton(lua.GetString("InteriorDriverAnimationFile"));
}

// FUNCTION: FLATOUT 0x004cfd70
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CFD70(int a, int b)
{
	if (g_unk690760.IsRegistered())
	{
		ProtectedFunction function = g_unk690760.m_function;
		__int64 context = g_unk690760.m_context;
		Arguments4CFD70 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0400(a, b);
}

// FUNCTION: FLATOUT 0x004d0290
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4D0290(int a, int b)
{
	if (g_unk68DB6C.IsRegistered())
	{
		ProtectedFunction function = g_unk68DB6C.m_function;
		__int64 context = g_unk68DB6C.m_context;
		Arguments4D0290 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0580(a, b);
}

// FUNCTION: FLATOUT 0x004d0300
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4D0300(int a, int b)
{
	if (g_unk690760.IsRegistered())
	{
		ProtectedFunction function = g_unk690760.m_function;
		__int64 context = g_unk690760.m_context;
		Arguments4D0300 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0790(a, b);
}
