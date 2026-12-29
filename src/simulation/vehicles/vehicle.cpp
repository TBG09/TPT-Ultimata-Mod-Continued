#include "simulation/vehicles/vehicle.h"
#include "graphics/Pixel.h"
#include "graphics/Renderer.h"
#include "simulation/FixedUtils.h"
#include "simulation/SimulationData.h"

Vehicle& VehicleBuilder::Build() {
    if (vehicle) delete vehicle;
    vehicle = new Vehicle(width, height, accel, fly_accel, max_speed,
        collision_speed, runover_speed, rotation_speed);
    return *vehicle;
}

void draw_px_raw(const std::vector<VehiclePixel> &img, Renderer *ren, Particle *cpart, int cx, int cy, bool flip, float rotation) {
    int x, y;
    for (auto px = img.begin(); px != img.end(); ++px) {
        x = px->x; y = px->y;

        // Flip horizontally if car is going other way
        if (flip) x = -x;
        rotate(x, y, rotation);

        // Normal display
        ren->DrawPixel({ cx + x, cy + y }, RGB(px->r, px->g, px->b));

        // Blend if occupied
        if (cpart->tmp2 == 1) // Player 1
            ren->BlendPixel({ cx + x, cy + y }, RGBA(255, 224, 160, 30));
        else if (cpart->tmp2 == 2) // Player 2
            ren->BlendPixel({ cx + x, cy + y }, RGBA(100, 100, 255, 30));
        else if (cpart->tmp2 > 2) // FIGH
            ren->BlendPixel({ cx + x, cy + y }, RGBA(255, 50, 0, 30));
    }
}

void draw_px(const std::vector<VehiclePixel> &img, Renderer *ren, Particle *cpart, float rotation) {
    draw_px_raw(img, ren, cpart, int(cpart->x), int(cpart->y), FROM_FIXED(cpart->tmp4, SimulationData::CRef().elements[cpart->type].FixedMultiplier), rotation);
}
