/* GT PSP EBOOT 0x000a20e8 - pass selected record key to descriptor callback */
#include "r2_car_parameter.h"

void car_parameter_record_describe(GtCarParameterHandle *h, u32 a2, u32 a3)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);
    u64 key = r2_car_record_key_0012e558(&d->blocks[d->selected_block]);

    r2_record_describe_0012ca9c((u32)key, (u32)(key >> 32), a2, a3);
}
