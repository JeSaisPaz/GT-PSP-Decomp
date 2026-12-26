/* GT PSP EBOOT 0x000a1a0c - endInfo: release the spec unless it is permanent. */
#include "gtgarage.h"

void car_parameter_end_info(GtCarParameterHandle *h)
{
    GtCarParameterData *data = GT_LOAD_P(CarParameterData, h->data);

    if (data->spec_permanent != 0) {
        return;
    }
    gt_guest_free(GT_LOAD_P(CarParameterSpec, data->spec));
    data = GT_LOAD_P(CarParameterData, h->data);
    GT_STORE_P(data->spec , 0);
}
