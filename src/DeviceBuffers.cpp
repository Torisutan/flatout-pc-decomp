// File name: inferred, see DeviceBuffers.h.
#include "DeviceBuffers.h"
#include "RenderDevice.h"

DWORD g_bufferUsage;
int g_bufferMemory;

// FUNCTION: FLATOUT 0x0050d000
// name: inferred - makes the buffer at once
IndexBuffer::IndexBuffer(int numIndices, DWORD usage, D3DPOOL pool)
{
	m_buffer = NULL;
	m_data = NULL;
	m_offset = 0;
	m_firstIndex = 0;
	m_numIndices = numIndices;
	m_size = numIndices * sizeof(unsigned short);
	m_freeIndices = m_numIndices;
	m_freeSize = m_size;
	m_isEmpty = true;
	m_usage = usage | g_bufferUsage;
	m_pool = pool;
	Create();
}

// FUNCTION: FLATOUT 0x0050d070
// name: inferred - leaves the list of the device and gives the memory back
IndexBuffer::~IndexBuffer()
{
	ListNode<IndexBuffer *> *node = g_openDevice->m_indexBuffers.Find(this);
	if (node != &g_openDevice->m_indexBuffers)
		g_openDevice->m_indexBuffers.Remove(node);
	Free();
}

// FUNCTION: FLATOUT 0x0050d0f0
// name: inferred - also after the device was lost
void IndexBuffer::Create()
{
	if (!m_buffer)
	{
		g_direct3DDevice->CreateIndexBuffer(m_size, m_usage, D3DFMT_INDEX16, m_pool, &m_buffer, NULL);
		g_bufferMemory += m_size;
		m_isEmpty = true;
	}
	m_firstIndex = 0;
	m_offset = 0;
	m_freeIndices = m_numIndices;
	m_freeSize = m_size;
}

// FUNCTION: FLATOUT 0x0050d150
// name: inferred - any part
void *IndexBuffer::Lock(int offset, int size, DWORD flags)
{
	m_data = NULL;
	if (m_buffer && FAILED(m_buffer->Lock(offset, size, &m_data, flags)))
		return NULL;
	return m_data;
}

// FUNCTION: FLATOUT 0x0050d190
// name: inferred - the next free part, starts again from the front when it is too small
void *IndexBuffer::Lock(int size)
{
	if (m_buffer)
	{
		DWORD flags = D3DLOCK_NOOVERWRITE;
		if (size > m_freeSize)
			Reset();
		if (!m_offset)
			flags = D3DLOCK_DISCARD;
		if (FAILED(m_buffer->Lock(m_offset, size, &m_data, flags)))
		{
			m_data = NULL;
			m_lockedSize = 0;
			return NULL;
		}
	}
	m_lockedSize = size;
	return m_data;
}

// FUNCTION: FLATOUT 0x0050d200
// name: inferred - a dynamic buffer goes on behind the part that was locked
int IndexBuffer::Unlock()
{
	int result = 1;
	if (m_data && m_buffer)
	{
		if (m_usage & D3DUSAGE_DYNAMIC)
		{
			m_offset += m_lockedSize;
			m_freeSize -= m_lockedSize;
			int numIndices = m_lockedSize >> 1;
			m_firstIndex += numIndices;
			m_freeIndices -= numIndices;
		}
		m_data = NULL;
		m_isEmpty = false;
		result = SUCCEEDED(m_buffer->Unlock());
	}
	return result;
}

// FUNCTION: FLATOUT 0x0050d250
// name: inferred - makes the buffer at once
VertexBuffer::VertexBuffer(DWORD format, int vertexSize, int numVertices, DWORD usage, D3DPOOL pool)
{
	m_buffer = NULL;
	m_data = NULL;
	m_offset = 0;
	m_firstVertex = 0;
	m_isEmpty = true;
	m_format = format;
	m_vertexSize = vertexSize;
	m_size = vertexSize * numVertices;
	m_numVertices = numVertices;
	m_freeSize = m_size;
	m_freeVertices = m_numVertices;
	m_usage = usage | g_bufferUsage;
	m_pool = pool;
	Create();
}

// FUNCTION: FLATOUT 0x0050d2d0
// name: inferred - leaves the list of the device and gives the memory back
VertexBuffer::~VertexBuffer()
{
	ListNode<VertexBuffer *> *node = g_openDevice->m_vertexBuffers.Find(this);
	if (node != &g_openDevice->m_vertexBuffers)
		g_openDevice->m_vertexBuffers.Remove(node);
	Free();
}

// FUNCTION: FLATOUT 0x0050d350
// name: inferred - also after the device was lost
void VertexBuffer::Create()
{
	if (!m_buffer && g_direct3DDevice)
	{
		g_direct3DDevice->CreateVertexBuffer(m_size, m_usage, 0, m_pool, &m_buffer, NULL);
		m_isEmpty = true;
		g_bufferMemory += m_size;
	}
	Reset();
}

// FUNCTION: FLATOUT 0x0050d3b0
// name: inferred - any part
void *VertexBuffer::Lock(int offset, int size, DWORD flags)
{
	if (m_buffer && FAILED(m_buffer->Lock(offset, size, &m_data, flags)))
	{
		m_data = NULL;
		m_lockedSize = 0;
		return NULL;
	}
	m_lockedSize = size;
	return m_data;
}

// FUNCTION: FLATOUT 0x0050d400
// name: inferred - the next free part, starts again from the front when it is too small
void *VertexBuffer::Lock(int size)
{
	if (m_buffer)
	{
		DWORD flags = D3DLOCK_NOOVERWRITE;
		if (size > m_freeSize)
			Reset();
		if (!m_offset)
			flags = D3DLOCK_DISCARD;
		if (FAILED(m_buffer->Lock(m_offset, size, &m_data, flags)))
		{
			m_data = NULL;
			m_lockedSize = 0;
			return NULL;
		}
	}
	m_lockedSize = size;
	return m_data;
}

// FUNCTION: FLATOUT 0x0050d470
// name: inferred - a dynamic buffer goes on behind the part that was locked
int VertexBuffer::Unlock()
{
	int result = 1;
	if (m_data && m_buffer)
	{
		result = SUCCEEDED(m_buffer->Unlock());
		if (m_usage & D3DUSAGE_DYNAMIC)
		{
			m_offset += m_lockedSize;
			m_freeSize -= m_lockedSize;
			int numVertices = m_lockedSize / m_vertexSize;
			m_firstVertex += numVertices;
			m_freeVertices -= numVertices;
		}
		m_data = NULL;
		m_isEmpty = false;
	}
	return result;
}
