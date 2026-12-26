/* GT PSP EBOOT 0x000a1cd8 - CarParameter::end_info */
#include "r2_car_parameter.h"

void car_parameter_end_info(GtCarParameterHandle *h)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    r2_guest_free_00360654(GT_LOAD_P(void, d->settings));
    GT_STORE_P(d->settings , (void *)0);
}
