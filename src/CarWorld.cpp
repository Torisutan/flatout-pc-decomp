// Putting the car with all its parts into the world and taking it out.
// File name: inferred (0x42d760 and 0x42db60 do nothing else).
#include "Car.h"
#include "CarLights.h"

PointerList<CarNodes *> g_carNodes(16);

// FUNCTION: FLATOUT 0x0042d760
// name: inferred - see 0x42c400
void Car::AddToWorld(PhysicsWorld *world, ActiveNodes *nodes)
{
	m_world = world;
	world->Add(&m_body);
	m_body.SetFlags(0x2100);
	if (m_unkE50)
	{
		nodes->m_list.Add(m_unkE50, -1.0f);
		m_unkE50->m_state = &m_state;
	}
	if (m_unkE54)
	{
		nodes->m_list.Add(m_unkE54, -1.0f);
		m_unkE54->m_state = &m_state;
	}
	m_engine.ShowCurrent();
	m_unk1098.ShowCurrent();
	m_unk1074.ShowCurrent();
	int i;
	for (i = 0; i < 4; i++)
		m_tires[i].ShowCurrent();
	for (unsigned int j = 0; j < m_unk1104.GetCount(); j++)
	{
		ObjectNode *node = m_unk1104[j];
		nodes->m_list.Add(node, -1.0f);
		node->m_state = &m_state;
	}
	for (i = 0; i < m_parts.GetCount(); i++)
		m_parts[i]->Show(&m_state);
	for (i = 0; i < 2; i++)
	{
		if (m_unk27CC[i])
			nodes->m_list.Add(m_unk27CC[i], -1.0f);
	}
	for (i = 0; i < m_lights.GetCount(); i++)
	{
		for (int j = 0; j < m_lights[i]->m_numLamps; j++)
			g_lamps.Add(m_lights[i]->m_lamps[j]);
	}
	if (m_nodes)
		g_carNodes.Add(m_nodes);
	if (m_driverNodes)
		g_carNodes.Add(m_driverNodes);
	if (m_unk1D34)
		g_particleRenderer.Add(m_unk1D34);
	if (m_unk1D38)
		g_particleRenderer.Add(m_unk1D38);
	if (m_debris)
		g_particleRenderer.Add(m_debris);
	g_particleRenderer.Add(&m_dirt);
	g_particleRenderer.Add(&m_exhaustSmoke);
}

// FUNCTION: FLATOUT 0x0042db60
// name: inferred - see 0x42c400
void Car::RemoveFromWorld(ActiveNodes *nodes, PhysicsWorld *world)
{
	m_ragdoll.SetSimulated(0);
	world->Remove(&m_body);
	if (m_unkE50)
		nodes->Remove(m_unkE50);
	if (m_unkE54)
		nodes->Remove(m_unkE54);
	m_engine.HideCurrent();
	m_unk1098.HideCurrent();
	m_unk1074.HideCurrent();
	int i;
	NodeSwitch *tire = m_tires;
	for (i = 0; i < 4; i++, tire++)
		tire->HideCurrent();
	for (unsigned int j = 0; j < m_unk1104.GetCount(); j++)
		nodes->Remove(m_unk1104[j]);
	DynamicObject **parts = m_parts.Begin();
	DynamicObject **partsEnd = m_parts.End();
	for (i = 0; i < partsEnd - parts; i++)
		parts[i]->Hide();
	for (i = 0; i < 2; i++)
	{
		if (m_unk27CC[i])
			nodes->Remove(m_unk27CC[i]);
	}
	for (i = 0; i < m_lights.GetCount(); i++)
	{
		int numLamps = m_lights[i]->m_numLamps;
		for (int j = 0; j < numLamps; j++)
			RemoveLamp(m_lights[i]->m_lamps[j]);
	}
	if (m_nodes)
		RemoveCarNodes(m_nodes);
	if (m_driverNodes)
		RemoveCarNodes(m_driverNodes);
	if (m_unk1D34)
		g_particleRenderer.Remove(m_unk1D34);
	if (m_unk1D38)
		g_particleRenderer.Remove(m_unk1D38);
	if (m_debris)
		g_particleRenderer.Remove(m_debris);
	g_particleRenderer.Remove(&m_dirt);
	g_particleRenderer.Remove(&m_exhaustSmoke);
}
