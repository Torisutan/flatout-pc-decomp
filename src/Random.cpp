// File name: inferred (functions 0x501a60..0x501ac0 in address order).
// The generator is the Mersenne Twister of Makoto Matsumoto and Takuji Nishimura, in the form of their mt19937ar-cok.c.
#include <windows.h>
#include "Random.h"

#define MIXBITS(u, v) (((u) & 0x80000000UL) | ((v) & 0x7fffffffUL))
#define TWIST(u, v) ((MIXBITS(u, v) >> 1) ^ ((v) & 1UL ? 0x9908b0dfUL : 0UL))

unsigned long g_randomState[RANDOM_N];
unsigned long *g_randomNext;
bool g_randomInitialized = false;
int g_randomLeft = 1;

// FUNCTION: FLATOUT 0x00501a60
// name: inferred - init_genrand of mt19937ar-cok.c: multiplier 1812433253, then left = 1 and the initialized flag
void SeedRandom(unsigned long seed)
{
	ZeroMemory(g_randomState, sizeof(g_randomState));
	g_randomState[0] = seed;
	for (int i = 1; i < RANDOM_N; i++)
		g_randomState[i] = 1812433253UL * (g_randomState[i - 1] ^ (g_randomState[i - 1] >> 30)) + i;
	g_randomLeft = 1;
	g_randomInitialized = true;
}

// FUNCTION: FLATOUT 0x00501ac0
// name: inferred - next_state of mt19937ar-cok.c: renews all 624 words, seeds with 5489 when nobody did
void UpdateRandomState()
{
	unsigned long *p = g_randomState;
	if (!g_randomInitialized)
		SeedRandom(5489UL);
	g_randomLeft = RANDOM_N;
	g_randomNext = g_randomState;
	int i;
	for (i = RANDOM_N - RANDOM_M + 1; --i; p++)
		*p = p[RANDOM_M] ^ TWIST(p[0], p[1]);
	for (i = RANDOM_M; --i; p++)
		*p = p[RANDOM_M - RANDOM_N] ^ TWIST(p[0], p[1]);
	*p = p[RANDOM_M - RANDOM_N] ^ TWIST(p[0], g_randomState[0]);
}
