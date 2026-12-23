// A race on this machine.
// File name: inferred (functions of the vtable 0x660ed4).
#include "Race.h"

// FUNCTION: FLATOUT 0x00457510
// name: inferred - slot 1 of the vtable
void LocalRace::Update(int timeStep)
{
	Race::Update(timeStep);
}

// FUNCTION: FLATOUT 0x00457520
// name: inferred - slot 4 of the vtable
void LocalRace::Unk10(int a)
{
	Race::Unk10(a);
}
