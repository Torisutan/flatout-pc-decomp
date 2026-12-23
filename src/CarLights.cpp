// File name: inferred, see CarLights.h.
#include "Car.h"
#include "CarLights.h"
#include "RenderDevice.h"

// FUNCTION: FLATOUT 0x004235b0
// name: inferred - sets textures, shaders and brightness of all lights from the brake and the gear
void Car::UpdateLights()
{
	float brakeBrightness = m_brake > 0.5f ? 1.0f : 0.0f;
	float reverseBrightness = m_performance.m_gearbox.m_gear == -1 ? 1.0f : 0.0f;
	bool isBraking = m_brake > 0.5f;
	bool isReversing = m_performance.m_gearbox.m_gear == -1;
	Shader *litShader = g_renderDevice->GetShader(10);
	Shader *shader = g_renderDevice->GetShader(14);
	CarLight **i = m_lights.m_begin;
	CarLight **end = m_lights.m_end;
	for (; i != end; i++)
	{
		CarLight *light = *i;
		if (light->m_isWorking && m_flags & 0x40)
		{
			light->m_material->m_shader = litShader;
			light->m_material->m_texture = light->m_texture;
			bool isLit = false;
			for (int j = 0; j < light->m_numLamps; j++)
			{
				switch (light->m_types[j])
				{
				case LAMP_ALWAYS:
					light->m_lamps[j]->m_brightness = 1.0f;
					break;
				case LAMP_BRAKE:
					light->m_lamps[j]->m_brightness = brakeBrightness;
					isLit = isBraking;
					break;
				case LAMP_REVERSE:
					light->m_lamps[j]->m_brightness = reverseBrightness;
					isLit = isReversing;
					break;
				}
			}
			if (isLit)
				light->m_material->m_unk8 = m_litTexture;
			else
				light->m_material->m_unk8 = m_lightTexture;
		}
		else
		{
			light->m_material->m_texture = light->m_isWorking ? light->m_texture : light->m_brokenTexture;
			light->m_material->m_unk8 = 0;
			light->m_material->m_shader = shader;
			for (int j = 0; j < light->m_numLamps; j++)
				light->m_lamps[j]->m_brightness = 0.0f;
		}
	}
}
