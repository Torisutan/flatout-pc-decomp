// File name: inferred (0x4c3290 reads the model files and is the only caller of 0x4c31c0).
#include "File.h"
#include "Ragdoll.h"

// FUNCTION: FLATOUT 0x004c31c0
// name: inferred - reads characters up to a zero or the end of the file, second copy of 0x4237c0
static String ReadString(File *file)
{
	static String text;	// 0x006c605c
	text = "";
	char character = file->ReadChar();
	while (character)
	{
		if (file->IsAtEnd())
			break;
		text += character;
		character = file->ReadChar();
	}
	return text;
}

// FUNCTION: FLATOUT 0x004c4700
// name: inferred - see MaterialRecord
MaterialRecord::MaterialRecord()
{
}

// FUNCTION: FLATOUT 0x004c4730
// name: inferred - see MaterialRecord
MaterialRecord::~MaterialRecord()
{
}
