/* GT PSP EBOOT 0x000a2414 - read front and rear tire categories of the selected block. */
#include "gtgarage.h"

void car_parameter_tire_categories(GtCarParameterHandle *h, u32 *front, u32 *rear)
{
    GtCarParameterBlock *block = &GT_LOAD_P(CarParameterData, h->data)->blocks[GT_LOAD_P(CarParameterData, h->data)->selected_block];

    *front = FUN_0012ed40(block);
    *rear = FUN_0012eda0(block);
}
