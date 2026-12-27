// File name: inferred (0x4c3290 reads the model files and is the only caller of 0x4c31c0).
#include "File.h"
#include "DeviceBuffers.h"
#include "Protection.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x004c31c0
// name: inferred - reads characters up to a zero or the end of the file, second copy of 0x4237c0
static String ReadString(File *file)
{
	static String text;	// 0x006c605c
	text = "";
	char character = file->ReadChar();
	while (character)
	{
		if (file->IsAtEnd())
			break;
		text += character;
		character = file->ReadChar();
	}
	return text;
}

// FUNCTION: FLATOUT 0x004c3290
// name: inferred - reads a model file, 0x460be0 does the same with a file in memory
// The type of a buffer and the number of bytes skipped in a material are encoded
void ModelFile::Load(const char *name)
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

	File file(name, STREAM_READ | FILE_UNK8);
	int version;	// not checked
	file.Read(&version, sizeof(version));

	int header[16];		// the records of the file
	Material *materials[512];
	MaterialRecord record;
	int numMaterials;
	file.Read(&numMaterials, sizeof(numMaterials));
	for (int i = 0; i < numMaterials; i++)
	{
		int unk;
		file.Read(&unk, sizeof(unk));
		record.m_name = ReadString(&file);
		int unk7C;
		int type;
		int unk80;
		int unk84;
		file.Read(&record.m_unk74, sizeof(record.m_unk74));
		file.Read(&record.m_flags, sizeof(record.m_flags));
		file.Read(&unk7C, sizeof(unk7C));
		file.Read(&type, sizeof(type));
		file.Read(&unk80, sizeof(unk80));
		file.Read(&unk84, sizeof(unk84));
		record.m_type = type;
		record.m_unk7C[0] = unk7C;
		record.m_unk7C[1] = unk80;
		record.m_unk7C[2] = unk84;
		file.Skip(ProtectedInt4C4CE0(0x77A86472).Decode());	// 6 * sizeof(int)
		file.Read(record.m_unk90, sizeof(record.m_unk90));
		file.Read(record.m_unkA0, sizeof(record.m_unkA0));
		file.Read(record.m_unkB0, sizeof(record.m_unkB0));
		file.Read(record.m_unkC0, sizeof(record.m_unkC0));
		file.Read(&record.m_unkD0, sizeof(record.m_unkD0));
		record.m_textureName = ReadString(&file);
		record.m_unk38 = ReadString(&file);
		record.m_unk54 = ReadString(&file);
		materials[i] = m_makeMaterial(&record, m_object);
	}

	file.Read(header, sizeof(int));
	int numBuffers = header[0];
	m_buffers = new ModelBuffer[numBuffers];
	for (int j = 0; j < numBuffers; j++)
	{
		ModelBuffer &buffer = m_buffers[j];
		int type;
		file.Read(&type, sizeof(type));
		ProtectedInt4C4B60 encoded(type, PROTECTED_PLAIN, 0);
		if (encoded == ProtectedInt4C4B60(0, PROTECTED_ENCODED, 0x2D6F6774))	// BUFFER_VERTICES
		{
			file.Read(header, 4 * sizeof(int));
			int count = header[1];
			int size = header[2];
			DWORD format = header[3];
			VertexBuffer *vertices = g_renderDevice->CreateVertexBuffer(format, size, count, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
			if (!vertices)
				FatalError("Cannot create vertex buffers");
			void *memory = vertices->Lock(0, 0, 0);
			if (!memory)
				FatalError("Cannot lock vertex buffers");
			file.Read(memory, count * size);
			vertices->Unlock();
			buffer.m_type = BUFFER_VERTICES;
			buffer.m_count = count;
			buffer.m_elementSize = size;
			buffer.m_format = format;
			buffer.m_vertices = vertices;
		}
		else if (encoded == ProtectedInt4C4B60(0, PROTECTED_ENCODED, 0x64E12B83))	// BUFFER_INDICES
		{
			file.Read(header, 2 * sizeof(int));
			int count = header[1];
			IndexBuffer *indices = g_renderDevice->CreateIndexBuffer(count, D3DUSAGE_WRITEONLY, D3DPOOL_MANAGED);
			if (!indices)
				FatalError("Cannot create index buffers");
			void *memory = indices->Lock(0, 0, 0);
			if (memory)
			{
				file.Read(memory, count * sizeof(short));
				indices->Unlock();
			}
			buffer.m_type = BUFFER_INDICES;
			buffer.m_count = count;
			buffer.m_elementSize = sizeof(short);
			buffer.m_format = 0;
			buffer.m_indices = indices;
		}
		else if (encoded == ProtectedInt4C4B60(0, PROTECTED_ENCODED, 0xC6F10EB2))	// BUFFER_MEMORY
		{
			file.Read(header, 3 * sizeof(int));
			int count = header[1];
			int size = header[2];
			char *memory = new char[count * size];
			file.Read(memory, count * size);
			buffer.m_type = BUFFER_MEMORY;
			buffer.m_count = count;
			buffer.m_elementSize = size;
			buffer.m_format = 0;
			buffer.m_memory = memory;
		}
		else
			FatalError("Invalid stream in file<%s>", name);
	}

	int numParts;
	file.Read(&numParts, sizeof(numParts));
	if (numParts)
		m_unk10 = new DrawCall[numParts];
	m_unk0 = numParts;
	for (int k = 0; k < numParts; k++)
	{
		file.Read(header, 7 * sizeof(int));
		int material = header[1];
		int numVertices = header[2];
		int format = header[3];
		int numPrimitives = header[4];
		int primitiveType = header[5];
		int numIndices = header[6];
		DrawCall &part = m_unk10[k];
		part.m_material = materials[material];
		part.m_numVertices = (unsigned short)numVertices;
		part.m_format = format;
		part.m_memory = NULL;
		part.m_indices = NULL;
		part.m_numPrimitives = (unsigned short)numPrimitives;
		part.m_primitiveType = (D3DPRIMITIVETYPE)primitiveType;
		part.m_numIndices = (unsigned short)numIndices;
		file.Skip(2 * sizeof(Vector3));		// center and half of the size
		file.Read(header, sizeof(int));
		int numUsed = header[0];
		for (int n = 0; n < numUsed; n++)
		{
			file.Read(header, 2 * sizeof(int));
			int index = header[0];
			int offset = header[1];
			ModelBuffer &buffer = m_buffers[index];
			switch (buffer.m_type)
			{
			case BUFFER_VERTICES:
				part.m_unk20 = (short)(offset / buffer.m_elementSize);
				part.m_vertexSize = buffer.m_elementSize;
				part.m_vertexBuffer = buffer.m_vertices;
				break;
			case BUFFER_INDICES:
				part.m_firstIndex = (short)(offset / 2);
				part.m_indexBuffer = buffer.m_indices;
				break;
			case BUFFER_MEMORY:
				part.m_memory = buffer.m_memory + offset;
				break;
			}
		}
		part.m_firstVertex = 0;
		if (part.m_material->m_unk14)
		{
			part.m_unk8 = 0x80000C00;
			part.m_unk8 |= part.m_material->m_unk90;
		}
		else
		{
			part.m_unk8 = 0xC00;
			part.m_unk8 |= part.m_material->m_unk90;
		}
	}

	int numModels;
	file.Read(&numModels, sizeof(numModels));
	if (numModels)
		m_models = new Model[numModels];
	m_unk4 = numModels;
	for (int m = 0; m < numModels; m++)
	{
		Model &model = m_models[m];
		int unk[2];
		file.Read(&unk[0], sizeof(unk[0]));
		file.Read(&unk[1], sizeof(unk[1]));
		String modelName = ReadString(&file);
		Vector3 box[2];		// center and half of the size
		file.Read(box, sizeof(box));
		file.Skip(sizeof(int));
		model.m_bounds.m_min.SetDifference(box[0], box[1]);
		model.m_bounds.m_max.SetSum(box[0], box[1]);
		model.m_bounds.m_center = box[0];
		model.m_bounds.m_radius = GetLength(box[1]);
		int numUsed;
		file.Read(&numUsed, sizeof(numUsed));
		for (int n = 0; n < numUsed; n++)
		{
			int index;
			file.Read(&index, sizeof(index));
			model.m_parts.Add(&m_unk10[index]);
		}
	}

	int numNodes;
	file.Read(&numNodes, sizeof(numNodes));
	m_unk8 = numNodes;
	if (numNodes)
		m_nodes = new ObjectNode[numNodes];
	for (int o = 0; o < numNodes; o++)
	{
		ObjectNode &node = m_nodes[o];
		node.m_matrix.SetIdentity();
		node.m_worldMatrix.SetIdentity();
		int unk[3];
		file.Read(&unk[0], sizeof(unk[0]));
		node.m_name = ReadString(&file);
		String parentName = ReadString(&file);
		file.Read(&unk[1], sizeof(unk[1]));
		file.Read(&unk[2], sizeof(unk[2]));
		Matrix matrix;
		file.Read(&matrix, sizeof(matrix));
		node.m_matrix = matrix;
		node.m_worldMatrix = matrix;
		int numLods;
		file.Read(&numLods, sizeof(numLods));
		for (int n = 0; n < numLods; n++)
		{
			int index;
			file.Read(&index, sizeof(index));
			node.m_lods.Add(&m_models[index], n * 10.0f);
		}
		Model *model = node.m_lods.m_lods[0].m_model;
		if (model)
			node.SetBounds(model->m_bounds);
	}

	int numDummies;
	file.Read(&numDummies, sizeof(numDummies));
	m_unkC = numDummies;
	if (numDummies)
		m_dummies = new Dummy[numDummies];
	for (int d = 0; d < numDummies; d++)
	{
		Dummy &dummy = m_dummies[d];
		dummy.m_matrix.SetIdentity();
		dummy.m_worldMatrix.SetIdentity();
		int unk[2];
		file.Read(&unk[0], sizeof(unk[0]));
		dummy.m_name = ReadString(&file);
		String parentName = ReadString(&file);
		file.Read(&unk[1], sizeof(unk[1]));
		Matrix matrix;
		file.Read(&matrix, sizeof(matrix));
		dummy.m_matrix = matrix;
		dummy.m_worldMatrix = matrix;
	}
	file.Close();
}

// FUNCTION: FLATOUT 0x004c4700
// name: inferred - see MaterialRecord
MaterialRecord::MaterialRecord()
{
}

// FUNCTION: FLATOUT 0x004c4730
// name: inferred - see MaterialRecord
MaterialRecord::~MaterialRecord()
{
}
