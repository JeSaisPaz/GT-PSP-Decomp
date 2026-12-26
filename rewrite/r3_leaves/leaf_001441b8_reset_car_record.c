/* GT PSP EBOOT 0x001441B8 - reset the car tail record at +0x778 when the holder is active. */
#include "r3_leaves.h"

void leaf_001441b8_reset_car_record(R3CarHolder *self)
{
    R3CarPhysics *car;

    if (r3_fn_00144170(self) == 0u)
        return;
    car = GT_LOAD_P(R3CarPhysics, self->car);
    car->byte_77D = 0;
    car->float_778 = r3_hot_data_004eeec4;
    car->byte_77C = 0;
}
