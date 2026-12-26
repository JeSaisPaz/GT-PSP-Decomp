/* GT PSP EBOOT 0x000938b4 - release a CarDriverParameter handle through its owner */
#include "gtparams.h"

void car_driver_parameter_handle_release(CarDriverParameterHandle *self)
{
    CarDriverParameterOwner *owner = GT_LOAD_P(CarDriverParameterOwner, self->owner);

    if (owner != 0) {
        GT_LOAD_FN(GtFn_CarDriverParameterOwnerVtbl_release, GT_LOAD_P(const CarDriverParameterOwnerVtbl, owner->vtbl)->release)(owner, GT_LOAD_P(CarDriverParameterData, self->data));
        GT_STORE_P(self->data , 0);
        GT_STORE_P(self->owner , 0);
    }
}
