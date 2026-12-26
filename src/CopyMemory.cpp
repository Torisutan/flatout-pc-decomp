// File name: inferred, see CopyMemory.h.
#include <stddef.h>
#include "CopyMemory.h"

CopyMemoryFunction g_copyMemory = CopyMemoryFirst;
unsigned int g_processorFeatures = 0x80000000;

// FUNCTION: FLATOUT 0x004d96c0
// name: inferred - copies with MMX: small blocks, blocks that fit the cache, larger ones past the cache
// evidence: inline assembly - MMX instructions, prefetchnta and jumps into rows of movsb and movsd at a computed address
void *CopyMemoryMmx(void *destination, const void *source, unsigned int numBytes)
{
	__asm
	{
		mov ecx, numBytes
		mov edi, destination
		mov esi, source
		mov ebx, ecx
		cld
		cmp ecx, 0x40
		jb step5
		cmp ecx, 0x8000
		jbe step1
		cmp ecx, 0x10000
		jbe step2
	step1:
		mov ecx, 8
		sub ecx, edi
		and ecx, 7
		sub ebx, ecx
		neg ecx
		add ecx, offset step2
		jmp ecx
		align 4
		movsb
		movsb
		movsb
		movsb
		movsb
		movsb
		movsb
		movsb
	step2:
		mov ecx, ebx
		shr ecx, 6
		je step4
		cmp ecx, 0x400
		jae step6
		jmp step3
		align 16
	step3:
		prefetchnta [esi + 568]
		movq mm0, qword ptr [esi]
		movq mm1, qword ptr [esi + 8]
		movq qword ptr [edi], mm0
		movq qword ptr [edi + 8], mm1
		movq mm2, qword ptr [esi + 16]
		movq mm3, qword ptr [esi + 24]
		movq qword ptr [edi + 16], mm2
		movq qword ptr [edi + 24], mm3
		movq mm0, qword ptr [esi + 32]
		movq mm1, qword ptr [esi + 40]
		movq qword ptr [edi + 32], mm0
		movq qword ptr [edi + 40], mm1
		movq mm2, qword ptr [esi + 48]
		movq mm3, qword ptr [esi + 56]
		movq qword ptr [edi + 48], mm2
		movq qword ptr [edi + 56], mm3
		add esi, 0x40
		add edi, 0x40
		dec ecx
		jne step3
	step4:
		mov ecx, ebx
	step5:
		shr ecx, 2
		and ecx, 0xf
		neg ecx
		add ecx, offset step12
		jmp ecx
	step6:
		cmp ecx, 0xc50
		jae step9
	step7:
		or ecx, ecx
		je step4
		align 16
	step8:
		prefetchnta [esi + 568]
		movq mm0, qword ptr [esi]
		add edi, 0x40
		movq mm1, qword ptr [esi + 8]
		add esi, 0x40
		movq mm2, qword ptr [esi - 48]
		movntq qword ptr [edi - 64], mm0
		movq mm0, qword ptr [esi - 40]
		movntq qword ptr [edi - 56], mm1
		movq mm1, qword ptr [esi - 32]
		movntq qword ptr [edi - 48], mm2
		movq mm2, qword ptr [esi - 24]
		movntq qword ptr [edi - 40], mm0
		movq mm0, qword ptr [esi - 16]
		movntq qword ptr [edi - 32], mm1
		movq mm1, qword ptr [esi - 8]
		movntq qword ptr [edi - 24], mm2
		movntq qword ptr [edi - 16], mm0
		dec ecx
		movntq qword ptr [edi - 8], mm1
		jne step8
		jmp step4
	step9:
		cmp ecx, 0x80
		jl step7
		mov eax, 0x40
		add esi, 0x2000
		jmp step10
		align 16
	step10:
		mov edx, dword ptr [esi - 64]
		mov edx, dword ptr [esi - 128]
		sub esi, 0x80
		dec eax
		jne step10
		mov eax, 0x80
		jmp step11
		align 16
	step11:
		movq mm0, qword ptr [esi]
		movq mm1, qword ptr [esi + 8]
		movq mm2, qword ptr [esi + 16]
		movq mm3, qword ptr [esi + 24]
		movq mm4, qword ptr [esi + 32]
		movq mm5, qword ptr [esi + 40]
		movq mm6, qword ptr [esi + 48]
		movq mm7, qword ptr [esi + 56]
		add esi, 0x40
		movntq qword ptr [edi], mm0
		movntq qword ptr [edi + 8], mm1
		movntq qword ptr [edi + 16], mm2
		movntq qword ptr [edi + 24], mm3
		movntq qword ptr [edi + 32], mm4
		movntq qword ptr [edi + 40], mm5
		movntq qword ptr [edi + 48], mm6
		movntq qword ptr [edi + 56], mm7
		add edi, 0x40
		dec eax
		jne step11
		sub ecx, 0x80
		jmp step9
		align 4
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
		movsd
	step12:
		mov ecx, ebx
		and ecx, 3
		je step13
		rep movsb
	step13:
		emms
		sfence
	}
	return destination;
}

// FUNCTION: FLATOUT 0x004d98a0
// name: inferred - the pointer to the copy routine begins here. The exe has no other routine for a processor without these features
void *CopyMemoryFirst(void *destination, const void *source, unsigned int size)
{
	g_copyMemory = GetProcessorFeatures() & (PROCESSOR_SSE | PROCESSOR_MMX_EXT) ? CopyMemoryMmx : NULL;
	return g_copyMemory(destination, source, size);
}

// FUNCTION: FLATOUT 0x004d9e30
// name: inferred - what the processor can do, asked once
// evidence: inline assembly - cpuid, which the compiler has no other way to use
unsigned char GetProcessorFeatures()
{
	if (g_processorFeatures == 0x80000000)
	{
		unsigned int features = 0;
		__asm
		{
			push edx
			mov eax, 1
			cpuid
			test edx, 0x800000
			je noMmx
			or features, PROCESSOR_MMX
		noMmx:
			test edx, 0x2000000
			je noSse
			or features, PROCESSOR_SSE
		noSse:
			test edx, 0x4000000
			je noSse2
			or features, PROCESSOR_SSE2
		noSse2:
			mov eax, 0x80000001
			cpuid
			test edx, 0x80000000
			je no3dNow
			or features, PROCESSOR_3DNOW
		no3dNow:
			test edx, 0x40000000
			je no3dNowExt
			or features, PROCESSOR_3DNOW_EXT
		no3dNowExt:
			test edx, 0x400000
			je noMmxExt
			or features, PROCESSOR_MMX_EXT
		noMmxExt:
			pop edx
		}
		g_processorFeatures = features;
	}
	return g_processorFeatures;
}
