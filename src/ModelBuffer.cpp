// Vertices, indices and other data of a model.
// File name: inferred (one function, 0x4c2c20, between the functions of the model file).
#include <stdlib.h>
#include "Model.h"
#include "RenderDevice.h"

// FUNCTION: FLATOUT 0x004c2c20
// name: inferred - releases the buffer or frees the memory
ModelBuffer::~ModelBuffer()
{
	switch (m_type)
	{
	case BUFFER_VERTICES:
		m_vertices->Release();
		break;
	case BUFFER_INDICES:
		m_indices->Release();
		break;
	case BUFFER_MEMORY:
	case BUFFER_MEMORY2:
		free(m_memory);
		break;
	}
}
