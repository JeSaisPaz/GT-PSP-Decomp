/* GT PSP EBOOT 0x000a1748 - release the allocated part-change table. */
#include "gtgarage.h"

void car_parameter_release_parts_change(GtCarParameterData *data)
{
    CarParameterPartChange *object = GT_LOAD_P(void, data->part_change);

    if (object != 0) {
        FUN_0012bbe0(object);
        object = GT_LOAD_P(void, data->part_change);
        if (object != 0)
            GT_LOAD_FN(GtFn_CarParameterPartChangeVtbl_release, GT_LOAD_P(const CarParameterPartChangeVtbl, object->vtbl)->release)(object);
        GT_STORE_P(data->part_change , 0);
    }
}
