#include "simulation/ToolCommon.h"
#include "simulation/Air.h"

static int perform(SimTool *tool, Simulation * sim, Particle * cpart, int x, int y, int brushX, int brushY, float strength);

void SimTool::Tool_NORM() {
	Identifier = "DEFAULT_TOOL_NORM";
	Name = "NORM";
	Colour = 0x1aa336_rgb;
	Description = "Normalizes local temperature and pressure.";
	Perform = &perform;
}

static int perform(SimTool *tool, Simulation * sim, Particle * cpart, int x, int y, int brushX, int brushY, float strength) {
    sim->pv[y / CELL][x / CELL] -= sim->pv[y / CELL][x / CELL] * strength * 0.005f;
	if (!cpart)
		return 0;
	cpart->temp -= (cpart->temp - (273.15f + R_TEMP)) * 0.2f;
	return 1;
}
