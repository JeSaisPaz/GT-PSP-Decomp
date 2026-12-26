/* GT PSP EBOOT 0x0014B5D0 - update tune block and forward low-speed flag. */
#include "r3_rows.h"

void leaf_0014b5d0_update_tune(R3CarHolder *self)
{
    R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
    R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    u32 flag;

    r3_fn_00141664(self, spec->field_1430);
    flag = (car->value_53C < 0.1f) ? 1u : 0u;
    r3_fn_0015bfbc(self, spec->field_1430, flag);
}
