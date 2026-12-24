// std::string and std::wstring with an allocator that takes memory from the game's own heaps.
// File name: inferred (all string code of the game calls 0x4d8750 and 0x4d8890 with one of the two heaps below).
#ifndef GAMESTRING_H
#define GAMESTRING_H

#include <string>
#include "Memory.h"

extern Heap g_stringHeap;		// 0x00695f44
extern Heap g_wideStringHeap;	// 0x00695f54

// name: inferred - which heap a character type uses
inline Heap &GetStringHeap(const char *) { return g_stringHeap; }
inline Heap &GetStringHeap(const wchar_t *) { return g_wideStringHeap; }

// name: inferred - the members are what basic_string of VC 7.1 asks of its allocator
template <class T> class HeapAllocator
{
public:
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef T value_type;

	template <class U> struct rebind
	{
		typedef HeapAllocator<U> other;
	};

	HeapAllocator() {}
	HeapAllocator(const HeapAllocator &) {}
	template <class U> HeapAllocator(const HeapAllocator<U> &) {}

	pointer allocate(size_type count)
	{
		unsigned int size = count * sizeof(T);
		unsigned int blockSize;
		unsigned char *memory = (unsigned char *)GetStringHeap((pointer)0).Alloc(size, &blockSize);
		if (memory)
			memory[size] = (unsigned char)(blockSize - size);
		return (pointer)memory;
	}
	void deallocate(pointer memory, size_type count) { GetStringHeap((pointer)0).Free(memory, count * sizeof(T)); }
	size_type max_size() const { return GetStringHeap((pointer)0).m_maxSize; }
};

template <class T, class U> inline bool operator==(const HeapAllocator<T> &, const HeapAllocator<U> &) { return true; }
template <class T, class U> inline bool operator!=(const HeapAllocator<T> &, const HeapAllocator<U> &) { return false; }

typedef std::basic_string<char, std::char_traits<char>, HeapAllocator<char> > String;
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, HeapAllocator<wchar_t> > WideString;

// functions of the class that the exe keeps as separate copies
// INSTANCE: FLATOUT 0x00402f00 ?append@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@PBD@Z
// INSTANCE: FLATOUT 0x00402f20 ?append@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@PBDI@Z
// INSTANCE: FLATOUT 0x00403030 ?append@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x0040dd30 ??$?HDU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@0@ABV10@PBD@Z
// INSTANCE: FLATOUT 0x00426c80 ?append@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@ID@Z
// INSTANCE: FLATOUT 0x00403130 ?assign@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x00403230 ?erase@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@II@Z
// INSTANCE: FLATOUT 0x004be480 ??$?HDU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@0@PBDABV10@@Z
// INSTANCE: FLATOUT 0x004a61d0 ?erase@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAE?AViterator@12@V312@0@Z
// INSTANCE: FLATOUT 0x00403350 ?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@IAEXII@Z
// INSTANCE: FLATOUT 0x004034c0 ?allocate@?$HeapAllocator@D@@QAEPADI@Z
// INSTANCE: FLATOUT 0x004034f0 ?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@IAEX_NI@Z
// INSTANCE: FLATOUT 0x0043b0c0 ?assign@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x0043b1e0 ?_Copy@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@IAEXII@Z
// INSTANCE: FLATOUT 0x00477c40 ?erase@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@II@Z
// INSTANCE: FLATOUT 0x0043b350 ?allocate@?$HeapAllocator@G@@QAEPAGI@Z
// INSTANCE: FLATOUT 0x0043af30 ?assign@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@PBGI@Z
// INSTANCE: FLATOUT 0x0043acf0 ?assign@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@PBG@Z
// INSTANCE: FLATOUT 0x0043ad10 ?append@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@PBGI@Z
// INSTANCE: FLATOUT 0x0043ae30 ?append@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x0043b020 ?_Grow@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@IAE_NI_N@Z
// INSTANCE: FLATOUT 0x0043b980 ?_Tidy@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@IAEX_NI@Z
// INSTANCE: FLATOUT 0x0043b9e0 ??1?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAE@XZ
// INSTANCE: FLATOUT 0x004036a0 ?c_str@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QBEPBDXZ
// INSTANCE: FLATOUT 0x004036b0 ??1?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAE@XZ
// INSTANCE: FLATOUT 0x0040dbe0 ??0?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAE@PBD@Z
// INSTANCE: FLATOUT 0x0040dc30 ?assign@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@PBD@Z
// INSTANCE: FLATOUT 0x00426c60 ??Y?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV01@D@Z
// INSTANCE: FLATOUT 0x00426c70 ?size@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QBEIXZ
// INSTANCE: FLATOUT 0x0040dc50 ?assign@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@PBDI@Z
// INSTANCE: FLATOUT 0x00443c70 ??$?8DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@YA_NABV?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@0@PBD@Z
// INSTANCE: FLATOUT 0x00443ca0 ?compare@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QBEHIIPBDI@Z
// INSTANCE: FLATOUT 0x004e6d50 ?append@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@IG@Z
// INSTANCE: FLATOUT 0x004e6e20 ??$_Construct@Viterator@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEXViterator@01@0Uforward_iterator_tag@1@@Z
// INSTANCE: FLATOUT 0x004e6f00 ?replace@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@IIABV12@II@Z
// INSTANCE: FLATOUT 0x00464f60 ??$?9DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@YA_NABV?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@0@PBD@Z
// exception handlers of the two _Copy functions, their tables are the same as in the exe
// The library class exception of libcmt, base of the errors the containers throw:
// INSTANCE: FLATOUT 0x004032b0 ?_Grow@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@IAE_NI_N@Z
// INSTANCE: FLATOUT 0x0040cfa0 ??_E?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEPAXI@Z
// INSTANCE: FLATOUT 0x0040dc10 ??4?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV01@ABV01@@Z
// INSTANCE: FLATOUT 0x004d9c80 ?insert@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@QAEAAV12@IID@Z
// INSTANCE: FLATOUT 0x00420af0 ??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
// INSTANCE: FLATOUT 0x00420e50 ??1logic_error@std@@UAE@XZ
// INSTANCE: FLATOUT 0x00632e2c ??_7logic_error@std@@6B@
// INSTANCE: FLATOUT 0x00632e38 ??_7length_error@std@@6B@
// INSTANCE: FLATOUT 0x00421460 ??0length_error@std@@QAE@ABV01@@Z
// INSTANCE: FLATOUT 0x00421060 ??0logic_error@std@@QAE@ABV01@@Z
// INSTANCE: FLATOUT 0x00421410 ??_Glogic_error@std@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x005e6849 ??1exception@@UAE@XZ
// INSTANCE: FLATOUT 0x0064f730 ??_7exception@@6B@
// INSTANCE: FLATOUT 0x0064f75c ??_7type_info@@6B@
// INSTANCE: FLATOUT 0x0062ece0 __ehhandler$?_Copy@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@IAEXII@Z
// INSTANCE: FLATOUT 0x0062ecf0 __ehhandler$?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@IAEXII@Z

#endif
