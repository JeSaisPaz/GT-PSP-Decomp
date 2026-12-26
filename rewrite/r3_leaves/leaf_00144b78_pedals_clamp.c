/* GT PSP EBOOT 0x00144b78 - clamp steering halfword to +-8192 and pedal halfwords to 0..4096. */
#include "r3_leaves.h"

void leaf_00144b78_pedals_clamp(R3DriverInput *self)
{
    if (self->steer_04 > 8192)
        self->steer_04 = 8192;
    else if (self->steer_04 < -8192)
        self->steer_04 = -8192;
    if (self->pedal_08 > 4096)
        self->pedal_08 = 4096;
    else if (self->pedal_08 < 0)
        self->pedal_08 = 0;
    if (self->pedal_0A > 4096)
        self->pedal_0A = 4096;
    else if (self->pedal_0A < 0)
        self->pedal_0A = 0;
    if (self->pedal_0C > 4096)
        self->pedal_0C = 4096;
    else if (self->pedal_0C < 0)
        self->pedal_0C = 0;
    if (self->pedal_0E > 4096)
        self->pedal_0E = 4096;
    else if (self->pedal_0E < 0)
        self->pedal_0E = 0;
    if (self->pedal_10 > 4096)
        self->pedal_10 = 4096;
    else if (self->pedal_10 < 0)
        self->pedal_10 = 0;
}
