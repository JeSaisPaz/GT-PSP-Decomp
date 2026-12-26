/* GT PSP EBOOT 0x000a20c8 - apply selected record operation C */
#include "r2_car_parameter.h"

u32 car_parameter_selected_apply_c(GtCarParameterHandle *h, u32 arg)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return r2_selected_c_00131ccc(&d->blocks[d->selected_block], arg);
}
