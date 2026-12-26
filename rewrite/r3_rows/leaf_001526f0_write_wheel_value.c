/* GT PSP EBOOT 0x001526F0 - tail-call wheel steer value helper. */
#include "r3_rows.h"

float leaf_001526f0_write_wheel_value(R3CarHolder *self, u32 index)
{
    R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
    float steer = car->value_520;
    R3WheelState *wheel = r3_fn_00151300(self, index);

    return r3_fn_0015cfa4(spec, index, steer, wheel->value_CC);
}
