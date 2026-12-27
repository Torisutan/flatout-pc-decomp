// File name: inferred (functions of the class with vtable 0x66464c).
#include "Camera.h"
#include "DynamicObject.h"
#include "File.h"
#include "FloatToInt.h"
#include "TrackNodes.h"
#include "VectorTools.h"

VisibleSector **g_visibleSectors;

// FUNCTION: FLATOUT 0x004c0d70
// name: inferred - constructor
ActiveNodes::ActiveNodes()
{
	m_plantTree.m_nodes = NULL;
	m_plantTree.m_boxes = NULL;
	m_plantTree.m_numBoxes = 0;
	m_sectors.m_sectors = NULL;
	m_sectors.m_groups = NULL;
	m_sectors.m_numSectors = 0;
	m_sectors.m_numGroups = 0;
	Vector3 boxMin(-512.0f, -50.0f, -512.0f);
	Vector3 boxMax(512.0f, 150.0f, 512.0f);
	m_list.Init(boxMin, boxMax, 8.0f);
	m_visibility = NULL;
	m_visibleSectors = NULL;
	m_cell = NO_CELL;
}

// FUNCTION: FLATOUT 0x004c0e50
// name: inferred - destructor
ActiveNodes::~ActiveNodes()
{
	free(m_visibility);
	free(m_visibleSectors);
	free(m_sectors.m_sectors);
	free(m_sectors.m_groups);
	free(m_plantTree.m_nodes);
	delete[] m_plantTree.m_boxes;
}

// FUNCTION: FLATOUT 0x004c0ee0
// name: inferred - without the file every sector counts as visible
void ActiveNodes::LoadVisibility(const char *name)
{
	m_unk16C = 0;
	if (!FileExists(name, 0))
		m_numSectorBits = 8192;
	else
	{
		File file(name, STREAM_READ | FILE_UNK8);
		int size = file.GetSize();
		char *data = (char *)malloc(size);
		m_visibility = (VisibilitySet *)data;
		file.Read(data, size);
		file.Close();
		VisibilitySet *set = (VisibilitySet *)data;	// the file holds offsets from its start
		set->m_rows = (short *)(data + (int)set->m_rows);
		set->m_columns = (short *)(data + (int)set->m_columns);
		set->m_nodes = data + (int)set->m_nodes;
		set->m_unkC = data + (int)set->m_unkC;
		set->m_unk10 = data + (int)set->m_unk10;
		set->m_bits = (unsigned char *)data + (int)set->m_bits;
		m_numSectorBits = (m_visibility->m_numSectors + 7) & ~7;
	}
	m_visibleSectors = (unsigned int *)malloc((unsigned int)m_numSectorBits / 8);
	memset(m_visibleSectors, 0xFF, (unsigned int)m_numSectorBits / 8);
}

// FUNCTION: FLATOUT 0x004c0fe0
// name: inferred - 0x4ca150 calls it for each sector it has read
void ActiveNodes::SetSector(int index, DrawnObject *drawn)
{
	m_sectors.m_sectors[index].m_drawn = drawn;
}

// FUNCTION: FLATOUT 0x004c1000
// name: inferred - new bits when the camera has come into another cell
void ActiveNodes::UpdateVisibleSectors(const CameraView *view)
{
	if (!m_visibility)
		return;
	int cell = FindCell(m_visibility, *(const Vector3 *)view->m_matrix.m[3]);
	if (cell == m_cell)
		return;
	m_cell = cell;
	memset(m_visibleSectors, 0, (unsigned int)m_numSectorBits / 8);
	GetVisibleSectors(m_visibility, cell, m_visibleSectors);
}

// FUNCTION: FLATOUT 0x004c1070
// name: inferred - everything that the camera sees
void ActiveNodes::FindAllVisible(const CameraView *view, VisibleSector **list, float distanceScale)
{
	g_visibleSectors = list;
	Matrix matrix;
	const Matrix &camera = view->m_worldMatrix;
	matrix.SetInverseColumn(0, camera);
	matrix.SetInverseColumn(1, camera);
	matrix.SetInverseColumn(2, camera);
	matrix.SetLastColumn();
	Matrix projection;
	view->m_volume.GetProjection(projection);
	matrix *= projection;
	m_frustum.SetPlanes(matrix);
	UpdateVisibleSectors(view);
	FindVisibleSectors();
	FindVisibleNodes(distanceScale);
}

// FUNCTION: FLATOUT 0x004c11c0
// name: inferred - goes through the groups without recursion, then through the sectors of the visible ones
void ActiveNodes::FindVisibleSectors()
{
	struct Entry
	{
		SectorGroup *m_group;
		unsigned int m_planes;
	};
	struct Leaf
	{
		SectorBox *m_sectors;
		int m_numSectors;
		unsigned int m_planes;
	};
	Entry stack[1024];
	Leaf leaves[2048];
	Leaf *leaf = leaves;
	Entry *top = stack;
	Leaf *end = leaves;
	top->m_group = m_sectors.m_groups;
	top->m_planes = ALL_PLANES;
	top++;
	do
	{
		Entry *entry = top - 1;
		SectorGroup *group = entry->m_group;
		unsigned int planes = entry->m_planes;
		unsigned int crossed;
		if (m_frustum.TestBox(group->m_center, group->m_halfSize, planes, crossed))
		{
			if (group->m_numSectors)
			{
				end->m_sectors = group->m_sectors;
				end->m_numSectors = group->m_numSectors;
				end->m_planes = crossed;
				end++;
			}
			else
			{
				entry[0].m_group = &group->m_groups[1];
				entry[0].m_planes = crossed;
				entry[1].m_group = &group->m_groups[0];
				entry[1].m_planes = crossed;
				entry += 2;
			}
		}
		top = entry;
	} while (top != stack);

	while (leaf != end)
	{
		SectorBox *box = leaf->m_sectors;
		int count = leaf->m_numSectors;
		unsigned int planes = leaf->m_planes;
		leaf++;
		do
		{
			if (IsSectorOn(box->m_index))
			{
				unsigned int crossed;
				if (m_frustum.TestBox(box->m_center, box->m_halfSize, planes, crossed))
				{
					VisibleSector *&visible = *g_visibleSectors;
					visible->m_sector = box->m_sector;
					visible->m_planes = crossed;
					visible++;
				}
			}
			box++;
		} while (--count);
	}
}

// FUNCTION: FLATOUT 0x004c13e0
// name: inferred - the sectors in the other tree, seen only up to the given distance
void ActiveNodes::FindVisibleInTree(const CameraView *view, VisibleSector **list, float farClipping)
{
	if (!m_plantTree.m_numBoxes)
		return;
	UpdateVisibleSectors(view);
	Matrix matrix;
	const Matrix &camera = view->m_worldMatrix;
	matrix.SetInverseColumn(0, camera);
	matrix.SetInverseColumn(1, camera);
	matrix.SetInverseColumn(2, camera);
	matrix.SetLastColumn();
	ViewVolume volume = view->m_volume;
	volume.m_far = farClipping;
	Matrix projection;
	volume.GetProjection(projection);
	matrix *= projection;
	m_frustum.SetPlanes(matrix);
	g_visibleSectors = list;
	Vector3 boxMin = m_plantTree.m_min;
	Vector3 boxMax = m_plantTree.m_max;
	FindVisible(boxMin, boxMax, 1, ALL_PLANES);
}

// FUNCTION: FLATOUT 0x004c15a0
// name: inferred - goes down the tree and adds the visible sectors to the list
void ActiveNodes::FindVisible(const Vector3 &boxMin, const Vector3 &boxMax, int index, unsigned int planes)
{
	const TreeNode *tree = m_plantTree.m_nodes;
	unsigned int bits = tree[index - 1].m_bits;
	int axis = bits & 3;
	unsigned int crossed;
	if (axis == 3)
	{
		SectorBox *box = (SectorBox *)((char *)m_plantTree.m_boxes + (bits & ~3));
		if (!IsSectorOn(box->m_index))
			return;
		if (!m_frustum.TestBox(box->m_center, box->m_halfSize, planes, crossed))
			return;
		Sector *sector = box->m_sector;
		float distance = m_frustum.m_planes[0].GetDistance(box->m_center);
		float radius = m_frustum.m_absolutePlanes[0].m_normal.Dot(box->m_halfSize);
		sector->m_distance = distance + radius;
		VisibleSector *&visible = *g_visibleSectors;
		visible->m_sector = sector;
		visible->m_planes = crossed;
		visible++;
		return;
	}

	{
		Vector3 halfSize = boxMax - boxMin;
		halfSize *= 0.5f;
		Vector3 center = boxMin + halfSize;
		if (!m_frustum.TestBox(center, halfSize, planes, crossed))
			return;
	}

	// the two halves overlap a little
	Vector3 lowMax;
	Vector3 highMin;
	switch (axis)
	{
	case 0:
		lowMax.x = tree[index - 1].m_cut + 1.0f;
		highMin.x = tree[index - 1].m_cut - 1.0f;
		lowMax.y = boxMax.y;
		highMin.y = boxMin.y;
		lowMax.z = boxMax.z;
		highMin.z = boxMin.z;
		break;
	case 1:
		lowMax.y = tree[index - 1].m_cut + 1.0f;
		highMin.y = tree[index - 1].m_cut;
		lowMax.x = boxMax.x;
		highMin.x = boxMin.x;
		lowMax.z = boxMax.z;
		highMin.z = boxMin.z;
		break;
	default:
		lowMax.z = tree[index - 1].m_cut + 1.0f;
		highMin.z = tree[index - 1].m_cut - 1.0f;
		lowMax.x = boxMax.x;
		highMin.x = boxMin.x;
		lowMax.y = boxMax.y;
		highMin.y = boxMin.y;
		break;
	}
	FindVisible(boxMin, lowMax, index * 2, crossed);
	FindVisible(highMin, boxMax, index * 2 + 1, crossed);
}

// FUNCTION: FLATOUT 0x004c1880
// name: inferred - gives the places of all nodes with flag 1 back and empties their list
void ActiveNodes::FreeFlaggedNodes()
{
	if (g_flaggedNodes.End() == g_flaggedNodes.Begin())
		return;
	SceneNode **end = g_flaggedNodes.End();
	g_flaggedNodes.Add(*(g_flaggedNodes.End() - 1));
	SceneNode **p = g_flaggedNodes.Begin();
	while (p != end)
	{
		SceneNode *node = *p++;
		node->m_flags &= ~0x301;
		if (node->m_place)
			m_list.Move(node->m_place);
	}
	g_flaggedNodes.Clear();
}

// FUNCTION: FLATOUT 0x004c1980
// name: inferred - goes through the tree of the node places without recursion, then through the places of the visible leaves
void ActiveNodes::FindVisibleNodes(float distanceScale)
{
	struct VisibleBox
	{
		const NodeBox *m_box;
		unsigned int m_planes;
	};
	struct VisibleLeaf
	{
		const NodePlace *m_places;
		unsigned int m_planes;
	};
	VisibleLeaf leaves[512];
	VisibleBox boxes[1024];

	m_list.UpdateBoxes();
	const VisibleLeaf *leaf = leaves;
	VisibleBox *top = boxes;
	top->m_box = m_list.m_boxes;
	top->m_planes = ALL_PLANES;
	top++;
	VisibleLeaf *leavesEnd = leaves;
	do
	{
		VisibleBox *entry = top - 1;
		const NodeBox *box = entry->m_box;
		unsigned int planes = entry->m_planes;
		unsigned int nodes = box->m_nodes;
		if (nodes & 2)
		{
			nodes &= ~3;
			if (nodes)
			{
				unsigned int crossed;
				if (m_frustum.TestBox(box->m_center, box->m_halfSize, planes, crossed))
				{
					leavesEnd->m_places = (const NodePlace *)nodes;
					leavesEnd->m_planes = crossed;
					leavesEnd++;
				}
			}
		}
		else
		{
			unsigned int crossed;
			if (m_frustum.TestBox(box->m_center, box->m_halfSize, planes, crossed))
			{
				const NodeBox *children = (const NodeBox *)(nodes & ~3);
				entry[0].m_box = &children[3];
				entry[0].m_planes = crossed;
				entry[1].m_box = &children[2];
				entry[1].m_planes = crossed;
				entry[2].m_box = &children[1];
				entry[2].m_planes = crossed;
				entry[3].m_box = &children[0];
				entry[3].m_planes = crossed;
				entry += 4;
			}
		}
		top = entry;
	} while (top != boxes);

	while (leaf != leavesEnd)
	{
		const NodePlace *place = leaf->m_places;
		unsigned int planes = leaf->m_planes;
		leaf++;
		do
		{
			unsigned int crossed;
			if (m_frustum.TestSphere(place->m_center, place->m_radius, planes, crossed)
				&& m_frustum.m_planes[0].GetDistance(place->m_center) < distanceScale * place->m_maxDistance)
			{
				VisibleSector *&visible = *g_visibleSectors;
				visible->m_node = place->m_node;
				visible->m_planes = crossed;
				visible++;
			}
			place = place->m_next;
		} while (place);
	}
}

// FUNCTION: FLATOUT 0x004d0880
// name: inferred - makes all boxes. One level has room for four times as many boxes as the one above it, a box is not smaller than six times the margin
void NodeList::Init(const Vector3 &min, const Vector3 &max, float margin)
{
	float sizeX = max.x - min.x;
	float sizeZ = max.z - min.z;
	float smallest = margin * 6.0f;
	float leafX = sizeX;
	float leafZ = sizeZ;
	int numLevels = 1;
	int numBoxes = 1;
	while (leafX >= smallest && leafZ >= smallest)
	{
		leafX *= 0.5f;
		leafZ *= 0.5f;
		int width = 1 << numLevels;
		numBoxes += width * width;
		numLevels++;
	}
	m_numLevels = numLevels;
	m_min = min;
	float sizeY = max.y - min.y;
	m_size.x = leafX;
	m_size.y = sizeY;
	m_size.z = leafZ;
	m_unk3C.x = 1.0f / leafX;
	m_unk3C.y = 1.0f / sizeY;
	m_unk3C.z = 1.0f / leafZ;
	m_boxes = new NodeBox[numBoxes];
	m_unk28 = 1 << (numLevels - 1);
	m_leaves = m_boxes + (numBoxes - m_unk28 * m_unk28);
	m_changed = new unsigned int[(m_unk28 * m_unk28 + 31) / 32];

	Vector3 size(sizeX, sizeY, sizeZ);
	NodeBox *boxes = m_boxes;
	NodeBox *children = m_boxes + 1;
	int width = 1;
	boxes->m_unk4 = 0;
	for (int level = 0; level < numLevels; level++)
	{
		Vector3 halfSize;
		halfSize.x = size.x * 0.5f;
		halfSize.y = size.y * 0.5f;
		halfSize.z = size.z * 0.5f;
		Vector3 center;
		center.y = halfSize.y + min.y;
		center.z = halfSize.z + min.z;
		Vector3 boxSize;
		boxSize.x = halfSize.x + margin;
		boxSize.y = halfSize.y;
		boxSize.z = halfSize.z + margin;
		for (int z = 0; z < width; z++)
		{
			center.x = halfSize.x + min.x;
			for (int x = 0; x < width; x++)
			{
				NodeBox *box = &boxes[((x & ~1) | (z & 1)) << 1 | (x & 1) | (z & ~1) * width];
				box->m_center = center;
				box->m_halfSize = boxSize;
				if (level == numLevels - 1)
				{
					box->m_nodes = 2;
				}
				else
				{
					int childX = x * 2;
					int childZ = z * 2;
					NodeBox *child = &children[((childX & ~1) | (childZ & 1)) << 1 | (childX & 1) | (childZ & ~1) * (width * 2)];
					box->m_nodes = (unsigned int)child;
					child[0].m_unk4 = (int)box;
					child[1].m_unk4 = (int)box;
					child[2].m_unk4 = (int)box;
					child[3].m_unk4 = (int)box;
				}
				center.x += size.x;
			}
			center.z += size.z;
		}
		boxes += width * width;
		children += width * width * 4;
		width *= 2;
		size.x = halfSize.x;
		size.z = halfSize.z;
	}
}

// FUNCTION: FLATOUT 0x004d0e20
// name: inferred - gives a node a place with its center and radius in the world, without a distance the radius takes its place
void NodeList::Add(SceneNode *node, float maxDistance)
{
	NodePlace *place = (NodePlace *)m_pool.Take();
	node->m_place = place;
	place->m_next = NULL;
	place->m_previous = NULL;
	place->m_node = node;
	place->m_index = NO_LEAF;
	if (node->m_unk4 != 6)
	{
		const ObjectNode *object = (const ObjectNode *)node;
		TransformPoint(place->m_center, object->m_center, object->m_worldMatrix);
		place->m_radius = object->m_radius + 0.01f;
	}
	else
	{
		const TrackModel *model = (const TrackModel *)node;
		TransformPoint(place->m_center, model->m_center, *model->m_matrix);
		place->m_radius = model->m_radius + 0.01f;
	}
	if (maxDistance <= 0.0f)
		maxDistance = place->m_radius;
	place->m_maxDistance = maxDistance;
	Insert(place);
}

// EXPANDED: FLATOUT 0x004d0fa0 0x004d1160
// name: inferred - keeps a number between two limits, twice in both functions, the upper limit first
inline int Clamp(int value, int low, int high)
{
	int result = value < high ? value : high;
	return result < low ? low : result;
}

// FUNCTION: FLATOUT 0x004d0fa0
// name: inferred - puts a place into the leaf for its center
void NodeList::Insert(NodePlace *place)
{
	if (place->m_index != NO_LEAF)
		return;
	int x = FloatToInt((place->m_center.x - m_min.x) * m_unk3C.x);
	int z = FloatToInt((place->m_center.z - m_min.z) * m_unk3C.z);
	int last = m_unk28 - 1;
	int column = Clamp(x, 0, last) & 0xFF;
	int row = Clamp(z, 0, last) & 0xFF;
	int index = ((row >> 1) << m_numLevels) | (((column & ~1) | (row & 1)) << 1) | (column & 1);
	NodeBox &leaf = m_leaves[index];
	place->m_index = index;
	place->m_next = (NodePlace *)(leaf.m_nodes & ~3);
	place->m_previous = NULL;
	leaf.m_nodes = (unsigned int)place | 2;
	if (place->m_next)
		place->m_next->m_previous = place;
	m_changed[index >> 5] |= 1 << (index & 31);
	m_hasChanged = 1;
}

// FUNCTION: FLATOUT 0x004d10e0
// name: inferred - takes a place out of its leaf
void NodeList::Remove(NodePlace *place)
{
	unsigned int index = place->m_index;
	if (index == NO_LEAF)
		return;
	SetChanged(index);
	if (!place->m_previous)
	{
		m_leaves[index].m_nodes = (unsigned int)place->m_next | 2;
		if (place->m_next)
			place->m_next->m_previous = NULL;
	}
	else
	{
		place->m_previous->m_next = place->m_next;
		if (place->m_next)
			place->m_next->m_previous = place->m_previous;
	}
	place->m_next = NULL;
	place->m_previous = NULL;
	place->m_index = NO_LEAF;
}

// FUNCTION: FLATOUT 0x004d1160
// name: inferred - takes the new center of the node over and puts the place into the leaf for it
void NodeList::Move(NodePlace *place)
{
	const SceneNode *node = place->m_node;
	if (node->m_unk4 != 6)
	{
		const ObjectNode *object = (const ObjectNode *)node;
		TransformPoint(place->m_center, object->m_center, object->m_worldMatrix);
	}
	else
	{
		const TrackModel *model = (const TrackModel *)node;
		TransformPoint(place->m_center, model->m_center, *model->m_matrix);
	}
	int old = place->m_index;
	if (old == NO_LEAF)
		return;
	m_changed[old >> 5] |= 1 << (old & 31);

	int x = FloatToInt((place->m_center.x - m_min.x) * m_unk3C.x);
	int z = FloatToInt((place->m_center.z - m_min.z) * m_unk3C.z);
	int last = m_unk28 - 1;
	int column = Clamp(x, 0, last) & 0xFF;
	int row = Clamp(z, 0, last) & 0xFF;
	// two leaves in a row and the two behind them have numbers one after the other
	int index = ((row >> 1) << m_numLevels) | (((column & ~1) | (row & 1)) << 1) | (column & 1);
	if (index != old)
	{
		m_changed[index >> 5] |= 1 << (index & 31);
		if (!place->m_previous)
		{
			NodeBox &leaf = m_leaves[old];
			leaf.m_nodes = (unsigned int)place->m_next | 2;
			if (place->m_next)
				place->m_next->m_previous = NULL;
		}
		else
		{
			place->m_previous->m_next = place->m_next;
			if (place->m_next)
				place->m_next->m_previous = place->m_previous;
		}
		place->m_next = NULL;
		place->m_previous = NULL;

		NodeBox &leaf = m_leaves[index];
		place->m_next = (NodePlace *)(leaf.m_nodes & ~3);
		place->m_previous = NULL;
		leaf.m_nodes = (unsigned int)place | 2;
		if (place->m_next)
			place->m_next->m_previous = place;
		place->m_index = index;
	}
	m_hasChanged = 1;
}

// FUNCTION: FLATOUT 0x004d1400
// name: inferred - computes the boxes of the leaves with a bit in m_changed
void NodeList::UpdateBoxes()
{
	if (!m_hasChanged)
		return;
	unsigned int numBytes = (1U << (2 * m_numLevels - 2)) >> 3;
	NodeBox *boxes = m_leaves;
	for (unsigned int i = 0; i < numBytes; boxes += 8, i++)
	{
		unsigned char changed = ((unsigned char *)m_changed)[i];
		NodeBox *box = boxes;
		while (changed)
		{
			NodePlace *place;
			if ((changed & 1) && (place = (NodePlace *)(box->m_nodes & ~3)) != NULL)
			{
				Vector3 boxMin(place->m_center.x, place->m_center.y, place->m_center.z);
				Vector3 boxMax(place->m_center.x, place->m_center.y, place->m_center.z);
				boxMin.x -= place->m_radius;
				boxMin.y -= place->m_radius;
				boxMin.z -= place->m_radius;
				boxMax.x += place->m_radius;
				boxMax.y += place->m_radius;
				boxMax.z += place->m_radius;
				for (place = place->m_next; place; place = place->m_next)
				{
					if (place->m_center.x - place->m_radius < boxMin.x)
						boxMin.x = place->m_center.x - place->m_radius;
					if (place->m_center.x + place->m_radius > boxMax.x)
						boxMax.x = place->m_center.x + place->m_radius;
					if (place->m_center.y - place->m_radius < boxMin.y)
						boxMin.y = place->m_center.y - place->m_radius;
					if (place->m_center.y + place->m_radius > boxMax.y)
						boxMax.y = place->m_center.y + place->m_radius;
					if (place->m_center.z - place->m_radius < boxMin.z)
						boxMin.z = place->m_center.z - place->m_radius;
					if (place->m_center.z + place->m_radius > boxMax.z)
						boxMax.z = place->m_center.z + place->m_radius;
				}
				box->m_halfSize.x = boxMax.x - boxMin.x;
				box->m_halfSize.y = boxMax.y - boxMin.y;
				box->m_halfSize.z = boxMax.z - boxMin.z;
				box->m_halfSize *= 0.5f;
				box->m_center.x = boxMin.x + box->m_halfSize.x;
				box->m_center.y = boxMin.y + box->m_halfSize.y;
				box->m_center.z = boxMin.z + box->m_halfSize.z;
			}
			changed >>= 1;
			box++;
		}
	}
	memset(m_changed, 0, numBytes);
	m_hasChanged = 0;
}
