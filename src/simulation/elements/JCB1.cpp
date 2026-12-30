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

const std::pair<String, int> &Element_JCB1_get_quote(int tmp) {
	return quotes[std::size_t(tmp) % quotes.size()];
}

void Element_JCB1_collect_pixels(const Particle *cpart, void (*emit)(void *ctx, int x, int y, int r, int g, int b, int a), void *ctx) {
	int cx = int(cpart->x);
	int cy = int(cpart->y);
	emit(ctx, cx + -2, cy + -6, 50, 91, 111, 255);
	emit(ctx, cx + -1, cy + -6, 23, 79, 112, 255);
	emit(ctx, cx + 0, cy + -6, 3, 57, 95, 255);
	emit(ctx, cx + 1, cy + -6, 8, 74, 109, 255);
	emit(ctx, cx + 2, cy + -6, 54, 76, 89, 255);
	emit(ctx, cx + -2, cy + -5, 7, 70, 114, 255);
	emit(ctx, cx + -1, cy + -5, 9, 127, 214, 255);
	emit(ctx, cx + 0, cy + -5, 4, 136, 218, 255);
	emit(ctx, cx + 1, cy + -5, 1, 115, 186, 255);
	emit(ctx, cx + 2, cy + -5, 21, 94, 126, 255);
	emit(ctx, cx + -2, cy + -4, 14, 131, 211, 255);
	emit(ctx, cx + -1, cy + -4, 2, 140, 228, 255);
	emit(ctx, cx + 0, cy + -4, 5, 134, 218, 255);
	emit(ctx, cx + 1, cy + -4, 18, 155, 235, 255);
	emit(ctx, cx + 2, cy + -4, 1, 57, 104, 255);
	emit(ctx, cx + -2, cy + -3, 11, 83, 133, 255);
	emit(ctx, cx + -1, cy + -3, 3, 183, 244, 255);
	emit(ctx, cx + 0, cy + -3, 4, 194, 246, 255);
	emit(ctx, cx + 1, cy + -3, 10, 185, 252, 255);
	emit(ctx, cx + 2, cy + -3, 14, 97, 139, 255);
	emit(ctx, cx + -2, cy + -2, 9, 72, 103, 255);
	emit(ctx, cx + -1, cy + -2, 8, 85, 131, 255);
	emit(ctx, cx + 0, cy + -2, 5, 86, 142, 255);
	emit(ctx, cx + 1, cy + -2, 13, 94, 147, 255);
	emit(ctx, cx + 2, cy + -2, 18, 48, 72, 255);
	emit(ctx, cx + 0, cy + -1, 3, 126, 187, 255);
	emit(ctx, cx + -1, cy + 0, 3, 126, 187, 255);
	emit(ctx, cx + 1, cy + 0, 3, 126, 187, 255);
	emit(ctx, cx + -1, cy + 1, 3, 126, 187, 255);
	emit(ctx, cx + 1, cy + 1, 3, 126, 187, 255);
	emit(ctx, cx + -1, cy + 2, 3, 126, 187, 255);
	emit(ctx, cx + 2, cy + 2, 3, 126, 187, 255);
	emit(ctx, cx + -1, cy + 3, 3, 126, 187, 255);
	emit(ctx, cx + 2, cy + 3, 3, 126, 187, 255);
	emit(ctx, cx + -2, cy + 4, 3, 126, 187, 255);
	emit(ctx, cx + 2, cy + 4, 3, 126, 187, 255);
	emit(ctx, cx + -2, cy + 5, 3, 126, 187, 255);
	emit(ctx, cx + 2, cy + 5, 3, 126, 187, 255);
	emit(ctx, cx + -2, cy + 6, 3, 126, 187, 255);
	emit(ctx, cx + 1, cy + 6, 3, 126, 187, 255);
}

static int graphics(GRAPHICS_FUNC_ARGS) {
	// Quote text and sprite are rendered in Renderer::draw_other().
	*colr = *colg = *colb = *cola = 0;
	return 0;
}
