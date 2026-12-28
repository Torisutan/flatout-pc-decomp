// Memory helpers: a heap for small blocks, pools of equal items, an array of pointers, and small data helpers that follow them in the exe.
// File name: inferred (functions 0x4d86c0..0x4d9040 are neighbours and share these classes).
#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern "C" void *malloc(size_t size);	// 0x005eb023
extern "C" void *memmove(void *destination, const void *source, size_t size);	// 0x005e62a0

// name: sdk - the global operators of C++; the game calls malloc (0x5eb023) and free (0x5e819d) wherever it uses them.
// new[] and delete[] also exist as 0x4d86a0 and 0x4d86b0, new as 0x4d8690.
inline void *operator new(size_t size) { return malloc(size); }
inline void *operator new[](size_t size) { return malloc(size); }
// 0x4ca150 calls two of them:
// INSTANCE: FLATOUT 0x004d86a0 ??_U@YAPAXI@Z
// INSTANCE: FLATOUT 0x004d8690 ??2@YAPAXI@Z
// INSTANCE: FLATOUT 0x004d86b0 ??_V@YAXPAX@Z
// The library class exception uses the copy that is not expanded:
// INSTANCE: FLATOUT 0x0062b920 ??3@YAXPAX@Z
inline void operator delete(void *memory) { free(memory); }
inline void operator delete[](void *memory) { free(memory); }

// name: inferred - three pointers to 4-byte elements: first, one past the last, end of the allocation (0x4d86c0, 0x4d8700)
class PointerArray
{
public:
	PointerArray() : m_begin(0), m_end(0), m_capacity(0) {}
	PointerArray(int capacity)
	{
		m_begin = 0;
		m_end = 0;
		m_capacity = 0;
		Reserve(capacity);
	}
	~PointerArray() { free(m_begin); }

	void Reserve(int capacity);
	void Grow();
	int GetCount() const { return m_end - m_begin; }
	void *&operator[](int index) { return m_begin[index]; }
	void Clear() { m_end = m_begin; }
	void Add(void *item)
	{
		if (m_capacity == m_end)
			Grow();
		*m_end++ = item;
	}
	// name: inferred - moves the later elements up, expanded in 0x475e60
	void Insert(void **item, void *newItem)
	{
		unsigned int offset = (char *)item - (char *)m_begin;
		unsigned int used = (char *)m_end - (char *)m_begin;
		if (m_capacity == m_end)
			Grow();
		item = (void **)((char *)m_begin + offset);
		if (offset < used)
			memmove(item + 1, item, used - offset);
		*item = newItem;
		m_end++;
	}
	void Erase(void **item)
	{
		int count = m_end - item;
		if (count > 1)
			memmove(item, item + 1, (count - 1) * sizeof(void *));
		m_end--;
	}

	void **m_begin;		// +0x00
	void **m_end;		// +0x04
	void **m_capacity;	// +0x08
};

// name: inferred - a PointerArray with typed elements; the loops over windows in 0x4dda00 and 0x4e37b0 walk it by pointer
template <class T> class PointerList : public PointerArray
{
public:
	PointerList() {}
	explicit PointerList(int capacity) : PointerArray(capacity) {}	// expanded in 0x4ad3a0

	// name: inferred - expanded in 0x4e93b0, which reads both pointers again behind it
	bool IsEmpty() const { return m_end == m_begin; }
	T *Begin() const { return (T *)m_begin; }
	T *End() const { return (T *)m_end; }
	T &operator[](int index) { return Begin()[index]; }
	void Add(const T &item)
	{
		if (m_capacity == m_end)
			Grow();
		*End() = item;
		m_end++;
	}
	void Insert(T *position, const T &item) { PointerArray::Insert((void **)position, (void *)item); }
	void Erase(T *item) { PointerArray::Erase((void **)item); }
};

// name: inferred - head of a free block in the heap, the list is sorted by address (0x4d8890)
struct HeapBlock
{
	HeapBlock *m_prev;	// +0x00
	HeapBlock *m_next;	// +0x04
	unsigned int m_size;	// +0x08
};

// name: inferred - head of a piece of memory the heap got from malloc (0x4d8750)
struct HeapChunk
{
	unsigned int m_size;	// +0x00
	HeapChunk *m_next;	// +0x04
};

// name: inferred - first-fit heap; the byte behind the requested size holds the number of unused bytes of the block
class Heap
{
public:
	Heap() {}
	// name: inferred - gets a first chunk of the largest size at once, later ones have chunkSize. The start-up functions 0x62f280, 0x62f410, 0x62f830,
	// 0x62f8b0 and 0x62f900 do this for the five global heaps
	Heap(unsigned int maxSize, unsigned int chunkSize) : m_chunks(NULL), m_free(NULL), m_maxSize(maxSize), m_chunkSize(chunkSize)
	{
		HeapChunk *chunk = (HeapChunk *)malloc(maxSize);
		chunk->m_size = maxSize;
		chunk->m_next = m_chunks;
		m_chunks = chunk;
		void *memory = chunk + 1;
		((unsigned char *)memory)[maxSize - sizeof(HeapChunk) - 1] = 1;
		Free(memory, maxSize - sizeof(HeapChunk) - 1);
	}
	~Heap() {}	// evidence: the start-up functions register an empty function for the end of the program, 0x630540 for one

	void *Alloc(unsigned int size, unsigned int *blockSize);	// 0x004d8750
	void *Alloc(unsigned int size);	// 0x004d8860
	void Free(void *memory, unsigned int size);	// 0x004d8890
	void *Realloc(void *memory, unsigned int oldSize, unsigned int newSize);	// 0x004d8920

	// name: inferred - makes all chunks free again, expanded in 0x4a4040
	void FreeAll()
	{
		HeapChunk *chunk = m_chunks;
		m_free = NULL;
		while (chunk)
		{
			HeapChunk *next = chunk->m_next;
			void *memory = chunk + 1;
			unsigned int size = chunk->m_size - sizeof(HeapChunk);
			((unsigned char *)memory)[size - 1] = 1;
			Free(memory, size - 1);
			chunk = next;
		}
	}

private:
	static unsigned int GetBlockSize(unsigned int size)
	{
		size = (size + 5) & ~3;
		if (size < sizeof(HeapBlock))
			size = sizeof(HeapBlock);
		return size;
	}
	// name: inferred - expanded twice in 0x4d8750, which tests the answer only the first time; the block is NULL when none is large enough
	bool FindFree(unsigned int size, HeapBlock *&block)
	{
		for (block = m_free; block; block = block->m_next)
		{
			if (block->m_size >= size)
				return true;
		}
		return false;
	}
	void Split(HeapBlock *block, unsigned int used, unsigned int rest)
	{
		HeapBlock *tail = (HeapBlock *)((char *)block + used);
		HeapBlock *next = block->m_next;
		HeapBlock *prev = block->m_prev;
		tail->m_prev = prev;
		tail->m_next = next;
		tail->m_size = rest;
		if (next)
			next->m_prev = tail;
		if (prev)
			prev->m_next = tail;
		if (m_free == block)
			m_free = tail;
	}
	void Unlink(HeapBlock *block)
	{
		if (block == m_free)
			m_free = block->m_next;
		if (block->m_next)
			block->m_next->m_prev = block->m_prev;
		if (block->m_prev)
			block->m_prev->m_next = block->m_next;
	}

public:
	HeapChunk *m_chunks;	// +0x00
	HeapBlock *m_free;		// +0x04
	unsigned int m_maxSize;	// +0x08, the string allocators return it as max_size()
	unsigned int m_chunkSize;	// +0x0C
};

// name: inferred - what a pool does when it is empty (0x4d8b50)
enum
{
	POOL_FATAL = 0,		// reports "Out of poolmememory!"
	POOL_SAME = 1,		// the next block has the same size, set by 0x4aa7f0
	POOL_DOUBLE = 2,	// the next block holds twice as many items
	POOL_FIXED = 3		// keeps its first block only
};

// name: inferred - memory of a pool. The last 8 bytes of a block hold the address and the size of the next one (0x4d8b50, 0x4d8cc0)
struct PoolBlock
{
	PoolBlock() : m_memory(NULL), m_size(0) {}
	PoolBlock(char *memory, unsigned int size) : m_memory(memory), m_size(size) {}
	PoolBlock GetNext() const { return PoolBlock(*(char **)(m_memory + m_size - 8), *(unsigned int *)(m_memory + m_size - 4)); }
	void SetNext(const PoolBlock &next)
	{
		*(char **)(m_memory + m_size - 8) = next.m_memory;
		*(unsigned int *)(m_memory + m_size - 4) = next.m_size;
	}

	char *m_memory;			// +0x00
	unsigned int m_size;	// +0x04
};

// name: inferred - items of one size, free ones linked through their first 4 bytes. "pool" is the word in its error text
class MemoryPool
{
public:
	MemoryPool() {}
	// name: inferred - expanded in 0x4aa7f0 and 0x4c0d70
	MemoryPool(unsigned int itemSize, unsigned int itemsPerBlock, int growMode) : m_free(NULL), m_itemSize(itemSize), m_itemsPerBlock(itemsPerBlock)
	{
		m_growMode = growMode;
	}

	// name: inferred - the same with a first block, in the start-up functions 0x62f340, 0x62f360 and 0x62f3d0
	MemoryPool(unsigned int itemSize, unsigned int itemsPerBlock, int growMode, bool addBlock) : m_free(NULL), m_itemSize(itemSize), m_itemsPerBlock(itemsPerBlock)
	{
		m_growMode = growMode;
		if (addBlock)
			AddBlock();
	}

	void AddBlock();	// 0x004d8b50
	void AddBlockSorted();	// 0x004d8be0
	void FreeBlocks();	// 0x004d8cc0
	void Reset();	// 0x004d8d00
	// name: inferred - puts the item back at its place in the sorted list, expanded in 0x4de2e0
	void Free(void *item)
	{
		void *free = m_free;
		if (!free || item < free)
		{
			*(void **)item = m_free;
			m_free = item;
			return;
		}
		while (*(void **)free && *(void **)free <= item)
			free = *(void **)free;
		*(void **)item = *(void **)free;
		*(void **)free = item;
	}
	// name: inferred - the item becomes the first free one, expanded with Take in 0x460780
	void Put(void *item)
	{
		*(void **)item = m_free;
		m_free = item;
	}
	void *Take()
	{
		if (!m_free)
		{
			AddBlock();
			if (!m_free)
				return NULL;
		}
		void *item = m_free;
		m_free = *(void **)m_free;
		return item;
	}
	void *Alloc()
	{
		if (!m_free)
		{
			AddBlockSorted();
			if (!m_free)
				return NULL;
		}
		void *item = m_free;
		m_free = *(void **)item;
		return item;
	}

private:
	static void *LinkItems(char *memory, unsigned int size, unsigned int itemSize, void *next)
	{
		char *item = memory + size - 8 - itemSize;
		*(void **)item = next;
		for (char *prev = item - itemSize; prev != memory; prev -= itemSize)
		{
			*(void **)prev = item;
			item = prev;
		}
		*(void **)memory = item;
		return memory;
	}

	void *m_free;			// +0x00
	unsigned int m_itemSize;	// +0x04
	unsigned int m_itemsPerBlock;	// +0x08
	PoolBlock m_blocks;		// +0x0C
	int m_growMode;			// +0x14
};

// name: inferred - value of a hex digit in lower case
inline char HexDigit(char c)
{
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	return c - '0';
}

void FatalError(const char *format, ...);	// 0x004d8af0
extern char g_guidString[33];	// 0x006bda18
extern unsigned char g_guid[16];	// 0x006c52f8
extern unsigned int g_crcTable[256];	// 0x00693f68
unsigned int Crc32(const void *data, unsigned int length, unsigned int *crc);	// 0x004d8dc0
unsigned int Crc32(const char *string);	// 0x004d8e80
const char *GuidToString(const unsigned char *guid);	// 0x004d8ea0
const unsigned char *StringToGuid(const char *string);	// 0x004d8f40
int GetFileName(const char *path, char *name, bool lowerCase);	// 0x004d9040

#endif
