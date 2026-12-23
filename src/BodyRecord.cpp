// Part of the collision tree of the track that is near a body.
// File name: inferred, see BodyRecord.h.
#include "BodyRecord.h"

int BodyRecord::s_categories;

// FUNCTION: FLATOUT 0x004adb10
// name: inferred - constructor
BodyRecord::BodyRecord()
{
	Clear();
}

// FUNCTION: FLATOUT 0x004adb20
// name: inferred - no nodes and an empty box
void BodyRecord::Clear()
{
	for (int i = 0; i < 4; i++)
		m_nodes[i] = NULL;
	m_box.m_center.x = 0.0f;
	m_box.m_center.y = 0.0f;
	m_box.m_center.z = 0.0f;
	m_box.m_halfSize.x = 0.0f;
	m_box.m_halfSize.y = 0.0f;
	m_box.m_halfSize.z = 0.0f;
}

// FUNCTION: FLATOUT 0x004adcd0
// name: inferred - goes down in the tree until up to four nodes together hold everything in the box
void BodyRecord::FindNodes(const CenterBox &box, const TrackCollision *track, int categories)
{
	m_box.m_center = box.m_center;
	m_box.m_halfSize = box.m_halfSize;
	s_categories = categories;
	const TrackCollisionNode *root = track->m_nodes;
	FixedBox fixed;
	fixed.m_x.m_center = (int)(m_box.m_center.x * track->m_scale.x);
	fixed.m_y.m_center = (int)(m_box.m_center.y * track->m_scale.y);
	fixed.m_z.m_center = (int)(m_box.m_center.z * track->m_scale.z);
	Vector3 halfSize(m_box.m_halfSize.x, m_box.m_halfSize.y, m_box.m_halfSize.z);
	halfSize.x += fabsf(fixed.m_x.m_center * track->m_inverseScale.x - m_box.m_center.x);
	halfSize.y += fabsf(fixed.m_y.m_center * track->m_inverseScale.y - m_box.m_center.y);
	halfSize.z += fabsf(fixed.m_z.m_center * track->m_inverseScale.z - m_box.m_center.z);
	track->GetFixedHalfSize(halfSize, &fixed);
	int depths[4] = { 0, 0, 0, 0 };
	int count = 0;
	m_nodes[0] = FindNode(root->GetChildren()->GetChildren(), fixed, &depths[0]);
	if (m_nodes[0])
		count = 1;
	m_nodes[count] = FindNode(root->GetChildren()->GetChildren() + 1, fixed, &depths[count]);
	if (m_nodes[count])
		count++;
	m_nodes[count] = FindNode((root->GetChildren() + 1)->GetChildren(), fixed, &depths[count]);
	if (m_nodes[count])
		count++;
	m_nodes[count] = FindNode((root->GetChildren() + 1)->GetChildren() + 1, fixed, &depths[count]);
	if (m_nodes[count])
		count++;
	for (int i = count; i < 4; i++)
		m_nodes[i] = NULL;
	switch (count)
	{
		case 3:
		{
			int index = -1;
			int lowest = 999;
			if (!(m_nodes[0]->m_flags & TrackCollisionNode::LEAF))
			{
				lowest = depths[0];
				index = 0;
			}
			if (depths[1] < lowest && !(m_nodes[1]->m_flags & TrackCollisionNode::LEAF))
			{
				lowest = depths[1];
				index = 1;
			}
			if (depths[2] < lowest && !(m_nodes[2]->m_flags & TrackCollisionNode::LEAF))
			{
				lowest = depths[2];
				index = 2;
			}
			if (index != -1)
			{
				const TrackCollisionNode *node = m_nodes[index];
				depths[index] = lowest + 1;
				depths[3] = lowest + 1;
				m_nodes[index] = FindNode(node->GetChildren(), fixed, &depths[index]);
				m_nodes[3] = FindNode(node->GetChildren() + 1, fixed, &depths[3]);
			}
			break;
		}
		case 2:
		{
			const TrackCollisionNode *node = m_nodes[0];
			if (!(node->m_flags & TrackCollisionNode::LEAF))
			{
				depths[2] = depths[0];
				m_nodes[0] = FindNode(node->GetChildren(), fixed, &depths[0]);
				m_nodes[2] = FindNode(node->GetChildren() + 1, fixed, &depths[2]);
			}
			node = m_nodes[1];
			if (!(node->m_flags & TrackCollisionNode::LEAF))
			{
				depths[3] = depths[1];
				m_nodes[1] = FindNode(node->GetChildren(), fixed, &depths[1]);
				m_nodes[3] = FindNode(node->GetChildren() + 1, fixed, &depths[3]);
			}
			break;
		}
		case 1:
		{
			const TrackCollisionNode *node = m_nodes[0];
			if (!(node->m_flags & TrackCollisionNode::LEAF))
			{
				const TrackCollisionNode *first = node->GetChildren();
				const TrackCollisionNode *second = node->GetChildren() + 1;
				int depth = depths[0];
				if (first->m_flags & TrackCollisionNode::LEAF)
				{
					m_nodes[0] = first;
					depths[0] = depth + 1;
					count = 1;
				}
				else
				{
					depths[0] = depth + 2;
					depths[1] = depth + 2;
					m_nodes[0] = FindNode(first->GetChildren(), fixed, &depths[0]);
					m_nodes[1] = FindNode(first->GetChildren() + 1, fixed, &depths[1]);
					count = 2;
				}
				if (second->m_flags & TrackCollisionNode::LEAF)
				{
					m_nodes[count] = second;
					depths[count] = depth + 1;
				}
				else
				{
					depths[count] = depth + 2;
					depths[count + 1] = depth + 2;
					m_nodes[count] = FindNode(second->GetChildren(), fixed, &depths[count]);
					m_nodes[count + 1] = FindNode(second->GetChildren() + 1, fixed, &depths[count + 1]);
				}
			}
			break;
		}
	}
}

// FUNCTION: FLATOUT 0x004ae0d0
// name: inferred - goes down as long as only one of the two smaller boxes is near, NULL when there is nothing in the box
const TrackCollisionNode *BodyRecord::FindNode(const TrackCollisionNode *node, const FixedBox &box, int *depth)
{
	int count = 0;
	if ((node->m_flags & s_categories) && (node->Test(box) & 0x80000000))
	{
		while (!(node->m_flags & TrackCollisionNode::LEAF))
		{
			const TrackCollisionNode *first = node->GetChildren();
			const TrackCollisionNode *second = first + 1;
			if ((first->m_flags & s_categories) && (first->Test(box) & 0x80000000))
			{
				if ((second->m_flags & s_categories) && (second->Test(box) & 0x80000000))
				{
					const TrackCollisionNode *children;
					if (!(first->m_flags & TrackCollisionNode::LEAF)
						&& (children = first->GetChildren(), !(children[0].Test(box) & 0x80000000) && !(children[1].Test(box) & 0x80000000)))
						node = second;
					else
					{
						if (second->m_flags & TrackCollisionNode::LEAF)
							break;
						children = second->GetChildren();
						if ((children[0].Test(box) & 0x80000000) || (children[1].Test(box) & 0x80000000))
							break;
						node = first;
					}
				}
				else
					node = first;
			}
			else if ((second->m_flags & s_categories) && (second->Test(box) & 0x80000000))
				node = second;
			else
			{
				count = *depth - 1;
				node = NULL;
				break;
			}
			count++;
		}
	}
	else
		node = NULL;
	*depth += count;
	return node;
}
