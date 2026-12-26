/* GT PSP EBOOT 0x000932bc - load a 0xc0-byte driver record into a handle */
#include "gtparams.h"

const u8 *car_driver_parameter_record_load(CarDriverParameterHandle *self,
                                           const CarDriverParameterRecord *src)
{
    FUN_00092d94(&self->profile);
    *GT_LOAD_P(CarDriverParameterData, self->data) = src->data;
    return (const u8 *)(src + 1);
}
