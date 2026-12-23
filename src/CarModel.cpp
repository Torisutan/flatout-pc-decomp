// File name: inferred, see CarModel.h.
#include "CarModel.h"

// FUNCTION: FLATOUT 0x004237c0
// name: inferred - reads characters up to a zero or the end of the file
String ReadString(File *file)
{
	static String text;	// 0x006c607c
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
