/* GT PSP EBOOT 0x000a1ee0 - 64-bit car code of the selected block. */
#include "gtgarage.h"

u64 car_parameter_code(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    return FUN_0012e558(&data->blocks[data->selected_block]);
}
