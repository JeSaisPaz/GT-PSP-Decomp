/* GT PSP EBOOT 0x000a2184 - apply selected record operation D */
#include "r2_car_parameter.h"

u32 car_parameter_selected_apply_d(GtCarParameterHandle *h)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return r2_selected_d_00132268(&d->blocks[d->selected_block]);
}
