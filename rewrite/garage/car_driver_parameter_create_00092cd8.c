/* GT PSP EBOOT 0x00092cd8 - create a driver object through the type dispatch table */
#include "gtparams.h"

CarDriverParameterCreated *car_driver_parameter_create_00092cd8(
    CarDriverParameterDispatch *self, CarDriverParameterHandle *driver, u32 a, u32 b, u32 flag_word)
{
    u8 flag = (u8) flag_word;
    s32 type;
    CarDriverParameterCreated *result;

    result = 0;
    type = (s32)FUN_000937d4(driver);
    if (type != -1) {
        result = GT_LOAD_FN(CarDriverParameterFactory, self->handlers[type])(GT_LOAD_P(void, self->context), driver, a, b, flag);
        if (result != 0)
            (void)FUN_00093470(&result->handle, driver);
    }
    return result;
}
