// Random numbers.
// File name: inferred.
#ifndef RANDOM_H
#define RANDOM_H

// name: inferred - state of the generator, the names and values are those of the published mt19937ar-cok.c (Matsumoto, Nishimura)
enum
{
	RANDOM_N = 624,
	RANDOM_M = 397
};

extern unsigned long g_randomState[RANDOM_N];	// 0x006bf370
extern unsigned long *g_randomNext;	// 0x006bfd30
extern bool g_randomInitialized;	// 0x006c00c4
extern int g_randomLeft;	// 0x006948f0

void SeedRandom(unsigned long seed);	// 0x00501a60
void UpdateRandomState();	// 0x00501ac0

// name: inferred - genrand_int32 of the published generator, expanded in 0x403940, 0x405e80 and 0x407a80
// evidence: 0x00405e80 and 0x00407be0 expand it behind an if, above the limit for a program of this size
__forceinline unsigned long GetRandom()
{
	if (--g_randomLeft == 0)
		UpdateRandomState();
	unsigned long y = *g_randomNext++;
	y ^= y >> 11;
	y ^= (y << 7) & 0x9d2c5680UL;
	y ^= (y << 15) & 0xefc60000UL;
	y ^= y >> 18;
	return y;
}

// name: inferred - genrand_int31 of the published generator, expanded in 0x40da80 and 0x46abe0
// evidence: 0x0040da80 expands it behind several ifs, above the largest limit of the compiler, and 0x0046abe0 expands it three times
__forceinline long GetRandomInt()
{
	return (long)(GetRandom() >> 1);
}

// name: inferred - genrand_real2 of the published generator: 0 to 1 without 1, expanded in 0x4042c0 and 0x404f30
// evidence: 0x004042c0 and 0x00404f30 expand it behind several ifs, above the largest limit of the compiler
__forceinline float GetRandomFloat()
{
	return GetRandom() * (1.0f / 4294967296.0f);
}

#endif
