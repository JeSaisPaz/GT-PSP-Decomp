/* GT PSP EBOOT 0x000a20a8 - apply selected record operation B */
#include "r2_car_parameter.h"

u32 car_parameter_selected_apply_b(GtCarParameterHandle *h, u32 arg)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return r2_selected_b_00131c2c(&d->blocks[d->selected_block], arg);
}
