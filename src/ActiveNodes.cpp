// File name: inferred (functions of the class with vtable 0x66464c).
#include "DynamicObject.h"

// FUNCTION: FLATOUT 0x004c0e50
// name: inferred - destructor
ActiveNodes::~ActiveNodes()
{
	free(m_unk168);
	free(m_visibleSectors);
	free(m_unk158);
	free(m_groups);
	free(m_tree);
	delete[] m_treeBoxes;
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
	Entry *top = stack;
	Leaf *leaf = leaves;
	Leaf *end = leaves;
	top->m_group = m_groups;
	top->m_planes = 0x3F;
	top++;
	do
	{
		top--;
		SectorGroup *group = top->m_group;
		unsigned int planes = top->m_planes;
		unsigned int crossed = 0;
		bool inside = true;
		int i = 0;
		for (unsigned int plane = 1; plane <= planes; plane += plane, i++)
		{
			if (planes & plane)
			{
				float radius = m_frustum.m_absolutePlanes[i].m_normal.Dot(group->m_halfSize);
				float distance = m_frustum.m_planes[i].GetDistance(group->m_center);
				if (distance < -radius)
				{
					inside = false;
					break;
				}
				if (distance <= radius)
					crossed |= plane;
			}
		}
		if (inside)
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
				top[0].m_group = &group->m_groups[1];
				top[0].m_planes = crossed;
				top[1].m_group = &group->m_groups[0];
				top[1].m_planes = crossed;
				top += 2;
			}
		}
	} while (top != stack);

	VisibleSector *&visible = *g_visibleSectors;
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
				unsigned int crossed = 0;
				bool inside = true;
				int i = 0;
				for (unsigned int plane = 1; plane <= planes; plane += plane, i++)
				{
					if (planes & plane)
					{
						float radius = m_frustum.m_absolutePlanes[i].m_normal.Dot(box->m_halfSize);
						float distance = m_frustum.m_planes[i].GetDistance(box->m_center);
						if (distance < -radius)
						{
							inside = false;
							break;
						}
						if (distance <= radius)
							crossed |= plane;
					}
				}
				if (inside)
				{
					visible->m_sector = box->m_sector;
					visible->m_planes = crossed;
					visible++;
				}
			}
			box++;
		} while (--count);
	}
}

// FUNCTION: FLATOUT 0x004c15a0
// name: inferred - goes down the tree and adds the visible sectors to the list
void ActiveNodes::FindVisible(const Vector3 &min, const Vector3 &max, int index, unsigned int planes)
{
	const TreeNode *tree = m_tree;
	unsigned int bits = tree[index - 1].m_bits;
	int axis = bits & 3;
	unsigned int crossed;
	if (axis == 3)
	{
		SectorBox *box = (SectorBox *)((char *)m_treeBoxes + (bits & ~3));
		if (!IsSectorOn(box->m_index))
			return;
		crossed = 0;
		int i = 0;
		for (unsigned int plane = 1; plane <= planes; plane += plane, i++)
		{
			if (planes & plane)
			{
				float radius = m_frustum.m_absolutePlanes[i].m_normal.Dot(box->m_halfSize);
				float distance = m_frustum.m_planes[i].GetDistance(box->m_center);
				if (distance < -radius)
					return;
				if (distance <= radius)
					crossed |= plane;
			}
		}
		Sector *sector = box->m_sector;
		float distance = m_frustum.m_planes[0].GetDistance(box->m_center);
		float radius = m_frustum.m_absolutePlanes[0].m_normal.Dot(box->m_halfSize);
		VisibleSector *&visible = *g_visibleSectors;
		visible->m_sector = sector;
		visible->m_planes = crossed;
		visible++;
		sector->m_distance = distance + radius;
		return;
	}

	{
		Vector3 halfSize = max - min;
		halfSize *= 0.5f;
		Vector3 center = min + halfSize;
		crossed = 0;
		int i = 0;
		for (unsigned int plane = 1; plane <= planes; plane += plane, i++)
		{
			if (planes & plane)
			{
				float radius = m_frustum.m_absolutePlanes[i].m_normal.Dot(halfSize);
				float distance = m_frustum.m_planes[i].GetDistance(center);
				if (distance < -radius)
					return;
				if (distance <= radius)
					crossed |= plane;
			}
		}
	}

	// the two halves overlap a little
	Vector3 lowMax;
	Vector3 highMin;
	switch (axis)
	{
	case 0:
		lowMax.x = tree[index - 1].m_cut + 1.0f;
		highMin.x = tree[index - 1].m_cut - 1.0f;
		lowMax.y = max.y;
		highMin.y = min.y;
		lowMax.z = max.z;
		highMin.z = min.z;
		break;
	case 1:
		lowMax.y = tree[index - 1].m_cut + 1.0f;
		highMin.y = tree[index - 1].m_cut;
		lowMax.x = max.x;
		highMin.x = min.x;
		lowMax.z = max.z;
		highMin.z = min.z;
		break;
	default:
		lowMax.z = tree[index - 1].m_cut + 1.0f;
		highMin.z = tree[index - 1].m_cut - 1.0f;
		lowMax.x = max.x;
		highMin.x = min.x;
		lowMax.y = max.y;
		highMin.y = min.y;
		break;
	}
	FindVisible(min, lowMax, index * 2, crossed);
	FindVisible(highMin, max, index * 2 + 1, crossed);
}

// FUNCTION: FLATOUT 0x004c1880
// name: inferred - gives the places of all nodes with flag 1 back and empties their list
void ActiveNodes::FreeFlaggedNodes()
{
	if (g_flaggedNodes.End() == g_flaggedNodes.Begin())
		return;
	ObjectNode **end = g_flaggedNodes.End();
	g_flaggedNodes.Add(end[-1]);
	ObjectNode **p = g_flaggedNodes.Begin();
	while (p != end)
	{
		ObjectNode *node = *p++;
		node->m_flags &= ~0x301;
		if (node->m_place)
			m_list.Unk4d1160(node->m_place);
	}
	g_flaggedNodes.Clear();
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
				Vector3 min(place->m_center.x, place->m_center.y, place->m_center.z);
				Vector3 max(place->m_center.x, place->m_center.y, place->m_center.z);
				min.x -= place->m_radius;
				min.y -= place->m_radius;
				min.z -= place->m_radius;
				max.x += place->m_radius;
				max.y += place->m_radius;
				max.z += place->m_radius;
				for (place = place->m_next; place; place = place->m_next)
				{
					if (place->m_center.x - place->m_radius < min.x)
						min.x = place->m_center.x - place->m_radius;
					if (place->m_center.x + place->m_radius > max.x)
						max.x = place->m_center.x + place->m_radius;
					if (place->m_center.y - place->m_radius < min.y)
						min.y = place->m_center.y - place->m_radius;
					if (place->m_center.y + place->m_radius > max.y)
						max.y = place->m_center.y + place->m_radius;
					if (place->m_center.z - place->m_radius < min.z)
						min.z = place->m_center.z - place->m_radius;
					if (place->m_center.z + place->m_radius > max.z)
						max.z = place->m_center.z + place->m_radius;
				}
				box->m_halfSize.x = max.x - min.x;
				box->m_halfSize.y = max.y - min.y;
				box->m_halfSize.z = max.z - min.z;
				box->m_halfSize *= 0.5f;
				box->m_center.x = min.x + box->m_halfSize.x;
				box->m_center.y = min.y + box->m_halfSize.y;
				box->m_center.z = min.z + box->m_halfSize.z;
			}
			changed >>= 1;
			box++;
		}
	}
	memset(m_changed, 0, numBytes);
	m_hasChanged = 0;
}
