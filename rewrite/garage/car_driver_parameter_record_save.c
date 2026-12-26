/* GT PSP EBOOT 0x000935d0 - save driver data into a 0xc0-byte record */
#include "gtparams.h"

u8 *car_driver_parameter_record_save(CarDriverParameterHandle *self, CarDriverParameterRecord *out)
{
    gt_guest_memset(out, 0, 0xC0u);
    out->data = *GT_LOAD_P(CarDriverParameterData, self->data);
    return (u8 *)(out + 1);
}
