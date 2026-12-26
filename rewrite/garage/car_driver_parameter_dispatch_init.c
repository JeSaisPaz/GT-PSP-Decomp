/* GT PSP EBOOT 0x00092cb0 - initialise a CarDriverParameter factory dispatch table */
#include "gtparams.h"

extern void FUN_00092c88(CarDriverParameterDispatch *self);

void car_driver_parameter_dispatch_init(CarDriverParameterDispatch *self)
{
    GT_STORE_P(self->context , 0);
    FUN_00092c88(self);
    return;
}
