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

#endif
