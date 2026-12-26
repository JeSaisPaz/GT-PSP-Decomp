/* GT PSP EBOOT 0x000a35a0 - duplicate parameter handle destructor. */
#include "gtgarage.h"

void car_parameter_handle_free_b(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    if (data->spec_permanent != 0) {
        data->spec_permanent = 0;
        car_parameter_end_info(h);
    }
    if (GT_LOAD_P(CarParameterOwner, h->owner) != 0) {
        CarParameterOwner *owner = GT_LOAD_P(CarParameterOwner, h->owner);

        GT_LOAD_FN(GtFn_CarParameterOwnerVtbl_release, GT_LOAD_P(const CarParameterOwnerVtbl, owner->vtbl)->release)(owner, GT_LOAD_P(CarParameterData, h->data));
        GT_STORE_P(h->data , 0);
        GT_STORE_P(h->owner , 0);
    }
}
