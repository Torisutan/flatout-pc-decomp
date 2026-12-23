// File name: inferred (functions 0x4eeda0..0x4eee50).
#include "Bfs.h"
#include <ctype.h>

// FUNCTION: FLATOUT 0x004eeda0
// name: inferred - lower case with one kind of slashes, returns the length
int NormalizePath(char *destination, const char *source, int backslashes)
{
	if (!backslashes)
	{
		unsigned int length = strlen(source);
		for (unsigned int i = 0; i < length; i++)
		{
			char c = *source++;
			if (c == '\\')
				c = '/';
			else if (isupper(c))
				c += 'a' - 'A';
			*destination++ = c;
		}
		*destination = 0;
		return length;
	}
	char *start = destination;
	*destination = 0;
	destination += strlen(destination);
	char c;
	while ((c = *source) != 0)
	{
		source++;
		if (c == '/')
			c = '\\';
		if (isupper(c))
			c += 'a' - 'A';
		*destination++ = c;
	}
	*destination = 0;
	return destination - start;
}

// FUNCTION: FLATOUT 0x004eee50
// name: inferred - adds an archive, the first one creates the manager; NULL closes them all
void OpenBfsArchive(const char *name)
{
	if (name)
	{
		if (!g_bfsManager)
			g_bfsManager = new BfsManager;
		g_bfsManager->AddArchive(name);
	}
	else
	{
		delete g_bfsManager;
		g_bfsManager = NULL;
	}
}
