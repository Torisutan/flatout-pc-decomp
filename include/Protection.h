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

extern ProtectedObject g_unk68BEA0;	// 0x0068bea0
extern ProtectedObject g_unk68E300;	// 0x0068e300
extern ProtectedObject g_unk68CC44;	// 0x0068cc44
extern ProtectedObject g_unk690150;	// 0x00690150
extern ProtectedObject g_unk68C4B0;	// 0x0068c4b0
extern ProtectedObject g_unk68D6E0;	// 0x0068d6e0
extern ProtectedObject g_unk691380;	// 0x00691380
extern ProtectedObject g_unk68F9BC;	// 0x0068f9bc
extern ProtectedObject g_unk690760;	// 0x00690760
extern ProtectedObject g_unk68DB6C;	// 0x0068db6c

// name: inferred - the arguments of Unk431F80, packed for the protection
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
	if (g_unk68DB6C.IsRegistered())
	{
		ProtectedFunction function = g_unk68DB6C.m_function;
		__int64 context = g_unk68DB6C.m_context;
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
	if (g_unk68DB6C.IsRegistered())
	{
		ProtectedFunction function = g_unk68DB6C.m_function;
		__int64 context = g_unk68DB6C.m_context;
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
	if (g_unk690760.IsRegistered())
	{
		ProtectedFunction function = g_unk690760.m_function;
		__int64 context = g_unk690760.m_context;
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
	if (g_unk690760.IsRegistered())
	{
		ProtectedFunction function = g_unk690760.m_function;
		__int64 context = g_unk690760.m_context;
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
int Unk41EEC0(int a, int b);	// 0x0041eec0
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
int Unk4C5B50(int a, int b);	// 0x004c5b50
int Unk4CD9E0(int a, int b);	// 0x004cd9e0
int Unk4CDCC0(int a, int b);	// 0x004cdcc0
int Unk50C700(int a, int b);	// 0x0050c700

// name: inferred - two addresses that the constructor of Game gives to Unk4434E0
struct ProtectedRequest
{
	const int *m_unk0;	// +0x0, g_unk68BC58
	int **m_unk4;		// +0x4, the variable is read again behind the call
};

// Tables that only the constructor of Game uses, their meaning is not known. The number of entries is the space until the next known variable
extern int g_unk68BC58[23];	// 0x0068bc58
extern int g_unk68BCB4[10];	// 0x0068bcb4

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

extern ProtectedObject g_unk68FFCC;	// 0x0068ffcc
extern ProtectedObject g_unk68E910;	// 0x0068e910
extern ProtectedObject g_unk68D0D0;	// 0x0068d0d0
extern ProtectedObject g_unk691990;	// 0x00691990
extern ProtectedObject g_unk68C93C;	// 0x0068c93c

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

#endif
