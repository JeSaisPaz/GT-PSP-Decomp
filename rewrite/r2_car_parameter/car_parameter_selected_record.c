/* GT PSP EBOOT 0x000a25e8 - selected CarParameter block pointer */
#include "r2_car_parameter.h"

GtCarParameterBlock *car_parameter_selected_record(GtCarParameterHandle *h)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    return &d->blocks[d->selected_block];
}
