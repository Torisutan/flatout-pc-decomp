// File name: inferred, see NodeSwitch.h.
#include "NodeSwitch.h"

// FUNCTION: FLATOUT 0x00426d60
// name: inferred - takes the shown node out of the scene and puts another one in
void NodeSwitch::Show(int index)
{
	if (m_shown == index || index == -1)
		return;
	if (m_shown != -1)
	{
		if (m_nodes[m_shown])
			g_scene->m_nodes.Remove(m_nodes[m_shown]);
		m_shown = -1;
	}
	if (m_nodes[index])
	{
		g_scene->m_nodes.m_list.Add(m_nodes[index], -1.0f);
		m_shown = index;
	}
}

// FUNCTION: FLATOUT 0x00426db0
// name: inferred - hangs the current node below another one
void NodeSwitch::SetParent(ObjectNode *parent)
{
	if (m_current != -1 && parent)
	{
		ObjectNode *node = m_nodes[m_current];
		if (node)
			node->SetParent(parent);
	}
}
