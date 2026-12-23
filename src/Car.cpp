// File name: inferred, see Car.h.
#include "Car.h"

// FUNCTION: FLATOUT 0x0041b9d0
// name: inferred - callback that 0x41d6a0 stores at Car+0x2F8, counts the objects by their number at +0x174
void CountCarContact(const CarContactObject *object, Car *car)
{
	unsigned int type = object->m_unk174;
	if (type < 10 && car->m_player->m_unk328 == 1)
		car->m_unk0[type]++;
}
