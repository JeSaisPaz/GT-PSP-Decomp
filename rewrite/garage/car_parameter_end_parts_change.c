/* GT PSP EBOOT 0x000a1cd0 - endPartsChange: release the data's part-change table. */
#include "gtgarage.h"

void car_parameter_end_parts_change(GtCarParameterHandle *h)
{
    car_parameter_release_parts_change(GT_LOAD_P(CarParameterData, h->data));
}
