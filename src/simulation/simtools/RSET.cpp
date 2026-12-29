#include "simulation/ElementCommon.h"
#include "simulation/ToolCommon.h"

static int perform(SimTool *tool, Simulation * sim, Particle * cpart, int x, int y, int brushX, int brushY, float strength);

void SimTool::Tool_RSET() {
    Identifier = "DEFAULT_TOOL_RSET";
    Name = "RSET";
    Colour = 0xfad673_rgb;
    Description = "Reset particle properties to default.";
    Perform = &perform;
}

static int perform(SimTool *tool, Simulation *sim, Particle *cpart, int x, int y, int brushX, int brushY, float strength) {
    if (!cpart)
        return 0;

    auto &elements = SimulationData::CRef().elements;
    int rt = cpart->type;
    cpart->temp = elements[rt].DefaultProperties.temp;
    cpart->tmp = elements[rt].DefaultProperties.tmp;
    cpart->tmp2 = elements[rt].DefaultProperties.tmp2;
    cpart->ctype = elements[rt].DefaultProperties.ctype;
    cpart->life = elements[rt].DefaultProperties.life;
    cpart->flags = elements[rt].DefaultProperties.flags;
    cpart->vx = elements[rt].DefaultProperties.vx;
    cpart->vy = elements[rt].DefaultProperties.vy;
    if (elements[rt].Create)
        elements[rt].Create(sim, ID(sim->pmap[y][x]), x, y, rt, -1);
    return 1;
}
