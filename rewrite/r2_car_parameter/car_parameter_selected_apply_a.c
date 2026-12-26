/* GT PSP EBOOT 0x000a2088 - apply selected record operation A */
#include "r2_car_parameter.h"

u32 car_parameter_selected_apply_a(GtCarParameterHandle *h)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return r2_selected_a_00132184(&d->blocks[d->selected_block]);
}
