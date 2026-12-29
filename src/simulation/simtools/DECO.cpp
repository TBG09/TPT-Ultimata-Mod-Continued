#include "simulation/ToolCommon.h"
#include "simulation/ElementCommon.h"

static int perform(SimTool *tool, Simulation * sim, Particle * cpart, int x, int y, int brushX, int brushY, float strength);

void SimTool::Tool_DECO() {
	Identifier = "DEFAULT_TOOL_DECO";
	Name = "DECO";
    Colour = 0xba85ff_rgb;
    Description = "Sets the dcolour of non-decorated particles to its element color.";
	Perform = &perform;
}

static int perform(SimTool *tool, Simulation * sim, Particle * cpart, int x, int y, int brushX, int brushY, float strength) {
	if (cpart && cpart->type) {
		auto &elements = SimulationData::CRef().elements;
		RGB ct = elements[cpart->type].Colour;
		int cr = ct.Red, cg = ct.Green, cb = ct.Blue, ca = 255, useless = 0;
		if (elements[cpart->type].Graphics) {
			RendererSettings renSettings;
			GraphicsFuncContext gfctx{ &renSettings, sim, sim->rng, nullptr, nullptr };
			elements[cpart->type].Graphics(gfctx,
				cpart, int(cpart->x + 0.5f), int(cpart->y + 0.5f), &useless, &ca, &cr, &cg, &cb,
				&useless, &useless, &useless, &useless);
			cr = int(cr / 255.0f * ca);
			cg = int(cg / 255.0f * ca);
			cb = int(cb / 255.0f * ca);
		}

		cr = std::min(255, std::max(cr, 0));
		cg = std::min(255, std::max(cg, 0));
		cb = std::min(255, std::max(cb, 0));
        cpart->dcolour = 0xFF000000 | RGB(cr, cg, cb).Pack();
	}
	return 1;
}
