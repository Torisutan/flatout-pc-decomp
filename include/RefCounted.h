// Object that counts its owners.
// File name: inferred (0x4beb40, 0x4ce5f0 and 0x4beff0 construct objects that start with this class).
#ifndef REFCOUNTED_H
#define REFCOUNTED_H

// name: inferred - the count starts with 1, the last one who releases the object deletes it
// INSTANCE: FLATOUT 0x0065d9b4 ??_7RefCounted@@6B@
// INSTANCE: FLATOUT 0x00411550 ??_GRefCounted@@UAEPAXI@Z
class RefCounted
{
public:
	RefCounted() : m_references(1) {}
	virtual ~RefCounted() {}

	void Release()
	{
		if (--m_references <= 0)
			delete this;
	}
	int AddReference() { return ++m_references; }	// expanded in 0x4c0220 and 0x4ce780

	int m_references;	// +0x04
};

#endif
