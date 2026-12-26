/* GT PSP EBOOT 0x000a2028 - CarParameter::is_vacant */
#include "r2_car_parameter.h"

u32 car_parameter_is_vacant(const GtCarParameterHandle *h)
{
    const GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);
    const GtCarParameterBlock *b = &d->blocks[d->selected_block];

    return (b->car_code_low == 0xFFFFFFFFu && b->car_code_high == 0xFFFFFFFFu) ? 1u : 0u;
}
