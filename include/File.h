// A file opened through the game's file layer.
// File name: inferred (0x4eef60 opens it with a path, 0x4ef110 closes it).
#ifndef FILE_H
#define FILE_H

#include "Bfs.h"
#include <string>

// name: inferred - constructor 0x4eef60
class File
{
public:
	int Read(void *buffer, int size) { return m_stream->Read(buffer, size); }
	void Seek(int position) { m_stream->Seek(position, 1); }

	std::string m_name;		// +0x00
	int m_flags;			// +0x1C
	Stream *m_stream;	// +0x20
	bool m_inArchive;		// +0x24
};

#endif
