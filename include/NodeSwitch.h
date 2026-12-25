// Choice of one node out of four.
// File name: inferred (0x426d60 shows one node and hides the one before).
#ifndef NODESWITCH_H
#define NODESWITCH_H

#include "DynamicObject.h"

// name: inferred - 0x42d760 has three of them one after the other, 0x24 bytes each
class NodeSwitch
{
public:
	// name: inferred - expanded five times in 0x41c1d0
	NodeSwitch()
	{
		m_current = -1;
		m_shown = -1;
		m_nodes[0] = NULL;
		m_nodes[1] = NULL;
		m_nodes[2] = NULL;
		m_nodes[3] = NULL;
	}
	void Show(int index);					// 0x00426d60
	void SetParent(Dummy *parent);		// 0x00426db0

	// name: inferred - the next two are expanded in 0x42e850, 0x42e9a0 and 0x42eaf0
	void DetachCurrent()
	{
		if (m_current != -1)
		{
			ObjectNode *node = m_nodes[m_current];
			if (node)
			{
				node->Detach();
				node->m_flags &= ~2;
			}
		}
	}
	ObjectNode *GetCurrent() const { return m_current == -1 ? NULL : m_nodes[m_current]; }	// expanded in 0x42e490
	void ShowCurrent() { Show(m_current); }	// expanded in 0x42d760
	void Hide(int index)	// expanded in 0x42e850 and 0x42eaf0
	{
		if (index != -1)
		{
			if (m_nodes[index])
				g_scene->m_nodes.Remove(m_nodes[index]);
			m_shown = -1;
		}
	}

	Vector3 m_position;			// +0x00, in the car, 0x423d30 puts the tyres there
	int m_current;				// +0x0C, -1 for none
	int m_shown;				// +0x10, -1 for none
	ObjectNode *m_nodes[4];		// +0x14
};

#endif
