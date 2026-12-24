// File name: inferred, see SectorTree.h.
#include "File.h"
#include "SectorTree.h"

// FUNCTION: FLATOUT 0x004d1620
// name: inferred - reads both arrays and turns the offsets of the groups into pointers
void SectorTree::Load(const char *name)
{
	File file;
	file.Open(name, STREAM_READ | FILE_UNK8);
	int header[3];
	file.Read(header, sizeof(header));
	m_numSectors = header[2];
	m_sectors = (SectorBox *)malloc(m_numSectors * sizeof(SectorBox));
	file.Read(m_sectors, m_numSectors * sizeof(SectorBox));
	int numGroups;
	file.Read(&numGroups, sizeof(numGroups));
	m_numGroups = numGroups;
	m_groups = (SectorGroup *)malloc(m_numGroups * sizeof(SectorGroup));
	file.Read(m_groups, m_numGroups * sizeof(SectorGroup));
	for (int i = 0; i < m_numGroups; i++)
	{
		if (m_groups[i].m_numSectors)
			m_groups[i].m_sectors = (SectorBox *)((char *)m_sectors + m_groups[i].m_offset);
		else
			m_groups[i].m_groups = (SectorGroup *)((char *)m_groups + m_groups[i].m_offset);
	}
	file.Close();
}

// FUNCTION: FLATOUT 0x004d1790
// name: inferred - goes down the tree to the cell of a point
int FindCell(const VisibilitySet *set, const Vector3 &point)
{
	if (!set->m_nodes || point.x < set->m_min.x || point.x > set->m_max.x || point.y < set->m_min.y || point.y > set->m_max.y
		|| point.z < set->m_min.z || point.z > set->m_max.z)
		return NO_CELL;
	if (set->m_flags & 1)
	{
		const PackedCellNode *nodes = (const PackedCellNode *)set->m_nodes;
		const PackedCellNode *node = nodes;
		while (!(node->m_cell & CELL_LEAF))
		{
			float x = node->m_normal[0] * (1.0f / 32767.0f);
			float y = node->m_normal[1] * (1.0f / 32767.0f);
			float z = node->m_normal[2] * (1.0f / 32767.0f);
			if (x * point.x + y * point.y + z * point.z + node->m_distance <= 0.0f)
				node = &nodes[node->m_children[0] - 1];
			else
				node = &nodes[node->m_children[1] - 1];
		}
		unsigned int cell = node->m_cell;
		return cell & NO_CELL;
	}
	const CellNode *nodes = (const CellNode *)set->m_nodes;
	const CellNode *node = nodes;
	while (!(node->m_cell & CELL_LEAF))
	{
		if (node->m_normal.x * point.x + node->m_normal.y * point.y + node->m_normal.z * point.z + node->m_distance <= 0.0f)
			node = &nodes[node->m_children[0] - 1];
		else
			node = &nodes[node->m_children[1] - 1];
	}
	unsigned int cell = node->m_cell;
	return cell & NO_CELL;
}

// FUNCTION: FLATOUT 0x004d1900
// name: inferred - sets the bits of the sectors that can be seen from the cell, all of them if the cell is unknown
void GetVisibleSectors(const VisibilitySet *set, int cell, unsigned int *visible)
{
	int numSectors = set->m_numSectors;
	if ((unsigned int)cell >= set->m_numCells)
	{
		memset(visible, 0xFF, (numSectors + 7) >> 3);
		return;
	}
	if (set->m_rows[cell] == -1)
		return;
	int row = set->m_rows[cell] * set->m_rowSize;
	for (int i = 0; i < numSectors; i++)
	{
		int column = set->m_columns[i];
		if (column >= 0)
		{
			int bit = column + row;
			if (set->m_bits[bit >> 3] & (1 << (bit & 7)))
				visible[i >> 5] |= 1 << (i & 31);
		}
	}
}

// FUNCTION: FLATOUT 0x004d19b0
// name: inferred - see PlantTree
void PlantTree::Load(const char *name)
{
	File file;
	file.Open(name, STREAM_READ | FILE_UNK8);
	int data[8];
	file.Read(data, 4 * sizeof(int));
	int numBoxes = data[3];
	m_boxes = new SectorBox[numBoxes];
	file.Read(m_boxes, numBoxes * sizeof(SectorBox));
	file.Read(data, sizeof(int));
	file.Read(&m_min, sizeof(m_min));
	file.Read(&m_max, sizeof(m_max));
	file.Read(data, sizeof(int));
	int numNodes = data[0];
	m_nodes = (TreeNode *)malloc(numNodes * sizeof(TreeNode));
	file.Read(m_nodes, numNodes * sizeof(TreeNode));
	m_numNodes = numNodes;
	m_numBoxes = numBoxes;
	file.Close();
}
