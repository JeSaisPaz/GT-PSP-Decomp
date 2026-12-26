/* GT PSP EBOOT 0x000a2608 - selected CarParameter block pointer (transmission data). */
#include "gtgarage.h"

CarParameterBlock *car_parameter_selected_block_ptr(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    return &data->blocks[data->selected_block];
}
