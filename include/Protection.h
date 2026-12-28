// Calls that go through the copy protection.
// File name: inferred (65 functions of 100 bytes have the same body, 0x44f330 is one of them; the functions of the protection itself are not written).
#ifndef PROTECTION_H
#define PROTECTION_H

// name: inferred - gets the context and the address of the packed arguments
typedef int (*ProtectedFunction)(__int64 context, __int64 arguments);

// name: inferred - function and context that the protection registers
struct ProtectedObject
{
	// name: inferred - the callers test both halves one after the other
	bool IsRegistered() const { return m_function || m_unk4; }

	ProtectedFunction m_function;	// +0x00
	int m_unk4;						// +0x04
	char m_unk8[0x80];				// +0x08
	__int64 m_context;				// +0x88
};

// name: inferred - one registered function with what lies around it; the size follows from the distance of the 27 objects, always a multiple of 0x184
struct ProtectedEntry
{
	char m_unk0[0x38];			// +0x00
	ProtectedObject m_object;	// +0x38
	char m_unkC8[0xBC];			// +0xC8
};

extern ProtectedEntry g_unk68BE68;	// 0x0068be68
extern ProtectedEntry g_unk68E2C8;	// 0x0068e2c8
extern ProtectedEntry g_unk68CC0C;	// 0x0068cc0c
extern ProtectedEntry g_unk690118;	// 0x00690118
extern ProtectedEntry g_unk68C478;	// 0x0068c478
extern ProtectedEntry g_unk68D6A8;	// 0x0068d6a8
extern ProtectedEntry g_unk691348;	// 0x00691348
extern ProtectedEntry g_unk68F984;	// 0x0068f984
extern ProtectedEntry g_unk690728;	// 0x00690728
extern ProtectedEntry g_unk68DB34;	// 0x0068db34

// name: inferred - operations on two numbers, only the copy protection calls them. It gives them their arguments in registers
int ProtectedDifference(int a, int b);	// 0x00436340
int ProtectedExclusiveOr(int a, int b);	// 0x00436820
int ProtectedProduct(int a, int b);		// 0x00443380
int ProtectedIsEqual(int a, int b);		// 0x004c4b50
int ProtectedSum(int a, int b);			// 0x004c6850
int ProtectedIsLess(int a, int b);		// 0x004d0280

// name: inferred - each gives one of these objects, only the copy protection calls them
ProtectedEntry *Get68FF94();	// 0x0041ef30
ProtectedEntry *Get691040();	// 0x0041f0c0
ProtectedEntry *Get690420();	// 0x0041f250
ProtectedEntry *Get68E2C8();	// 0x00432430
ProtectedEntry *Get68CC0C();	// 0x00435eb0
ProtectedEntry *Get690118();	// 0x00436810
ProtectedEntry *Get68E8D8();	// 0x0043b540
ProtectedEntry *Get68BFEC();	// 0x0043b550
ProtectedEntry *Get68C478();	// 0x00442ef0
ProtectedEntry *Get68E44C();	// 0x00446c00
ProtectedEntry *Get68D82C();	// 0x0044a740
ProtectedEntry *Get68D098();	// 0x0044d4b0
ProtectedEntry *Get691348();	// 0x0044f3a0
ProtectedEntry *Get691958();	// 0x004bd390
ProtectedEntry *Get68C904();	// 0x004bd9e0
ProtectedEntry *Get68DE3C();	// 0x004bd9f0
ProtectedEntry *Get691C60();	// 0x004c5bc0
ProtectedEntry *Get690A30();	// 0x004c5d50
ProtectedEntry *Get68FE10();	// 0x004c9af0
ProtectedEntry *Get68DCB8();	// 0x004c9c80
ProtectedEntry *Get68F984();	// 0x004cdac0
ProtectedEntry *Get68BE68();	// 0x004cde10
ProtectedEntry *Get68F1F0();	// 0x004cdeb0
ProtectedEntry *Get68DB34();	// 0x004cfde0
ProtectedEntry *Get690728();	// 0x004d00f0
ProtectedEntry *Get68D6A8();	// 0x0050c770
ProtectedEntry *Get691650();	// 0x0050c780

// name: inferred - expanded in the constructors of the arguments: takes one of four pairs of keys and mixes both arguments with it. The constructor hands in
// a register (esp or ebp, in others the time counter of the processor) that chooses the pair; since its value is arbitrary, any pair must do
inline void PackArguments(int *packed, const unsigned int *factors, const unsigned int *keys, unsigned int a1, unsigned int a2, unsigned int a3, int *a, int *b, unsigned int place)
{
	place &= 3;
	unsigned int factor = factors[place];
	packed[0] = keys[place];
	packed[1] = factor * factor ^ a1;
	packed[2] = packed[1] * factor ^ a2;
	packed[3] = packed[2] * factor ^ a3;
	packed[4] = packed[3] * factor ^ *a;
	packed[5] = packed[4] * factor ^ *b;
	packed[6] ^= packed[5] * factor;
	packed[7] ^= packed[6] * factor;
}

// name: inferred - the keys, a table of factors and one of first values for each constructor. They lie in the part of the exe that can be written
extern unsigned int g_unk695304[4];	// 0x00695304
extern unsigned int g_unk695314[4];	// 0x00695314
extern unsigned int g_unk695444[4];	// 0x00695444
extern unsigned int g_unk695454[4];	// 0x00695454
extern unsigned int g_unk695484[4];	// 0x00695484
extern unsigned int g_unk695494[4];	// 0x00695494
extern unsigned int g_unk6954C4[4];	// 0x006954c4
extern unsigned int g_unk6954D4[4];	// 0x006954d4
extern unsigned int g_unk695508[4];	// 0x00695508
extern unsigned int g_unk695518[4];	// 0x00695518
extern unsigned int g_unk695548[4];	// 0x00695548
extern unsigned int g_unk695558[4];	// 0x00695558
extern unsigned int g_unk695568[4];	// 0x00695568
extern unsigned int g_unk695578[4];	// 0x00695578
extern unsigned int g_unk695588[4];	// 0x00695588
extern unsigned int g_unk695598[4];	// 0x00695598
extern unsigned int g_unk6955E8[4];	// 0x006955e8
extern unsigned int g_unk6955F8[4];	// 0x006955f8
extern unsigned int g_unk695608[4];	// 0x00695608
extern unsigned int g_unk695618[4];	// 0x00695618
extern unsigned int g_unk695628[4];	// 0x00695628
extern unsigned int g_unk695638[4];	// 0x00695638
extern unsigned int g_unk695708[4];	// 0x00695708
extern unsigned int g_unk695718[4];	// 0x00695718
extern unsigned int g_unk695768[4];	// 0x00695768
extern unsigned int g_unk695778[4];	// 0x00695778
extern unsigned int g_unk6957A8[4];	// 0x006957a8
extern unsigned int g_unk6957B8[4];	// 0x006957b8
extern unsigned int g_unk695828[4];	// 0x00695828
extern unsigned int g_unk695838[4];	// 0x00695838
extern unsigned int g_unk695848[4];	// 0x00695848
extern unsigned int g_unk695858[4];	// 0x00695858
extern unsigned int g_unk695888[4];	// 0x00695888
extern unsigned int g_unk695898[4];	// 0x00695898
extern unsigned int g_unk6958C8[4];	// 0x006958c8
extern unsigned int g_unk6958D8[4];	// 0x006958d8
extern unsigned int g_unk695908[4];	// 0x00695908
extern unsigned int g_unk695918[4];	// 0x00695918
extern unsigned int g_unk6959A4[4];	// 0x006959a4
extern unsigned int g_unk6959B4[4];	// 0x006959b4
extern unsigned int g_unk695BA4[4];	// 0x00695ba4
extern unsigned int g_unk695BB4[4];	// 0x00695bb4
extern unsigned int g_unk695CC4[4];	// 0x00695cc4
extern unsigned int g_unk695CD4[4];	// 0x00695cd4
extern unsigned int g_unk695D24[4];	// 0x00695d24
extern unsigned int g_unk695D34[4];	// 0x00695d34
extern unsigned int g_unk695ECC[4];	// 0x00695ecc
extern unsigned int g_unk695EDC[4];	// 0x00695edc

// name: inferred - the arguments of Unk431F80, packed for the protection
class Material;

class Arguments431F80
{
public:
	Arguments431F80(int *a, int *b);	// 0x004322b0

private:
	int m_unk0[8];	// +0x00
};
int Unk432340(int a, int b);	// 0x00432340
int Unk431F80(int a, int b);	// 0x00431f80

// name: inferred - the arguments of Unk432060, packed for the protection
class Arguments432060
{
public:
	Arguments432060(int *a, int *b);	// 0x004325c0

private:
	int m_unk0[8];	// +0x00
};
int Unk432650(int a, int b);	// 0x00432650
int Unk432060(int a, int b);	// 0x00432060

// name: inferred - the arguments of Unk432140, packed for the protection
class Arguments432140
{
public:
	Arguments432140(int *a, int *b);	// 0x00432a10

private:
	int m_unk0[8];	// +0x00
};
int Unk432AA0(int a, int b);	// 0x00432aa0
int Unk432140(int a, int b);	// 0x00432140

// name: inferred - the arguments of Unk4321B0, packed for the protection
class Arguments4321B0
{
public:
	Arguments4321B0(int *a, int *b);	// 0x00432b90

private:
	int m_unk0[8];	// +0x00
};
int Unk432C20(int a, int b);	// 0x00432c20
int Unk4321B0(int a, int b);	// 0x004321b0

// name: inferred - the arguments of Unk432740, packed for the protection
class Arguments432740
{
public:
	Arguments432740(int *a, int *b);	// 0x00432d10

private:
	int m_unk0[8];	// +0x00
};
int Unk432DA0(int a, int b);	// 0x00432da0
int Unk432740(int a, int b);	// 0x00432740

// name: inferred - the arguments of Unk4327B0, packed for the protection
class Arguments4327B0
{
public:
	Arguments4327B0(int *a, int *b);	// 0x00432e90

private:
	int m_unk0[8];	// +0x00
};
int Unk447590(int a, int b);	// 0x00447590
int Unk4327B0(int a, int b);	// 0x004327b0

// name: inferred - the arguments of Unk432820, packed for the protection
class Arguments432820
{
public:
	Arguments432820(int *a, int *b);	// 0x00432f20

private:
	int m_unk0[8];	// +0x00
};
int Unk432FB0(int a, int b);	// 0x00432fb0
int Unk432820(int a, int b);	// 0x00432820

// name: inferred - the arguments of Unk435CF0, packed for the protection
class Arguments435CF0
{
public:
	Arguments435CF0(int *a, int *b);	// 0x00436040

private:
	int m_unk0[8];	// +0x00
};
int Unk4360D0(int a, int b);	// 0x004360d0
int Unk435CF0(int a, int b);	// 0x00435cf0

// name: inferred - the arguments of Unk435D60, packed for the protection
class Arguments435D60
{
public:
	Arguments435D60(int *a, int *b);	// 0x004361c0

private:
	int m_unk0[8];	// +0x00
};
int Unk436250(int a, int b);	// 0x00436250
int Unk435D60(int a, int b);	// 0x00435d60

// name: inferred - the arguments of Unk4363C0, packed for the protection
class Arguments4363C0
{
public:
	Arguments4363C0(int *a, int *b);	// 0x004369b0

private:
	int m_unk0[8];	// +0x00
};
int Unk4BE390(int a, int b);	// 0x004be390
int Unk4363C0(int a, int b);	// 0x004363c0

// name: inferred - the arguments of Unk442D30, packed for the protection
class Arguments442D30
{
public:
	Arguments442D30(int *a, int *b);	// 0x00443080

private:
	int m_unk0[8];	// +0x00
};
int Unk443110(int a, int b);	// 0x00443110
int Unk442D30(int a, int b);	// 0x00442d30

// name: inferred - the arguments of Unk442DA0, packed for the protection
class Arguments442DA0
{
public:
	Arguments442DA0(int *a, int *b);	// 0x00443200

private:
	int m_unk0[8];	// +0x00
};
int Unk443290(int a, int b);	// 0x00443290
int Unk442DA0(int a, int b);	// 0x00442da0

// name: inferred - the arguments of Unk442E80, packed for the protection
class Arguments442E80
{
public:
	Arguments442E80(int *a, int *b);	// 0x004436d0

private:
	int m_unk0[8];	// +0x00
};
int Unk443760(int a, int b);	// 0x00443760
int Unk442E80(int a, int b);	// 0x00442e80

// name: inferred - the arguments of Unk443390, packed for the protection
class Arguments443390
{
public:
	Arguments443390(int *a, int *b);	// 0x00443850

private:
	int m_unk0[8];	// +0x00
};
int Unk443390(int a, int b);	// 0x00443390

// name: inferred - the arguments of Unk443400, packed for the protection
class Arguments443400
{
public:
	Arguments443400(int *a, int *b);	// 0x004438e0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C6760(int a, int b);	// 0x004c6760
int Unk443400(int a, int b);	// 0x00443400

// name: inferred - the arguments of Unk443470, packed for the protection
class Arguments443470
{
public:
	Arguments443470(int *a, int *b);	// 0x00443970

private:
	int m_unk0[8];	// +0x00
};
int Unk443A00(int a, int b);	// 0x00443a00
int Unk443470(int a, int b);	// 0x00443470

// name: inferred - the arguments of Unk4434E0, packed for the protection
class Arguments4434E0
{
public:
	Arguments4434E0(int *a, int *b);	// 0x00443af0

private:
	int m_unk0[8];	// +0x00
};
int Unk443B80(int a, int b);	// 0x00443b80
int Unk4434E0(int a, int b);	// 0x004434e0

// name: inferred - the arguments of Unk44F330, packed for the protection
class Arguments44F330
{
public:
	Arguments44F330(int *a, int *b);	// 0x0044f3b0

private:
	int m_unk0[8];	// +0x00
};
int Unk44F440(int a, int b);	// 0x0044f440
int Unk44F330(int a, int b);	// 0x0044f330

// name: inferred - the arguments of Unk4C5EE0, packed for the protection
class Arguments4C5EE0
{
public:
	Arguments4C5EE0(int *a, int *b);	// 0x004c66d0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C5EE0(int a, int b);	// 0x004c5ee0

// name: inferred - the arguments of Unk4CD900, packed for the protection
class Arguments4CD900
{
public:
	Arguments4CD900(int *a, int *b);	// 0x004cdad0

private:
	int m_unk0[8];	// +0x00
};
int Unk4CDB60(int a, int b);	// 0x004cdb60
int Unk4CD900(int a, int b);	// 0x004cd900

// name: inferred - the arguments of Unk4CD970, packed for the protection
class Arguments4CD970
{
public:
	Arguments4CD970(int *a, int *b);	// 0x004cde20

private:
	int m_unk0[8];	// +0x00
};
int Unk4CD970(int a, int b);	// 0x004cd970

// name: inferred - the arguments of Unk4CDA50, packed for the protection
class Arguments4CDA50
{
public:
	Arguments4CDA50(int *a, int *b);	// 0x004cdf50

private:
	int m_unk0[8];	// +0x00
};
int Unk4CDFE0(int a, int b);	// 0x004cdfe0
int Unk4CDA50(int a, int b);	// 0x004cda50

// name: inferred - the arguments of Unk4CDC50, packed for the protection
class Arguments4CDC50
{
public:
	Arguments4CDC50(int *a, int *b);	// 0x004ce0d0

private:
	int m_unk0[8];	// +0x00
};
int Unk4CDC50(int a, int b);	// 0x004cdc50

// name: inferred - the arguments of Unk4CDD30, packed for the protection
class Arguments4CDD30
{
public:
	Arguments4CDD30(int *a, int *b);	// 0x004ce2e0

private:
	int m_unk0[8];	// +0x00
};
int Unk4CE370(int a, int b);	// 0x004ce370
int Unk4CDD30(int a, int b);	// 0x004cdd30

// name: inferred - the arguments of Unk4CDDA0, packed for the protection
class Arguments4CDDA0
{
public:
	Arguments4CDDA0(int *a, int *b);	// 0x004ce460

private:
	int m_unk0[8];	// +0x00
};
int Unk4CE4F0(int a, int b);	// 0x004ce4f0
int Unk4CDDA0(int a, int b);	// 0x004cdda0

// name: inferred - the arguments of Unk4CFD70, packed for the protection
class Arguments4CFD70
{
public:
	Arguments4CFD70(int *a, int *b);	// 0x004d0370

private:
	int m_unk0[8];	// +0x00
};
int Unk4D0400(int a, int b);	// 0x004d0400
int Unk4CFD70(int a, int b);	// 0x004cfd70

// name: inferred - the arguments of Unk4D0290, packed for the protection
class Arguments4D0290
{
public:
	Arguments4D0290(int *a, int *b);	// 0x004d04f0

private:
	int m_unk0[8];	// +0x00
};
int Unk4D0580(int a, int b);	// 0x004d0580
int Unk4D0290(int a, int b);	// 0x004d0290

// name: inferred - the arguments of Unk4D0300, packed for the protection
class Arguments4D0300
{
public:
	Arguments4D0300(int *a, int *b);	// 0x004d0700

private:
	int m_unk0[8];	// +0x00
};
int Unk4D0790(int a, int b);	// 0x004d0790
int Unk4D0300(int a, int b);	// 0x004d0300

// name: inferred - the arguments of Unk50C690, packed for the protection
class Arguments50C690
{
public:
	Arguments50C690(int *a, int *b);	// 0x0050c790

private:
	int m_unk0[8];	// +0x00
};
int Unk50C820(int a, int b);	// 0x0050c820
int Unk50C690(int a, int b);	// 0x0050c690

// name: inferred - the arguments of Unk4D0000, packed for the protection
class Arguments4CFF70
{
public:
	Arguments4CFF70(int *a, int *b);	// 0x004cff70

private:
	int m_unk0[8];	// +0x00
};
int Unk4D0000(int a, int b);	// 0x004d0000
// name: inferred - compares two encoded numbers. The same test as in the functions of 100 bytes, but expanded everywhere: 0x4ce800
inline int Call4D0000(int a, int b)
{
	if (g_unk68DB34.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68DB34.m_object.m_function;
		__int64 context = g_unk68DB34.m_object.m_context;
		Arguments4CFF70 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0000(a, b);
}

// name: inferred - the arguments of Unk4CFE80, packed for the protection
class Arguments4CFDF0
{
public:
	Arguments4CFDF0(int *a, int *b);	// 0x004cfdf0

private:
	int m_unk0[8];	// +0x00
};
int Unk4CFE80(int a, int b);	// 0x004cfe80
// name: inferred - adds two encoded numbers. The same test as in the functions of 100 bytes, but expanded everywhere: 0x4ce800
inline int Call4CFE80(int a, int b)
{
	if (g_unk68DB34.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68DB34.m_object.m_function;
		__int64 context = g_unk68DB34.m_object.m_context;
		Arguments4CFDF0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4CFE80(a, b);
}

// name: inferred - the arguments of Unk4D0190, packed for the protection
class Arguments4D0100
{
public:
	Arguments4D0100(int *a, int *b);	// 0x004d0100

private:
	int m_unk0[8];	// +0x00
};
int Unk4D0190(int a, int b);	// 0x004d0190
// name: inferred - compares two encoded numbers. The same test as in the functions of 100 bytes, but expanded everywhere: 0x4ce800
inline int Call4D0190(int a, int b)
{
	if (g_unk690728.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690728.m_object.m_function;
		__int64 context = g_unk690728.m_object.m_context;
		Arguments4D0100 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0190(a, b);
}

// name: inferred - the arguments of Unk44D5E0, packed for the protection
class Arguments4D0670
{
public:
	Arguments4D0670(int *a, int *b);	// 0x004d0670

private:
	int m_unk0[8];	// +0x00
};
int Unk44D5E0(int a, int b);	// 0x0044d5e0
// name: inferred - adds two encoded numbers. The same test as in the functions of 100 bytes, but expanded everywhere: 0x4ce800
inline int Call44D5E0(int a, int b)
{
	if (g_unk690728.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690728.m_object.m_function;
		__int64 context = g_unk690728.m_object.m_context;
		Arguments4D0670 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk44D5E0(a, b);
}

// name: inferred - what the constructors of the encoded numbers get
enum
{
	PROTECTED_PLAIN = 1,	// the first argument is encoded
	PROTECTED_ENCODED = 2	// the last argument is taken as it is
};

// name: inferred - encoded index in 0x4ce800
class ProtectedInt4D0290
{
public:
	explicit ProtectedInt4D0290(int encoded) { m_encoded = encoded; }	// always encoded in 0x4ce800
	int Decode() const { return Unk4D0290(m_encoded, m_encoded); }
	bool operator!=(const ProtectedInt4D0290 &other) const { return Call4D0000(m_encoded, other.m_encoded) != (int)0xE0403A6C; }
	void Increment() { m_encoded = Call4CFE80(m_encoded, 0x41423B6D); }
	// name: inferred - the number after this one, decoded
	int GetNext() const
	{
		int next = Call4CFE80(m_encoded, 0x41423B6D);
		return Unk4D0290(next, next);
	}

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in 0x4ce800
class ProtectedInt4D0300
{
public:
	ProtectedInt4D0300(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Unk4CFD70(value, value);
	}
	int Decode() const { return Unk4D0300(m_encoded, m_encoded); }
	bool operator!=(const ProtectedInt4D0300 &other) const { return Call4D0190(m_encoded, other.m_encoded) != 0x190AA5A0; }
	void Increment() { m_encoded = Call44D5E0(m_encoded, 0x38588589); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - the same, but the exe passes the object for the packed arguments in eax. That depends on a function of the protection, so they stay open
int Unk431F10(int a, int b);	// 0x00431f10
int Unk431FF0(int a, int b);	// 0x00431ff0
int Unk4320D0(int a, int b);	// 0x004320d0
int Unk435C80(int a, int b);	// 0x00435c80
int Unk435DD0(int a, int b);	// 0x00435dd0
int Unk435E40(int a, int b);	// 0x00435e40
int Unk436350(int a, int b);	// 0x00436350
int Unk436430(int a, int b);	// 0x00436430
int Unk4364A0(int a, int b);	// 0x004364a0
int Unk43B460(int a, int b);	// 0x0043b460
int Unk43B4D0(int a, int b);	// 0x0043b4d0
int Unk442CC0(int a, int b);	// 0x00442cc0
int Unk442E10(int a, int b);	// 0x00442e10
int Unk4469A0(int a, int b);	// 0x004469a0
int Unk446A10(int a, int b);	// 0x00446a10
int Unk446D90(int a, int b);	// 0x00446d90
int Unk44A6D0(int a, int b);	// 0x0044a6d0
int Unk44D260(int a, int b);	// 0x0044d260
int Unk44D3D0(int a, int b);	// 0x0044d3d0
int Unk4BD780(int a, int b);	// 0x004bd780
int Unk50C700(int a, int b);	// 0x0050c700

// name: inferred - two addresses that the constructors of Game and Engine give to the protection (Unk4434E0, Unk432820)
struct ProtectedRequest
{
	const int *m_unk0;	// +0x0, g_unk68BC58 or g_unk68B6B8
	int **m_unk4;		// +0x4, the variable is read again behind the call
};

// Tables that only the constructor of Game uses, their meaning is not known. The number of entries is the space until the next known variable
extern int g_unk68BC58[23];	// 0x0068bc58
extern int g_unk68BCB4[10];	// 0x0068bcb4

// The same for the constructor of Engine. The protection adds 0x1400000 to the 1.0f in the first table, that gives the 6.0f which the original has as its highest
// nitro (the constructor of the exe in an emulator, 2026-12-25). The table has the layout of g_unk68BC58, so it gets the same size
extern int g_unk68B6B8[23];	// 0x0068b6b8
extern float g_unk6954F0[6];	// 0x006954f0, the third one is the highest nitro

// Three kinds of encoded numbers follow. They have the same layout and differ only in the functions that encode and decode them.
// name: inferred - a number that the copy protection keeps encoded, 0x4ca150 uses it. See the comment above
class ProtectedInt4CD800
{
public:
	ProtectedInt4CD800(int value, int mode, int encoded);
	ProtectedInt4CD800(const ProtectedInt4CD800 &other) { m_encoded = other.m_encoded; }	// see 0x4cd7e0
	int Decode() const;

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - a number that the copy protection keeps encoded, 0x4ca150 uses it. See the comment above
class ProtectedInt4CD840
{
public:
	ProtectedInt4CD840(int value, int mode, int encoded);
	ProtectedInt4CD840(const ProtectedInt4CD840 &other) { m_encoded = other.m_encoded; }	// see 0x4cd7e0
	int Decode() const;

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - a number that the copy protection keeps encoded, 0x4ca150 uses it. See the comment above
class ProtectedInt4CD8D0
{
public:
	ProtectedInt4CD8D0(int value, int mode, int encoded);
	ProtectedInt4CD8D0(const ProtectedInt4CD8D0 &other);	// 0x004cd7e0
	int Decode() const;
	bool operator!=(const ProtectedInt4CD8D0 &other) const;
	ProtectedInt4CD8D0 Increment();

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

extern ProtectedEntry g_unk68FF94;	// 0x0068ff94
extern ProtectedEntry g_unk68E8D8;	// 0x0068e8d8
extern ProtectedEntry g_unk68D098;	// 0x0068d098
extern ProtectedEntry g_unk691958;	// 0x00691958
extern ProtectedEntry g_unk68C904;	// 0x0068c904
extern ProtectedEntry g_unk691650;	// 0x00691650
extern ProtectedEntry g_unk68BFEC;	// 0x0068bfec
extern ProtectedEntry g_unk68E44C;	// 0x0068e44c
extern ProtectedEntry g_unk68D82C;	// 0x0068d82c
extern ProtectedEntry g_unk68DE3C;	// 0x0068de3c
extern ProtectedEntry g_unk690420;	// 0x00690420
extern ProtectedEntry g_unk68F1F0;	// 0x0068f1f0
extern ProtectedEntry g_unk690A30;	// 0x00690a30

// name: inferred - the arguments of Unk41EE50, packed for the protection
class Arguments41EE50
{
public:
	Arguments41EE50(int *a, int *b);	// 0x0041f560

private:
	int m_unk0[8];	// +0x00
};
int Unk41F5F0(int a, int b);	// 0x0041f5f0
int Unk41EE50(int a, int b);	// 0x0041ee50

// name: inferred - the arguments of Unk43B380, packed for the protection
class Arguments43B380
{
public:
	Arguments43B380(int *a, int *b);	// 0x0043b560

private:
	int m_unk0[8];	// +0x00
};
int Unk43B5F0(int a, int b);	// 0x0043b5f0
int Unk43B380(int a, int b);	// 0x0043b380

// name: inferred - the arguments of Unk43B3F0, packed for the protection
class Arguments43B3F0
{
public:
	Arguments43B3F0(int *a, int *b);	// 0x0043b6e0

private:
	int m_unk0[8];	// +0x00
};
int Unk43B3F0(int a, int b);	// 0x0043b3f0

// name: inferred - the arguments of Unk446E00, packed for the protection
class Arguments446E00
{
public:
	Arguments446E00(int *a, int *b);	// 0x00447500

private:
	int m_unk0[8];	// +0x00
};
int Unk446E00(int a, int b);	// 0x00446e00

// name: inferred - the arguments of Unk44D360, packed for the protection
class Arguments44D360
{
public:
	Arguments44D360(int *a, int *b);	// 0x0044d4c0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C4D70(int a, int b);	// 0x004c4d70
int Unk44D360(int a, int b);	// 0x0044d360

// name: inferred - the arguments of Unk44D440, packed for the protection
class Arguments44D440
{
public:
	Arguments44D440(int *a, int *b);	// 0x0044d6d0

private:
	int m_unk0[8];	// +0x00
};
int Unk44D440(int a, int b);	// 0x0044d440

// name: inferred - the arguments of Unk4BD2B0, packed for the protection
class Arguments4BD2B0
{
public:
	Arguments4BD2B0(int *a, int *b);	// 0x004bd860

private:
	int m_unk0[8];	// +0x00
};
int Unk4BD8F0(int a, int b);	// 0x004bd8f0
int Unk4BD2B0(int a, int b);	// 0x004bd2b0

// name: inferred - the arguments of Unk4BD320, packed for the protection
class Arguments4BD320
{
public:
	Arguments4BD320(int *a, int *b);	// 0x004bda00

private:
	int m_unk0[8];	// +0x00
};
int Unk4BDA90(int a, int b);	// 0x004bda90
int Unk4BD320(int a, int b);	// 0x004bd320

// name: inferred - the arguments of Unk4BD6A0, packed for the protection
class Arguments4BD6A0
{
public:
	Arguments4BD6A0(int *a, int *b);	// 0x004bdd00

private:
	int m_unk0[8];	// +0x00
};
int Unk4BDD90(int a, int b);	// 0x004bdd90
int Unk4BD6A0(int a, int b);	// 0x004bd6a0

// name: inferred - the arguments of Unk4BD710, packed for the protection
class Arguments4BD710
{
public:
	Arguments4BD710(int *a, int *b);	// 0x004bde80

private:
	int m_unk0[8];	// +0x00
};
int Unk4BDF10(int a, int b);	// 0x004bdf10
int Unk4BD710(int a, int b);	// 0x004bd710

// name: inferred - the arguments of Unk4BD7F0, packed for the protection
class Arguments4BD7F0
{
public:
	Arguments4BD7F0(int *a, int *b);	// 0x004be300

private:
	int m_unk0[8];	// +0x00
};
int Unk4BD7F0(int a, int b);	// 0x004bd7f0

// name: inferred - the arguments of Unk431F10, packed for the protection
class Arguments431F10
{
public:
	Arguments431F10(int *a, int *b);	// 0x00432220

private:
	int m_unk0[8];	// +0x00
};
int Unk4201F0(int a, int b);	// 0x004201f0

// name: inferred - the arguments of Unk431FF0, packed for the protection
class Arguments431FF0
{
public:
	Arguments431FF0(int *a, int *b);	// 0x00432440

private:
	int m_unk0[8];	// +0x00
};
int Unk4324D0(int a, int b);	// 0x004324d0

// name: inferred - the arguments of Unk4320D0, packed for the protection
class Arguments4320D0
{
public:
	Arguments4320D0(int *a, int *b);	// 0x00432890

private:
	int m_unk0[8];	// +0x00
};
int Unk432920(int a, int b);	// 0x00432920

// name: inferred - the arguments of Unk435C80, packed for the protection
class Arguments435C80
{
public:
	Arguments435C80(int *a, int *b);	// 0x00435ec0

private:
	int m_unk0[8];	// +0x00
};
int Unk435F50(int a, int b);	// 0x00435f50

// name: inferred - the arguments of Unk435DD0, packed for the protection
class Arguments435DD0
{
public:
	Arguments435DD0(int *a, int *b);	// 0x00436510

private:
	int m_unk0[8];	// +0x00
};
int Unk4365A0(int a, int b);	// 0x004365a0

// name: inferred - the arguments of Unk435E40, packed for the protection
class Arguments435E40
{
public:
	Arguments435E40(int *a, int *b);	// 0x00436690

private:
	int m_unk0[8];	// +0x00
};
int Unk436720(int a, int b);	// 0x00436720

// name: inferred - the arguments of Unk436350, packed for the protection
class Arguments436350
{
public:
	Arguments436350(int *a, int *b);	// 0x00436830

private:
	int m_unk0[8];	// +0x00
};
int Unk4368C0(int a, int b);	// 0x004368c0

// name: inferred - the arguments of Unk436430, packed for the protection
class Arguments436430
{
public:
	Arguments436430(int *a, int *b);	// 0x00436a40

private:
	int m_unk0[8];	// +0x00
};
int Unk436AD0(int a, int b);	// 0x00436ad0

// name: inferred - the arguments of Unk4364A0, packed for the protection
class Arguments4364A0
{
public:
	Arguments4364A0(int *a, int *b);	// 0x00436bc0

private:
	int m_unk0[8];	// +0x00
};
int Unk436C50(int a, int b);	// 0x00436c50

// name: inferred - the arguments of Unk43B460, packed for the protection
class Arguments43B460
{
public:
	Arguments43B460(int *a, int *b);	// 0x0043b770

private:
	int m_unk0[8];	// +0x00
};
int Unk43B800(int a, int b);	// 0x0043b800

// name: inferred - the arguments of Unk43B4D0, packed for the protection
class Arguments43B4D0
{
public:
	Arguments43B4D0(int *a, int *b);	// 0x0043b8f0

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - the arguments of Unk442CC0, packed for the protection
class Arguments442CC0
{
public:
	Arguments442CC0(int *a, int *b);	// 0x00442f00

private:
	int m_unk0[8];	// +0x00
};
int Unk442F90(int a, int b);	// 0x00442f90

// name: inferred - the arguments of Unk442E10, packed for the protection
class Arguments442E10
{
public:
	Arguments442E10(int *a, int *b);	// 0x00443550

private:
	int m_unk0[8];	// +0x00
};
int Unk4435E0(int a, int b);	// 0x004435e0

// name: inferred - the arguments of Unk4469A0, packed for the protection
class Arguments4469A0
{
public:
	Arguments4469A0(int *a, int *b);	// 0x00446c10

private:
	int m_unk0[8];	// +0x00
};
int Unk446CA0(int a, int b);	// 0x00446ca0

// name: inferred - the arguments of Unk446A10, packed for the protection
class Arguments446A10
{
public:
	Arguments446A10(int *a, int *b);	// 0x00446e70

private:
	int m_unk0[8];	// +0x00
};
int Unk446F00(int a, int b);	// 0x00446f00

// name: inferred - the arguments of Unk446D90, packed for the protection
class Arguments446D90
{
public:
	Arguments446D90(int *a, int *b);	// 0x00447380

private:
	int m_unk0[8];	// +0x00
};
int Unk447410(int a, int b);	// 0x00447410

// name: inferred - the arguments of Unk44D260, packed for the protection
class Arguments44D260
{
public:
	Arguments44D260(int *a, int *b);	// 0x0044d2d0

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - the arguments of Unk44D3D0, packed for the protection
class Arguments44D3D0
{
public:
	Arguments44D3D0(int *a, int *b);	// 0x0044d550

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - the arguments of Unk4BD780, packed for the protection
class Arguments4BD780
{
public:
	Arguments4BD780(int *a, int *b);	// 0x004be000

private:
	int m_unk0[8];	// +0x00
};
int Unk4BE090(int a, int b);	// 0x004be090

// name: inferred - the arguments of Unk50C700, packed for the protection
class Arguments50C700
{
public:
	Arguments50C700(int *a, int *b);	// 0x0050c910

private:
	int m_unk0[8];	// +0x00
};
int Unk50C9A0(int a, int b);	// 0x0050c9a0

// name: inferred - the arguments of Unk44A6D0, packed for the protection
class Arguments44A6D0
{
public:
	Arguments44A6D0(int *a, int *b);	// 0x0044a750

private:
	int m_unk0[8];	// +0x00
};
int Unk447290(int a, int b);	// 0x00447290

// name: inferred - the arguments of Unk4C5B50, packed for the protection
class Arguments4C5B50
{
public:
	Arguments4C5B50(int *a, int *b);	// 0x004c5f50

private:
	int m_unk0[8];	// +0x00
};
int Unk4C5FE0(int a, int b);	// 0x004c5fe0
int Unk4C5B50(int a, int b);	// 0x004c5b50

// name: inferred - the arguments of Unk4CD9E0, packed for the protection
class Arguments4CD9E0
{
public:
	Arguments4CD9E0(int *a, int *b);	// 0x004cdec0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C4BF0(int a, int b);	// 0x004c4bf0
int Unk4CD9E0(int a, int b);	// 0x004cd9e0

// name: inferred - the arguments of Unk4CDCC0, packed for the protection
class Arguments4CDCC0
{
public:
	Arguments4CDCC0(int *a, int *b);	// 0x004ce160

private:
	int m_unk0[8];	// +0x00
};
int Unk4CE1F0(int a, int b);	// 0x004ce1f0
int Unk4CDCC0(int a, int b);	// 0x004cdcc0

// name: inferred - the arguments of Unk41EEC0, packed for the protection
class Arguments41EEC0
{
public:
	Arguments41EEC0(int *a, int *b);	// 0x0041f6e0

private:
	int m_unk0[8];	// +0x00
};
int Unk41F770(int a, int b);	// 0x0041f770
int Unk41EEC0(int a, int b);	// 0x0041eec0

// name: inferred - the arguments of UnkPlain446B10, packed for the protection
class ArgumentsPlain446B10
{
public:
	ArgumentsPlain446B10(int *a, int *b);	// 0x00446a80

private:
	int m_unk0[8];	// +0x00
};
int Unk446B10(int a, int b);	// 0x00446b10

// name: inferred - the arguments of UnkPlain447290, packed for the protection
class ArgumentsPlain447290
{
public:
	ArgumentsPlain447290(int *a, int *b);	// 0x00447200

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - the arguments of UnkPlain432DA0, packed for the protection
class ArgumentsPlain432DA0
{
public:
	ArgumentsPlain432DA0(int *a, int *b);	// 0x00446ff0

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - the arguments of UnkPlain447110, packed for the protection
class ArgumentsPlain447110
{
public:
	ArgumentsPlain447110(int *a, int *b);	// 0x00447080

private:
	int m_unk0[8];	// +0x00
};
int Unk447110(int a, int b);	// 0x00447110

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x4462b0
inline int Call446B10(int a, int b)
{
	if (g_unk68D82C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D82C.m_object.m_function;
		__int64 context = g_unk68D82C.m_object.m_context;
		ArgumentsPlain446B10 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk446B10(a, b);
}

// name: inferred - decodes a number; the exe only expands it, in 0x4462b0
inline int Call447290(int a, int b)
{
	if (g_unk68D82C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D82C.m_object.m_function;
		__int64 context = g_unk68D82C.m_object.m_context;
		ArgumentsPlain447290 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447290(a, b);
}

// name: inferred - decodes a number of another kind; the exe only expands it, in 0x4462b0
inline int Call432DA0(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		ArgumentsPlain432DA0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432DA0(a, b);
}

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x4462b0
inline int Call447110(int a, int b)
{
	if (g_unk68D82C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D82C.m_object.m_function;
		__int64 context = g_unk68D82C.m_object.m_context;
		ArgumentsPlain447110 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447110(a, b);
}

extern ProtectedEntry g_unk691C60;	// 0x00691c60

// name: inferred - the arguments of Unk4C5C60, packed for the protection
class ArgumentsPlain4C5C60
{
public:
	ArgumentsPlain4C5C60(int *a, int *b);	// 0x004c5bd0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C5C60(int a, int b);	// 0x004c5c60

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x4c4f80
inline int Call4C5C60(int a, int b)
{
	if (g_unk691C60.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691C60.m_object.m_function;
		__int64 context = g_unk691C60.m_object.m_context;
		ArgumentsPlain4C5C60 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C5C60(a, b);
}

// name: inferred - the arguments of Unk4C62E0, packed for the protection
class ArgumentsPlain4C62E0
{
public:
	ArgumentsPlain4C62E0(int *a, int *b);	// 0x004c6250

private:
	int m_unk0[8];	// +0x00
};
int Unk4C62E0(int a, int b);	// 0x004c62e0

// name: inferred - decodes a number; the exe only expands it, in 0x4c4f80
inline int Call4C62E0(int a, int b)
{
	if (g_unk691C60.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691C60.m_object.m_function;
		__int64 context = g_unk691C60.m_object.m_context;
		ArgumentsPlain4C62E0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C62E0(a, b);
}

// name: inferred - the arguments of Unk4C6160, packed for the protection
class ArgumentsPlain4C6160
{
public:
	ArgumentsPlain4C6160(int *a, int *b);	// 0x004c60d0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C6160(int a, int b);	// 0x004c6160

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x4c4f80
inline int Call4C6160(int a, int b)
{
	if (g_unk691C60.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691C60.m_object.m_function;
		__int64 context = g_unk691C60.m_object.m_context;
		ArgumentsPlain4C6160 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C6160(a, b);
}

// name: inferred - the arguments of Unk4C5DF0, packed for the protection
class ArgumentsPlain4C5DF0
{
public:
	ArgumentsPlain4C5DF0(int *a, int *b);	// 0x004c5d60

private:
	int m_unk0[8];	// +0x00
};
int Unk4C5DF0(int a, int b);	// 0x004c5df0

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x4c50f0
inline int Call4C5DF0(int a, int b)
{
	if (g_unk690A30.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690A30.m_object.m_function;
		__int64 context = g_unk690A30.m_object.m_context;
		ArgumentsPlain4C5DF0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C5DF0(a, b);
}

// name: inferred - the arguments of Unk4C65E0, packed for the protection
class ArgumentsPlain4C65E0
{
public:
	ArgumentsPlain4C65E0(int *a, int *b);	// 0x004c6550

private:
	int m_unk0[8];	// +0x00
};
int Unk4C65E0(int a, int b);	// 0x004c65e0

// name: inferred - decodes a number; the exe only expands it, in 0x4c50f0
inline int Call4C65E0(int a, int b)
{
	if (g_unk690A30.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690A30.m_object.m_function;
		__int64 context = g_unk690A30.m_object.m_context;
		ArgumentsPlain4C65E0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C65E0(a, b);
}

// name: inferred - the arguments of Unk4C6460, packed for the protection
class ArgumentsPlain4C6460
{
public:
	ArgumentsPlain4C6460(int *a, int *b);	// 0x004c63d0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C6460(int a, int b);	// 0x004c6460

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x4c50f0
inline int Call4C6460(int a, int b)
{
	if (g_unk690A30.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690A30.m_object.m_function;
		__int64 context = g_unk690A30.m_object.m_context;
		ArgumentsPlain4C6460 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C6460(a, b);
}

// name: inferred - the arguments of Unk41F470, packed for the protection
class Arguments41F3E0
{
public:
	Arguments41F3E0(int *a, int *b);	// 0x0041f3e0

private:
	int m_unk0[8];	// +0x00
};
int Unk41F470(int a, int b);	// 0x0041f470

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x41e910. Unk41F470 with its own arguments
inline int Call41F3E0(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments41F3E0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41F470(a, b);
}

// name: inferred - the arguments of Unk432DA0, packed for the protection
class Arguments4202E0
{
public:
	Arguments4202E0(int *a, int *b);	// 0x004202e0

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - decodes a number; the exe only expands it, in 0x41e910. Unk432DA0 with its own arguments
inline int Call4202E0(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments4202E0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432DA0(a, b);
}

// name: inferred - the arguments of Unk4201F0, packed for the protection
class Arguments420160
{
public:
	Arguments420160(int *a, int *b);	// 0x00420160

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x41e910. Unk4201F0 with its own arguments
inline int Call420160(int a, int b)
{
	if (g_unk68BE68.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BE68.m_object.m_function;
		__int64 context = g_unk68BE68.m_object.m_context;
		Arguments420160 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4201F0(a, b);
}

// name: inferred - the arguments of Unk41F2F0, packed for the protection
class Arguments41F260
{
public:
	Arguments41F260(int *a, int *b);	// 0x0041f260

private:
	int m_unk0[8];	// +0x00
};
int Unk41F2F0(int a, int b);	// 0x0041f2f0

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x41e910. Unk41F2F0 with its own arguments
inline int Call41F260(int a, int b)
{
	if (g_unk690420.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690420.m_object.m_function;
		__int64 context = g_unk690420.m_object.m_context;
		Arguments41F260 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41F2F0(a, b);
}

// name: inferred - the arguments of Unk420070, packed for the protection
class Arguments41FFE0
{
public:
	Arguments41FFE0(int *a, int *b);	// 0x0041ffe0

private:
	int m_unk0[8];	// +0x00
};
int Unk420070(int a, int b);	// 0x00420070

// name: inferred - decodes a number; the exe only expands it, in 0x41e910. Unk420070 with its own arguments
inline int Call41FFE0(int a, int b)
{
	if (g_unk690420.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690420.m_object.m_function;
		__int64 context = g_unk690420.m_object.m_context;
		Arguments41FFE0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk420070(a, b);
}

// name: inferred - the arguments of Unk41FEF0, packed for the protection
class Arguments41FE60
{
public:
	Arguments41FE60(int *a, int *b);	// 0x0041fe60

private:
	int m_unk0[8];	// +0x00
};
int Unk41FEF0(int a, int b);	// 0x0041fef0

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x41e910. Unk41FEF0 with its own arguments
inline int Call41FE60(int a, int b)
{
	if (g_unk690420.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690420.m_object.m_function;
		__int64 context = g_unk690420.m_object.m_context;
		Arguments41FE60 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41FEF0(a, b);
}

extern ProtectedEntry g_unk68FE10;	// 0x0068fe10
extern ProtectedEntry g_unk68DCB8;	// 0x0068dcb8

// name: inferred - the arguments of Unk4C9B90, packed for the protection
class Arguments4C9B00
{
public:
	Arguments4C9B00(int *a, int *b);	// 0x004c9b00

private:
	int m_unk0[8];	// +0x00
};
int Unk4C9B90(int a, int b);	// 0x004c9b90

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x4c8b50. Unk4C9B90 with its own arguments
inline int Call4C9B00(int a, int b)
{
	if (g_unk68FE10.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68FE10.m_object.m_function;
		__int64 context = g_unk68FE10.m_object.m_context;
		Arguments4C9B00 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C9B90(a, b);
}

// name: inferred - the arguments of Unk4C9D20, packed for the protection
class Arguments4C9C90
{
public:
	Arguments4C9C90(int *a, int *b);	// 0x004c9c90

private:
	int m_unk0[8];	// +0x00
};
int Unk4C9D20(int a, int b);	// 0x004c9d20

// name: inferred - decodes a pointer; the exe only expands it, in 0x4c8b50. Unk4C9D20 with its own arguments
inline int Call4C9C90(int a, int b)
{
	if (g_unk68DCB8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68DCB8.m_object.m_function;
		__int64 context = g_unk68DCB8.m_object.m_context;
		Arguments4C9C90 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C9D20(a, b);
}

// name: inferred - the arguments of Unk4CA020, packed for the protection
class Arguments4C9F90
{
public:
	Arguments4C9F90(int *a, int *b);	// 0x004c9f90

private:
	int m_unk0[8];	// +0x00
};
int Unk4CA020(int a, int b);	// 0x004ca020

// name: inferred - decodes a number; the exe only expands it, in 0x4c8b50. Unk4CA020 with its own arguments
inline int Call4C9F90(int a, int b)
{
	if (g_unk68FE10.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68FE10.m_object.m_function;
		__int64 context = g_unk68FE10.m_object.m_context;
		Arguments4C9F90 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4CA020(a, b);
}

// name: inferred - the arguments of Unk4C9EA0, packed for the protection
class Arguments4C9E10
{
public:
	Arguments4C9E10(int *a, int *b);	// 0x004c9e10

private:
	int m_unk0[8];	// +0x00
};
int Unk4C9EA0(int a, int b);	// 0x004c9ea0

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x4c8b50. Unk4C9EA0 with its own arguments
inline int Call4C9E10(int a, int b)
{
	if (g_unk68FE10.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68FE10.m_object.m_function;
		__int64 context = g_unk68FE10.m_object.m_context;
		Arguments4C9E10 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C9EA0(a, b);
}

// name: inferred - the arguments of Unk4BD430, packed for the protection
class Arguments4BD3A0
{
public:
	Arguments4BD3A0(int *a, int *b);	// 0x004bd3a0

private:
	int m_unk0[8];	// +0x00
};
int Unk4BD430(int a, int b);	// 0x004bd430

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x4b8a10 and 0x4bb7f0. Unk4BD430 with its own arguments
inline int Call4BD3A0(int a, int b)
{
	if (g_unk691958.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691958.m_object.m_function;
		__int64 context = g_unk691958.m_object.m_context;
		Arguments4BD3A0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BD430(a, b);
}

// name: inferred - the arguments of Unk4BDD90, packed for the protection
class Arguments4BDD00
{
public:
	Arguments4BDD00(int *a, int *b);	// 0x004bdd00

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - decodes a number; the exe only expands it, in 0x4b8a10. Unk4BDD90 with its own arguments
inline int Call4BDD00(int a, int b)
{
	if (g_unk691958.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691958.m_object.m_function;
		__int64 context = g_unk691958.m_object.m_context;
		Arguments4BDD00 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BDD90(a, b);
}

// name: inferred - the arguments of Unk4BDC10, packed for the protection
class Arguments4BDB80
{
public:
	Arguments4BDB80(int *a, int *b);	// 0x004bdb80

private:
	int m_unk0[8];	// +0x00
};
int Unk4BDC10(int a, int b);	// 0x004bdc10

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x4b8a10 and 0x4bb7f0. Unk4BDC10 with its own arguments
inline int Call4BDB80(int a, int b)
{
	if (g_unk691958.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691958.m_object.m_function;
		__int64 context = g_unk691958.m_object.m_context;
		Arguments4BDB80 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BDC10(a, b);
}

// name: inferred - the arguments of Unk4BD5B0, packed for the protection
class Arguments4BD520
{
public:
	Arguments4BD520(int *a, int *b);	// 0x004bd520

private:
	int m_unk0[8];	// +0x00
};
int Unk4BD5B0(int a, int b);	// 0x004bd5b0

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x4bb7f0. Unk4BD5B0 with its own arguments
inline int Call4BD520(int a, int b)
{
	if (g_unk690118.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690118.m_object.m_function;
		__int64 context = g_unk690118.m_object.m_context;
		Arguments4BD520 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BD5B0(a, b);
}

// name: inferred - the arguments of Unk4BE210, packed for the protection
class Arguments4BE180
{
public:
	Arguments4BE180(int *a, int *b);	// 0x004be180

private:
	int m_unk0[8];	// +0x00
};
int Unk4BE210(int a, int b);	// 0x004be210

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x4bb7f0. Unk4BE210 with its own arguments
inline int Call4BE180(int a, int b)
{
	if (g_unk690118.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690118.m_object.m_function;
		__int64 context = g_unk690118.m_object.m_context;
		Arguments4BE180 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4BE210(a, b);
}

extern ProtectedEntry g_unk691040;	// 0x00691040

// name: inferred - the arguments of Unk41EFD0, packed for the protection
class Arguments41EF40
{
public:
	Arguments41EF40(int *a, int *b);	// 0x0041ef40

private:
	int m_unk0[8];	// +0x00
};
int Unk41EFD0(int a, int b);	// 0x0041efd0

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x41c1d0. Unk41EFD0 with its own arguments
inline int Call41EF40(int a, int b)
{
	if (g_unk68FF94.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68FF94.m_object.m_function;
		__int64 context = g_unk68FF94.m_object.m_context;
		Arguments41EF40 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41EFD0(a, b);
}

// name: inferred - the arguments of Unk41FA70, packed for the protection
class Arguments41F9E0
{
public:
	Arguments41F9E0(int *a, int *b);	// 0x0041f9e0

private:
	int m_unk0[8];	// +0x00
};
int Unk41FA70(int a, int b);	// 0x0041fa70

// name: inferred - decodes a number; the exe only expands it, in 0x41c1d0. Unk41FA70 with its own arguments
inline int Call41F9E0(int a, int b)
{
	if (g_unk68FF94.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68FF94.m_object.m_function;
		__int64 context = g_unk68FF94.m_object.m_context;
		Arguments41F9E0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41FA70(a, b);
}

// name: inferred - the arguments of Unk41F8F0, packed for the protection
class Arguments41F860
{
public:
	Arguments41F860(int *a, int *b);	// 0x0041f860

private:
	int m_unk0[8];	// +0x00
};
int Unk41F8F0(int a, int b);	// 0x0041f8f0

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x41c1d0. Unk41F8F0 with its own arguments
inline int Call41F860(int a, int b)
{
	if (g_unk68FF94.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68FF94.m_object.m_function;
		__int64 context = g_unk68FF94.m_object.m_context;
		Arguments41F860 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41F8F0(a, b);
}

// name: inferred - the arguments of Unk41F160, packed for the protection
class Arguments41F0D0
{
public:
	Arguments41F0D0(int *a, int *b);	// 0x0041f0d0

private:
	int m_unk0[8];	// +0x00
};
int Unk41F160(int a, int b);	// 0x0041f160

// name: inferred - compares two encoded numbers; the exe only expands it, in 0x41c1d0. Unk41F160 with its own arguments
inline int Call41F0D0(int a, int b)
{
	if (g_unk691040.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691040.m_object.m_function;
		__int64 context = g_unk691040.m_object.m_context;
		Arguments41F0D0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41F160(a, b);
}

// name: inferred - the arguments of Unk41FD70, packed for the protection
class Arguments41FCE0
{
public:
	Arguments41FCE0(int *a, int *b);	// 0x0041fce0

private:
	int m_unk0[8];	// +0x00
};
int Unk41FD70(int a, int b);	// 0x0041fd70

// name: inferred - decodes a number; the exe only expands it, in 0x41c1d0. Unk41FD70 with its own arguments
inline int Call41FCE0(int a, int b)
{
	if (g_unk691040.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691040.m_object.m_function;
		__int64 context = g_unk691040.m_object.m_context;
		Arguments41FCE0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41FD70(a, b);
}

// name: inferred - the arguments of Unk41FBF0, packed for the protection
class Arguments41FB60
{
public:
	Arguments41FB60(int *a, int *b);	// 0x0041fb60

private:
	int m_unk0[8];	// +0x00
};
int Unk41FBF0(int a, int b);	// 0x0041fbf0

// name: inferred - adds two encoded numbers; the exe only expands it, in 0x41c1d0. Unk41FBF0 with its own arguments
inline int Call41FB60(int a, int b)
{
	if (g_unk691040.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691040.m_object.m_function;
		__int64 context = g_unk691040.m_object.m_context;
		Arguments41FB60 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41FBF0(a, b);
}

// name: inferred - the arguments of Unk4C4D70, packed for the protection
class Arguments4C4CE0
{
public:
	Arguments4C4CE0(int *a, int *b);	// 0x004c4ce0

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - decodes a number; the exe only expands it, in 0x4c3290. Unk4C4D70 with its own arguments
inline int Call4C4CE0(int a, int b)
{
	if (g_unk68D098.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D098.m_object.m_function;
		__int64 context = g_unk68D098.m_object.m_context;
		Arguments4C4CE0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C4D70(a, b);
}

// name: inferred - the arguments of Unk4C4BF0, packed for the protection
class Arguments4C4B60
{
public:
	Arguments4C4B60(int *a, int *b);	// 0x004c4b60

private:
	int m_unk0[8];	// +0x00
};

// name: inferred - encodes a number; the exe only expands it, in 0x4c3290. Unk4C4BF0 with its own arguments
inline int Call4C4B60(int a, int b)
{
	if (g_unk68F1F0.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68F1F0.m_object.m_function;
		__int64 context = g_unk68F1F0.m_object.m_context;
		Arguments4C4B60 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C4BF0(a, b);
}

// name: inferred - the arguments of Unk4C4A60, packed for the protection
class Arguments4C49D0
{
public:
	Arguments4C49D0(int *a, int *b);	// 0x004c49d0

private:
	int m_unk0[8];	// +0x00
};
int Unk4C4A60(int a, int b);	// 0x004c4a60

// name: inferred - tells whether two encoded numbers are equal; the exe only expands it, in 0x4c3290. Unk4C4A60 with its own arguments
inline int Call4C49D0(int a, int b)
{
	if (g_unk68F1F0.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68F1F0.m_object.m_function;
		__int64 context = g_unk68F1F0.m_object.m_context;
		Arguments4C49D0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C4A60(a, b);
}

// name: inferred - encoded index in 0x4c4f80. The class is seen in 0x4ca150, where nothing is expanded, see ProtectedInt4CD8D0
class ProtectedInt4C62E0
{
public:
	explicit ProtectedInt4C62E0(int encoded) { m_encoded = encoded; }
	int Decode() const { return Call4C62E0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt4C62E0 &other) const { return Call4C5C60(m_encoded, other.m_encoded) != (int)0xCF0A02C1; }
	void Increment() { m_encoded = Call4C6160(m_encoded, 0xED1A83F8); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in 0x44aa30, see ProtectedInt4C62E0
class ProtectedInt44D440
{
public:
	explicit ProtectedInt44D440(int encoded) { m_encoded = encoded; }
	int Decode() const { return Unk44D440(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt44D440 &other) const { return Unk44D260(m_encoded, other.m_encoded) != 0x190AA5A0; }
	void Increment() { m_encoded = Unk44D3D0(m_encoded, 0x38588589); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in 0x4c50f0
class ProtectedInt4C65E0
{
public:
	ProtectedInt4C65E0(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Unk4C5B50(value, value);
	}
	int Decode() const { return Call4C65E0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt4C65E0 &other) const { return Call4C5DF0(m_encoded, other.m_encoded) != (int)0xDF31FF7E; }
	void Increment() { m_encoded = Call4C6460(m_encoded, 0xFC30FE5F); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in 0x4462b0, see ProtectedInt4C62E0
class ProtectedInt447290
{
public:
	ProtectedInt447290(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Unk446A10(value, value);
	}
	int Decode() const { return Call447290(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt447290 &other) const { return Call446B10(m_encoded, other.m_encoded) != (int)0xA9C8C681; }
	void Increment() { m_encoded = Call447110(m_encoded, 0x2B8BC39A); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in the first loop of 0x41e910, see ProtectedInt4C62E0
class ProtectedInt4202E0
{
public:
	explicit ProtectedInt4202E0(int encoded) { m_encoded = encoded; }
	int Decode() const { return Call4202E0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt4202E0 &other) const { return Call41F3E0(m_encoded, other.m_encoded) != (int)0x633CB0BC; }
	void Increment() { m_encoded = Call420160(m_encoded, 0x437E94BD); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in 0x41e910 and 0x41c1d0, see ProtectedInt4C62E0
class ProtectedInt41FFE0
{
public:
	ProtectedInt41FFE0(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Unk41EEC0(value, value);
	}
	int Decode() const { return Call41FFE0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt41FFE0 &other) const { return Call41F260(m_encoded, other.m_encoded) != (int)0x1F7C450B; }
	void Increment() { m_encoded = Call41FE60(m_encoded, 0x9D7E6428); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in the first loop of 0x41c1d0, see ProtectedInt4C62E0
class ProtectedInt41F9E0
{
public:
	ProtectedInt41F9E0(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Unk41EE50(value, value);
	}
	int Decode() const { return Call41F9E0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt41F9E0 &other) const { return Call41EF40(m_encoded, other.m_encoded) != (int)0x375165E4; }
	void Increment() { m_encoded = Call41F860(m_encoded, 0x3410E4DF); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in the second loop of 0x41c1d0, see ProtectedInt4C62E0
class ProtectedInt41FCE0
{
public:
	explicit ProtectedInt41FCE0(int encoded) { m_encoded = encoded; }
	int Decode() const { return Call41FCE0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt41FCE0 &other) const { return Call41F0D0(m_encoded, other.m_encoded) != (int)0x802D0674; }
	void Increment() { m_encoded = Call41FB60(m_encoded, 0x222C2777); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in 0x4c8b50, see ProtectedInt4C62E0
class ProtectedInt4C9F90
{
public:
	explicit ProtectedInt4C9F90(int encoded) { m_encoded = encoded; }
	int Decode() const { return Call4C9F90(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt4C9F90 &other) const { return Call4C9B00(m_encoded, other.m_encoded) != (int)0x2968FE6F; }
	void Increment() { m_encoded = Call4C9E10(m_encoded, 0xA8287B7C); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in 0x4b8a10, see ProtectedInt4C62E0
class ProtectedInt4BDD00
{
public:
	explicit ProtectedInt4BDD00(int encoded) { m_encoded = encoded; }
	int Decode() const { return Call4BDD00(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt4BDD00 &other) const { return Call4BD3A0(m_encoded, other.m_encoded) != (int)0x75156AE2; }
	void Increment() { m_encoded = Call4BDB80(m_encoded, 0xF6556EC1); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in the second loop of 0x4bb7f0, see ProtectedInt4C62E0
class ProtectedInt4BD6A0
{
public:
	ProtectedInt4BD6A0(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Unk4BD2B0(value, value);
	}
	int Decode() const { return Unk4BD6A0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt4BD6A0 &other) const { return Call4BD3A0(m_encoded, other.m_encoded) != (int)0x75156AE2; }
	void Increment() { m_encoded = Call4BDB80(m_encoded, 0xF6556EC1); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded index in the first loop of 0x4bb7f0, see ProtectedInt4C62E0
class ProtectedInt4BD7F0
{
public:
	ProtectedInt4BD7F0(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Unk4BD320(value, value);
	}
	int Decode() const { return Unk4BD7F0(m_encoded, m_encoded); }
	bool operator<(const ProtectedInt4BD7F0 &other) const { return Call4BD520(m_encoded, other.m_encoded) != (int)0x5CBEEFBB; }
	void Increment() { m_encoded = Call4BE180(m_encoded, 0xFDED4FA2); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded size in 0x4462b0, see ProtectedInt4C62E0
class ProtectedInt432DA0
{
public:
	explicit ProtectedInt432DA0(int encoded) { m_encoded = encoded; }
	int Decode() const { return Call432DA0(m_encoded, m_encoded); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded size in 0x4c3290, see ProtectedInt4C62E0
class ProtectedInt4C4CE0
{
public:
	explicit ProtectedInt4C4CE0(int encoded) { m_encoded = encoded; }
	int Decode() const { return Call4C4CE0(m_encoded, m_encoded); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded pointer in 0x4c8b50, see ProtectedInt4C62E0
class ProtectedMaterial
{
public:
	explicit ProtectedMaterial(int encoded) { m_encoded = encoded; }
	Material *Decode() const { return (Material *)Call4C9C90(m_encoded, m_encoded); }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

// name: inferred - encoded type of a buffer in 0x4c3290, see ProtectedInt4C62E0
class ProtectedInt4C4B60
{
public:
	ProtectedInt4C4B60(int value, int mode, int encoded)
	{
		if (mode == PROTECTED_ENCODED)
			m_encoded = encoded;
		else if (mode == PROTECTED_PLAIN)
			m_encoded = Call4C4B60(value, value);
	}
	bool operator==(const ProtectedInt4C4B60 &other) const { return Call4C49D0(m_encoded, other.m_encoded) != 0x2E7EC345; }

	int m_unk0;			// +0x00, not set by the constructor
	int m_encoded;		// +0x04
};

#endif
