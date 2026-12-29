#pragma once
// This header should be included by all files in src/elements/
#include "Misc.h"
#include "common/tpt-rand.h"
#include "ElementClasses.h"
#include "Particle.h"
#include "ElementGraphics.h"
#include "Simulation.h"
#include "SimulationData.h"
#include "graphics/Renderer.h"
#include "TransitionConstants.h"
#include <algorithm>
#include <cmath>
#include <numbers>

#ifndef BOUNDS_CHECK
#define BOUNDS_CHECK (x + rx >= 0 && y + ry >= 0 && x + rx < XRES && y + ry < YRES)
#endif
#ifndef PIXPACK
#define PIXPACK(x) RGB::Unpack(x)
#endif
#ifndef PIXR
#define PIXR(x) (RGB::Unpack(x).Red)
#endif
#ifndef PIXG
#define PIXG(x) (RGB::Unpack(x).Green)
#endif
#ifndef PIXB
#define PIXB(x) (RGB::Unpack(x).Blue)
#endif
