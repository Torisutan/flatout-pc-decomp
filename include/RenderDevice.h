// The object that draws, seen from the game.
// File name: inferred (0x504e93 stores its address in 0x6c0098).
#ifndef RENDERDEVICE_H
#define RENDERDEVICE_H

class Texture;

// name: inferred - only the functions the game code was seen to call have a name
class RenderDevice
{
public:
	virtual void Unk0() = 0;
	virtual void Unk4() = 0;
	virtual void Unk8() = 0;
	virtual void UnkC() = 0;
	virtual void Unk10() = 0;
	virtual void Unk14() = 0;
	virtual void Unk18() = 0;
	virtual void Unk1C() = 0;
	virtual void Unk20() = 0;
	virtual void Unk24() = 0;
	virtual void Unk28() = 0;
	virtual void Unk2C() = 0;
	virtual void Unk30() = 0;
	virtual void Unk34() = 0;
	virtual void Unk38() = 0;
	virtual void Unk3C() = 0;
	virtual void Unk40() = 0;
	virtual void Unk44() = 0;
	virtual void Unk48() = 0;
	virtual void Unk4C() = 0;
	virtual void Unk50() = 0;
	virtual void Unk54() = 0;
	virtual void Unk58() = 0;
	virtual void Unk5C() = 0;
	virtual void Unk60() = 0;
	virtual void Unk64() = 0;
	virtual void Unk68() = 0;
	virtual void Unk6C() = 0;
	virtual void Unk70() = 0;
	virtual void Unk74() = 0;
	virtual void Unk78() = 0;
	virtual void Unk7C() = 0;
	virtual void Unk80() = 0;
	virtual void Unk84() = 0;
	virtual void Unk88() = 0;
	virtual void Unk8C() = 0;
	virtual void Unk90() = 0;
	virtual void Unk94() = 0;
	virtual void Unk98() = 0;
	virtual void Unk9C() = 0;
	virtual void UnkA0() = 0;
	virtual void UnkA4() = 0;
	virtual void UnkA8() = 0;
	virtual void UnkAC() = 0;
	virtual void UnkB0() = 0;
	virtual void UnkB4() = 0;
	virtual void UnkB8() = 0;
	virtual void UnkBC() = 0;
	virtual void UnkC0() = 0;
	virtual void UnkC4() = 0;
	virtual void UnkC8() = 0;
	virtual void UnkCC() = 0;
	virtual void UnkD0() = 0;
	virtual void UnkD4() = 0;
	virtual void UnkD8() = 0;
	virtual void UnkDC() = 0;
	virtual void UnkE0() = 0;
	virtual void UnkE4() = 0;
	virtual void UnkE8() = 0;
	virtual void UnkEC() = 0;
	virtual Texture *LoadTexture(const char *name, int flags) = 0;	// slot 60
	virtual void ReloadTexture(Texture *texture, const char *name, int flags) = 0;	// slot 61

	int m_unk4;		// +0x04
	int m_width;	// +0x08
	int m_height;	// +0x0C
};

extern RenderDevice *g_renderDevice;	// 0x006c0098

#endif
