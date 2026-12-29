#include "simulation/ElementCommon.h"

#include "simulation/FixedUtils.h"

static int update(UPDATE_FUNC_ARGS);
static int graphics(GRAPHICS_FUNC_ARGS);
void Element_CLST_create(ELEMENT_CREATE_FUNC_ARGS);

void Element_SPDR_intersect_line(Simulation *sim, int sx, int sy, float vx, float vy, int &x, int &y, int type=1, int type2=0);

std::vector<std::pair<String, int> > quotes({
	std::make_pair(String("No stealing saves"), 0xFFFFFF),
	std::make_pair(String("CGI Detected!"), 0xFFFFFF),
	std::make_pair(String("No vote farming!"), 0xFFFFFF),
	std::make_pair(String("Your salvation is at hand!"), 0xFFFFFF),
	std::make_pair(String("No spamming!"), 0xFFFFFF),
	std::make_pair(String("BANHAMMER!"), 0xFF0000),
	std::make_pair(String("Thread locked!"), 0xFF0000),
	std::make_pair(String("Download my mod!"), 0xFFFFFF),
	std::make_pair(String("I'm playing games, so I'm busy"), 0x7F7F7F)
});

void Element::Element_JCB1() {
	Identifier = "DEFAULT_PT_JCB1";
	Name = "JCB1";
	Colour = PIXPACK(0x094867);
	MenuVisible = 1;
	MenuSection = SC_CRACKER2;
	Enabled = 1;

	Advection = 0.0f;
	AirDrag = 0.00f * CFDS;
	AirLoss = 1.00f;
	Loss = 1.00f;
	Collision = -.99f;
	Gravity = 0.0f;
	Diffusion = 0.00f;
	HotAir = 0.000f	* CFDS;
	Falldown = 0;

	Flammable = 0;
	Explosive = 0;
	Meltable = 0;
	Hardness = 0;

	Weight = -1;

	HeatConduct = 61;
	Description = "Jacob1. Attacks FIGH.";

	Properties = TYPE_ENERGY | PROP_NOCTYPEDRAW;

	LowPressure = IPL;
	LowPressureTransition = NT;
	HighPressure = IPH;
	HighPressureTransition = NT;
	LowTemperature = ITL;
	LowTemperatureTransition = NT;
	HighTemperature = ITH;
	HighTemperatureTransition = NT;

	FixedMultiplier = 100000000; // 8

	DefaultProperties.life = 75;

	Create = &Element_CLST_create;
	Update = &update;
	Graphics = &graphics;
}

static int update(UPDATE_FUNC_ARGS) {
	/**
	 * Properties
	 * tmp     - Quote to display
	 * tmp3 - Laser 1 angle
	 * tmp4 - Laser 2 angle
	 */

	// Update quote
	parts[i].tmp = parts[i].tmp % quotes.size();
	if (sim->timer % 60 * 35 == 0)
		parts[i].tmp++;

	// Targetting
	int xdiff, ydiff, tx, ty;
	float angle1 = FROM_FIXED(parts[i].tmp3, SimulationData::CRef().elements[PT_JCB1].FixedMultiplier);
	float angle2 = FROM_FIXED(parts[i].tmp4, SimulationData::CRef().elements[PT_JCB1].FixedMultiplier);
	int count = 0;
	bool aggressive = false;
	for (unsigned int j = 0; j < MAX_FIGHTERS; ++j) {
		if (!sim->fighters[j].spwn)
			continue;
		xdiff = parts[sim->fighters[j].stkmID].x - parts[i].x;
		ydiff = parts[sim->fighters[j].stkmID].y - parts[i].y;
		aggressive = true;
		
		if (count == 0) { // Laser 1
			// Ease angle1 towards the FIGH
			angle1 += (atan2(ydiff, xdiff) - angle1) / 20.0f;
			Element_SPDR_intersect_line(sim, x, y, cos(angle1), sin(angle1), tx, ty, 9);
			sim->CreateLine(x, y, tx, ty, PT_LASR);
		}
		else if (count == 0 || count == 1) { // Laser 2
			// Ease angle2 towards the FIGH
			angle2 += (atan2(ydiff, xdiff) - angle2) / 20.0f;
			Element_SPDR_intersect_line(sim, x, y, cos(angle2), sin(angle2), tx, ty, 9);
			sim->CreateLine(x, y, tx, ty, PT_LASR);
		}
		if (sim->rng.chance(1, 50)) { // Guided missile
			int ni = sim->create_part(-1, x, y + (sim->rng.chance(1, 2) ? -2 : 2), PT_MSSL);
			if (ni > -1) {
				parts[ni].tmp3 = (int)(parts[sim->fighters[j].stkmID].x + 0.5f);
				parts[ni].tmp4 = (int)(parts[sim->fighters[j].stkmID].y + 0.5f);
				parts[ni].life = 0;
			}
		}

		++count;
	}
	parts[i].tmp3 = TO_FIXED(angle1, SimulationData::CRef().elements[PT_JCB1].FixedMultiplier);
	parts[i].tmp4 = TO_FIXED(angle2, SimulationData::CRef().elements[PT_JCB1].FixedMultiplier);

	if (!aggressive) {
		// Project force field
		int px = -1, py = -1, x1, y1;
		for (float angle = 0; angle < 2 * 3.1415f; angle += 0.01f) {
			x1 = x + 12 * cos(angle);
			y1 = y + 12 * sin(angle);
			if (x1 == px && y1 == py) // Avoid redrawing same spot
				continue;
			sim->create_part(-1, x1, y1, PT_FFLD);
			px = x1, py = y1;
		}
	}

	return 0;
}

static int graphics(GRAPHICS_FUNC_ARGS) {
	// TODO: drawtext/addpixel unavailable via const RendererSettings* in GraphicsFuncContext
	*colr = *colg = *colb = *cola = 0;
	return 0;
}
