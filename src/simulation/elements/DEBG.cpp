#include "simulation/ElementCommon.h"

#include "simulation/circuits/circuits.h"
#include "simulation/circuits/framework.h"
#include "simulation/circuits/resistance.h"
#include "simulation/magnetics/magnetics.h"

#include <unordered_map>
#include <iostream>

static int update(UPDATE_FUNC_ARGS);
static int graphics(GRAPHICS_FUNC_ARGS);
static void changeType(ELEMENT_CHANGETYPE_FUNC_ARGS);

namespace DEBG_DATA {
	const int MAX_CIRCUIT_DATA = 300;

	class DebugData {
	public:
		std::vector<float> prev_voltages; // Should be a list but fuck this
		std::vector<float> prev_currents;
		DebugData() {}
	};

	std::unordered_map<int, DebugData> data = {};
};

void Element::Element_DEBG() {
	Identifier = "DEFAULT_PT_DEBG";
	Name = "DEBG";
	Colour = PIXPACK(0xFF0000);
	MenuVisible = 1;
	MenuSection = SC_CRACKER2;
	Enabled = 1;

	Advection = 0.0f;
	AirDrag = 0.00f * CFDS;
	AirLoss = 0.90f;
	Loss = 0.00f;
	Collision = 0.0f;
	Gravity = 0.0f;
	Diffusion = 0.00f;
	HotAir = 0.000f	* CFDS;
	Falldown = 0;

	Flammable = 0;
	Explosive = 0;
	Meltable = 0;
	Hardness = 0;

	Weight = 100;

	HeatConduct = 0;
	Description = "Debugger (for mod testing lol). Set tmp to change debugging mode.";

	Properties = TYPE_SOLID | PROP_INDESTRUCTIBLE;

	LowPressure = IPL;
	LowPressureTransition = NT;
	HighPressure = IPH;
	HighPressureTransition = NT;
	LowTemperature = ITL;
	LowTemperatureTransition = NT;
	HighTemperature = ITH;
	HighTemperatureTransition = NT;

	Update = &update;
	Graphics = &graphics;
	ChangeType = &changeType;
}

static void changeType(ELEMENT_CHANGETYPE_FUNC_ARGS) {
	DEBG_DATA::data.erase(i);
}

static int update(UPDATE_FUNC_ARGS) {
	/**
	 * Debug types:
	 * 1 - Get faraday wall ID
	 * 2 - List circuits
	 * 3 - Graph voltage and current
	 * 4 - Instantly crash with float point exception
	 */
	if (parts[i].tmp == 3) {
		for (int rx = -1; rx <= 1; rx++)
		for (int ry = -1; ry <= 1; ry++)
			if (BOUNDS_CHECK && (rx || ry)) {
				int r = sim->photons[y + ry][x + rx];
				if (!r || TYP(r) != PT_RSPK) continue;
				auto p = parts[ID(r)];

				DEBG_DATA::data[i].prev_voltages.push_back(p.tmp3);
				DEBG_DATA::data[i].prev_currents.push_back(p.tmp4);

				if (DEBG_DATA::data[i].prev_voltages.size() > DEBG_DATA::MAX_CIRCUIT_DATA) {
					DEBG_DATA::data[i].prev_voltages.erase(DEBG_DATA::data[i].prev_voltages.begin());
					DEBG_DATA::data[i].prev_currents.erase(DEBG_DATA::data[i].prev_currents.begin());
				}
				break;
			}
	}
	else if (parts[i].tmp == 4) {
		parts[i].tmp2 = 5 % (x - x);
	}

	return 0;
}

const std::vector<float> *Element_DEBG_get_voltages(int i) {
	auto it = DEBG_DATA::data.find(i);
	return it != DEBG_DATA::data.end() ? &it->second.prev_voltages : nullptr;
}

const std::vector<float> *Element_DEBG_get_currents(int i) {
	auto it = DEBG_DATA::data.find(i);
	return it != DEBG_DATA::data.end() ? &it->second.prev_currents : nullptr;
}

static int graphics(GRAPHICS_FUNC_ARGS) {
	// Debug overlays are rendered in Renderer::draw_other().
	(void)gfctx;
	return 0;
}
