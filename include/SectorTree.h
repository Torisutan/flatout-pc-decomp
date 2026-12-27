// Sectors of the track: tree of boxes and table of what can be seen from where.
// File name: inferred (0x4d1620, 0x4d1790 and 0x4d1900 are neighbours and work on members of the class with vtable 0x66464c).
#ifndef SECTORTREE_H
#define SECTORTREE_H

#include "VectorMath.h"

struct Plant;
class DrawnObject;

// name: inferred - part of the track, the walks store the distance to the near plane in it
struct Sector
{
	~Sector() {}	// evidence: the array of 0x4bc860 has its size in front of it, so there is a destructor

	float m_distance;	// +0x00
	int m_unk4;			// +0x04
	int m_numPlants;	// +0x08
	const Plant *m_plants;	// +0x0C
};

class SceneNode;

// name: inferred - a sector or a node that is drawn, the walks add them to one list for the caller
struct VisibleSector
{
	union
	{
		Sector *m_sector;	// +0x0
		SceneNode *m_node;	// +0x0
	};
	unsigned int m_planes;	// +0x4, one bit for each plane that cuts it
};

// name: inferred - box of a sector
struct SectorBox
{
	~SectorBox() {}	// evidence: the array 0x134 has its size in front of it (0x4c0e50), so there is a destructor

	Vector3 m_center;		// +0x00
	Vector3 m_halfSize;		// +0x0C
	unsigned int m_index;	// +0x18, bit in m_visibleSectors
	union
	{
		Sector *m_sector;		// +0x1C, in the tree of the plants, see Scene::LoadPlants
		DrawnObject *m_drawn;	// +0x1C, in the tree of the track: part or tree, 0x4ca150
	};
};

// name: inferred - box around two others or around some sectors
struct SectorGroup
{
	Vector3 m_center;		// +0x00
	Vector3 m_halfSize;		// +0x0C
	union
	{
		SectorGroup *m_groups;	// +0x18, two of them if m_numSectors is 0
		SectorBox *m_sectors;	// +0x18
		int m_offset;			// +0x18, in the file: bytes from the start of the array
	};
	int m_numSectors;		// +0x1C
};

// name: string - the file is "geometry/track_bvh.gen" (0x4bc4b0)
struct SectorTree
{
	// evidence: 0x004c0d70 clears these members in front of its own constants, before the calls of its body
	SectorTree()
	{
		m_sectors = NULL;
		m_groups = NULL;
		m_numSectors = 0;
		m_numGroups = 0;
	}
	void Load(const char *name);	// 0x004d1620

	SectorBox *m_sectors;		// +0x0
	SectorGroup *m_groups;		// +0x4
	int m_numSectors;			// +0x8
	int m_numGroups;			// +0xC
};

// name: inferred - node of a binary tree, the lowest two bits are an axis or 3 for a sector
union TreeNode
{
	float m_cut;			// +0x0
	unsigned int m_bits;	// +0x0
};

// name: string - the file is "geometry/plant_vdb.gen" (0x4bc860), the sectors that hold the plants
struct PlantTree
{
	// evidence: 0x004c0d70 clears these members in front of its own constants, before the calls of its body
	PlantTree()
	{
		m_nodes = NULL;
		m_boxes = NULL;
		m_numBoxes = 0;
	}
	void Load(const char *name);	// 0x004d19b0

	TreeNode *m_nodes;			// +0x00, the children of node n are 2 * n and 2 * n + 1, the first one is 1
	SectorBox *m_boxes;			// +0x04
	int m_numNodes;				// +0x08
	int m_numBoxes;				// +0x0C
	Vector3 m_min;				// +0x10
	Vector3 m_max;				// +0x1C
};

enum
{
	CELL_LEAF = 0x8000,	// name: inferred - 0x4d1790 stops at a node with this bit
	NO_CELL = 0x7FFF	// name: inferred - result of 0x4d1790 for a point outside
};

// name: inferred - node of the tree that divides the space into cells, children count from 1
struct CellNode
{
	unsigned short m_children[2];	// +0x00, behind the plane and in front of it
	Vector3 m_normal;				// +0x04
	float m_distance;				// +0x10
	unsigned int m_cell;			// +0x14
};

// name: inferred - the same with a normal of 16 bits
struct PackedCellNode
{
	unsigned short m_children[2];	// +0x0
	unsigned short m_cell;			// +0x4
	short m_normal[3];				// +0x6
	float m_distance;				// +0xC
};

// name: string - the file is "geometry/track_spvs.gen" (0x4bc4b0), sectors that can be seen from a cell
struct VisibilitySet
{
	short *m_rows;				// +0x00, one for each cell, -1 for none
	short *m_columns;			// +0x04, one for each sector, -1 for none
	void *m_nodes;				// +0x08, CellNode or PackedCellNode
	void *m_unkC;				// +0x0C
	void *m_unk10;				// +0x10
	unsigned char *m_bits;		// +0x14
	int m_unk18[6];				// +0x18
	Vector3 m_min;				// +0x30
	Vector3 m_max;				// +0x3C
	int m_unk48;				// +0x48
	unsigned int m_numCells;	// +0x4C
	int m_rowSize;				// +0x50, bits
	int m_unk54[3];				// +0x54
	int m_numSectors;			// +0x60
	int m_unk64[2];				// +0x64
	unsigned int m_flags;		// +0x6C, 1: the nodes are packed
};

int FindCell(const VisibilitySet *set, const Vector3 &point);
void GetVisibleSectors(const VisibilitySet *set, int cell, unsigned int *visible);

#endif
