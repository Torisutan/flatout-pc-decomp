// Damage that the contacts of an update do to a car.
// File name: inferred (0x415c20 is the only function that lowers the health of the parts of a car).
#include "Car.h"
#include "CarLights.h"
#include "CollisionSound.h"
#include "Game.h"
#include "Random.h"
#include "Settings.h"

// FUNCTION: FLATOUT 0x00415c20
// name: inferred - fits the boxes to the dented body and goes through the collected contacts: windows, health of the parts, the driver falls out
void Car::UpdateDamage()
{
	if (m_unk10DC && m_unk378C)
	{
		m_unk10DC = 0;
		Vector3 min;
		Vector3 max;
		m_unk10D8->GetBox(max, min);
		Vector3 low = m_box.m_center - m_box.m_halfSize;
		Vector3 high = m_box.m_center + m_box.m_halfSize;
		int changed = 0;
		if (max.y < high.y)
		{
			high.y = max.y;
			changed = 1;
		}
		if (max.z < high.z)
		{
			high.z = max.z;
			changed = 1;
		}
		if (min.z > low.z)
		{
			low.z = min.z;
			changed = 1;
		}
		if (changed)
		{
			m_box.m_halfSize.x = high.x - low.x;
			m_box.m_halfSize.y = high.y - low.y;
			m_box.m_halfSize.z = high.z - low.z;
			m_box.m_halfSize *= 0.5f;
			m_box.m_center.x = (high.x + low.x) * 0.5f;
			m_box.m_center.y = (high.y + low.y) * 0.5f;
			m_box.m_center.z = (high.z + low.z) * 0.5f;
			{
				Vector3 low = m_boxes[0].m_center - m_boxes[0].m_halfSize;
				Vector3 high = m_boxes[0].m_center + m_boxes[0].m_halfSize;
				if (max.y < high.y)
					high.y = max.y;
				if (max.z < high.z)
					high.z = max.z;
				if (min.z > low.z)
					low.z = min.z;
				m_boxes[0].m_halfSize.x = high.x - low.x;
				m_boxes[0].m_halfSize.y = high.y - low.y;
				m_boxes[0].m_halfSize.z = high.z - low.z;
				m_boxes[0].m_halfSize *= 0.5f;
				m_boxes[0].m_center.x = (high.x + low.x) * 0.5f;
				m_boxes[0].m_center.y = (high.y + low.y) * 0.5f;
				m_boxes[0].m_center.z = (high.z + low.z) * 0.5f;
			}
			{
				Vector3 low = m_boxes[1].m_center - m_boxes[1].m_halfSize;
				Vector3 high = m_boxes[1].m_center + m_boxes[1].m_halfSize;
				if (max.y < high.y)
					high.y = max.y;
				if (max.z < high.z)
					high.z = max.z;
				if (min.z > low.z)
					low.z = min.z;
				m_boxes[1].m_halfSize.x = high.x - low.x;
				m_boxes[1].m_halfSize.y = high.y - low.y;
				m_boxes[1].m_halfSize.z = high.z - low.z;
				m_boxes[1].m_halfSize *= 0.5f;
				m_boxes[1].m_center.x = (high.x + low.x) * 0.5f;
				m_boxes[1].m_center.y = (high.y + low.y) * 0.5f;
				m_boxes[1].m_center.z = (high.z + low.z) * 0.5f;
			}
		}
	}
	Array<Contact> &contacts = m_allContacts;
	if (!m_unk3784 || contacts.m_begin == contacts.m_end)
		return;

	int canFall = 1;
	int anyDirection = 0;
	if (g_game->m_eventType == 1)
	{
		for (Contact *p = contacts.m_begin, *end = contacts.m_end; p != end; p++)
		{
			if (p->m_otherBody && p->m_otherBody->m_shape.m_category & 4)
				p->m_strength = (((Car *)p->m_otherBody->m_object)->m_player->m_unk328 == 1 ? 1.25f : 1.0f) * p->m_unk28 * p->m_strength;
		}
		if (Unk416e40() < 0.75f)
			canFall = 0;
		if (Unk416e40() >= 1.0f)
			anyDirection = 1;
	}
	else if (g_game->m_eventType == 2 || (g_game->m_gameMode == 1 && !g_settings.m_ragdoll))
		canFall = 0;

	if (m_unk10D8 && m_unk10D8->Damage(contacts, m_centerOfMass))
		m_unk10DC = 1;
	int i;
	for (i = 0; i < m_parts.GetCount(); i++)
		m_parts[i]->Unk24(contacts);

	float wheelLimit = m_body.m_mass * 5.0f;
	float wheelScale = 1.0f / (m_body.m_mass * 100.0f);
	float engineLimit = m_body.m_mass * 5.0f;
	float engineScale = 1.0f / (m_body.m_mass * 300.0f);
	float bottomLimit = m_body.m_mass * 5.0f;
	float bottomScale = 1.0f / (m_body.m_mass * 250.0f);
	float bodyLimit = m_body.m_mass * 2.0f;
	float bodyScale = 0.08f / (m_body.m_mass * 50.0f);
	float unk128Scale = 0.08f / (m_body.m_mass * 50.0f);

	int playSound = 1;
	for (i = 0; i < 4; i++)
	{
		if (!m_windows[i].m_isBroken && m_windows[i].m_part && m_windows[i].m_part->m_damaged)
		{
			if (BreakWindow(i, playSound))
				playSound = 0;
		}
	}

	int hasFallen = 0;
	for (Contact *contact = contacts.m_begin; contact != contacts.m_end; contact++)
	{
		if (contact->m_strength > m_hitStrength)
		{
			m_hitStrength = contact->m_strength;
			m_hitNormal = contact->m_normal;
		}
		if (!m_unk37B0)
		{
			if (contact->m_strength > bodyLimit)
			{
				m_unk377C += bodyScale * contact->m_strength;
				if (m_unk377C > 1.0f)
					m_unk377C = 1.0f;
				if ((GetRandom() & 0x7F) < 40)
				{
					float health = m_performance.m_engine.m_unk128 - unk128Scale * contact->m_strength;
					if (health < 0.0f)
						health = 0.0f;
					m_performance.m_engine.m_unk128 = health;
				}
			}
			if (contact->m_strength > wheelLimit)
			{
				for (i = 0; i < 4; i++)
				{
					Vector3 way = contact->m_position - *(const Vector3 *)m_wheels[i].m_matrix.m[3];
					float distance = way.LengthSquared();
					if (distance < 2.25f)
					{
						float factor = 1.0f;
						if (distance > 0.25f)
						{
							float t = (2.25f - distance) * (1.0f / (2.25f - 0.25f));
							factor = (3.0f - (t + t)) * t * t;
						}
						float damage = factor * contact->m_strength * wheelScale;
						float wheelHealth = m_wheels[i].m_unk178 - damage;
						if (wheelHealth < 0.0f)
							wheelHealth = 0.0f;
						m_wheels[i].m_unk178 = wheelHealth;
						if ((GetRandom() & 0x7F) < 64)
						{
							float health = m_wheels[i].m_brakeHealth - damage;
							if (health < 0.0f)
								health = 0.0f;
							m_wheels[i].m_brakeHealth = health;
						}
						if ((GetRandom() & 0x7F) < 40)
						{
							float health = m_wheelSuspension[i].m_health - damage;
							if (health < 0.0f)
								health = 0.0f;
							m_wheelSuspension[i].m_health = health;
						}
					}
				}
			}
			if (contact->m_strength > engineLimit)
			{
				Vector3 place(0.0f, m_unk330.m_center.y - m_unk330.m_halfSize.y + 0.3f, m_unk330.m_center.z + m_unk330.m_halfSize.z - 0.25f);
				Vector3 way = contact->m_position - place;
				float distance = way.LengthSquared();
				if (distance < 3.24f)
				{
					float factor = 1.0f;
					if (distance > 0.25f)
					{
						float t = (3.24f - distance) * (1.0f / (3.24f - 0.25f));
						factor = (3.0f - (t + t)) * t * t;
					}
					float health = m_performance.m_engine.m_health - factor * contact->m_strength * engineScale;
					if (health < 0.0f)
						health = 0.0f;
					m_performance.m_engine.m_health = health;
				}
			}
			if (contact->m_strength > bottomLimit)
			{
				Vector3 way;
				way.y = m_body.m_box.m_center.y - m_body.m_box.m_halfSize.y;
				way.z = 0.0f;
				way.y -= contact->m_position.y;
				if (contact->m_position.z > m_wheels[0].m_matrix.m[3][2])
					way.z = contact->m_position.z - m_wheels[0].m_matrix.m[3][2];
				else if (contact->m_position.z < m_wheels[3].m_matrix.m[3][2])
					way.z = contact->m_position.z - m_wheels[3].m_matrix.m[3][2];
				float distance = way.y * way.y + way.z * way.z;
				if (distance < 0.64f)
				{
					float factor = 1.0f;
					if (distance > 0.04f)
					{
						float t = (0.64f - distance) * (1.0f / (0.64f - 0.04f));
						factor = (3.0f - (t + t)) * t * t;
					}
					float health = m_performance.m_engine.m_unk124 - factor * contact->m_strength * bottomScale;
					if (health < 0.0f)
						health = 0.0f;
					m_performance.m_engine.m_unk124 = health;
				}
			}
		}

		int byCar = 0;
		if (!hasFallen && !m_ragdoll.m_isSimulated && canFall)
		{
			RigidBody *body = contact->m_otherBody;
			if (body && m_unk37A8 != m_unk37BC && body->m_shape.m_category == 4)
			{
				Car *other = (Car *)body->m_object;
				Player *player = other->m_player;
				int index = m_player->m_index - 1;
				byCar = 1;
				if (player->m_unk328 == 1 || player->m_unk328 == 2)
				{
					if (contact->m_unk28 > 1.0f)
					{
						m_unk37A4 = player;
						m_unk37A8 = m_unk37BC;
					}
					float nitro = other->m_body.m_inverseMass * contact->m_strength * contact->m_unk28 * 0.01f;
					if (other->m_hits[index].m_time < m_unk37BC - 500 || (other->m_hits[index].m_time == m_unk37BC && nitro > other->m_hits[index].m_nitro))
					{
						other->m_hits[index].m_nitro = nitro;
						other->m_hits[index].m_time = m_unk37BC;
					}
				}
			}
			if (m_unk37A4 && m_unk37A8 > m_unk37BC + 3000)
				m_unk37A4 = NULL;
			float limit = m_body.m_mass * 15.0f;
			float directLimit = m_body.m_mass;
			float strength = byCar ? contact->m_unk28 * contact->m_strength : contact->m_strength;
			if (strength > limit)
			{
				if (!anyDirection)
					strength = -(strength * contact->m_normal.z);
				if (strength > directLimit)
				{
					hasFallen = 1;
					if (m_unk37A4 && m_unk37A8 < m_unk37BC + 3000)
						m_unk37AC = 1;
					else
						m_unk37AC = 0;
					if (m_recorderState != RECORDER_PLAY)
						Unk414580(strength * m_body.m_inverseMass);
				}
			}
		}
	}

	UpdateDamping(0);
	UpdateDamping(1);
	UpdateDamping(2);
	UpdateDamping(3);
	for (CarLight **p = m_lights.Begin(); p != m_lights.End(); p++)
	{
		CarLight *light = *p;
		if (light->m_isWorking && light->m_point && light->m_point->m_damage > 0.05f)
		{
			light->m_isWorking = 0;
			AddSpecialSound(1, &m_body, -1.0f);
		}
	}
	contacts.Clear();
}
