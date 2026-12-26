/* GT PSP EBOOT 0x00092ee0 - reset the profile record of a driver handle */
#include "gtparams.h"

extern void FUN_00092ed8(CarDriverParameterProfile *profile);

void car_driver_parameter_profile_reset_00092ee0(CarDriverParameterHandle *self)
{
    FUN_00092ed8(&self->profile);
}
