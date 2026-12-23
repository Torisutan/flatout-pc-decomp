// The car. Only the members proven so far; the rest is open.
// File name: inferred (class name from the script table "Car").
#ifndef CAR_H
#define CAR_H

#include "Drivetrain.h"
#include "Player.h"

// name: inferred - one of the four entries that 0x41c1d0 constructs with 0x434a30 at Car+0x5D0
struct CarWheel
{
	char m_pad0[0x170];				// +0x000
	int m_unk170;					// +0x170, 0x407ff0 and 0x408160 look for an entry where it is set
	char m_pad174[0x6C];			// +0x174
};

// name: community - nya-common-fo1 "Car", re-checked: the constructor 0x41c1d0 builds CarPerformance at +0x350
class Car
{
public:
	int m_unk0[10];					// +0x0000, counters, 0x41d6a0 clears them and 0x41b9d0 counts them up
	char m_pad28[0x128];			// +0x0028
	Matrix m_unk150;				// +0x0150
	char m_pad190[0x84];			// +0x0190
	Vector3 m_unk214;				// +0x0214, half of the size along the rows of the matrix, see 0x4099a0
	char m_pad220[0x130];			// +0x0220
	CarPerformance m_performance;	// +0x0350
	char m_pad5C4[0xC];				// +0x05C4
	CarWheel m_wheels[4];			// +0x05D0
	char m_padD50[0x11B0];			// +0x0D50
	int m_unk1F00;					// +0x1F00
	char m_pad1F04[0x1824];			// +0x1F04
	Player *m_player;				// +0x3728
	char m_pad372C[0x38];			// +0x372C
	int m_unk3764;					// +0x3764, a computer driver does nothing when it is 2
};

// name: inferred - the object the physics passes to the callback 0x41b9d0
struct CarContactObject
{
	char m_pad0[0x174];				// +0x000
	unsigned int m_unk174;			// +0x174, selects the counter of the car
};

void CountCarContact(const CarContactObject *object, Car *car);

#endif
