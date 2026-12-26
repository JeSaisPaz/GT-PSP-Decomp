/* GT PSP EBOOT 0x001232ec - true tail call to 0x00121b70. */
#include "r2_call_ops.h"

void r2_call_001232ec_store_undefined4_0x1fd8(GenTailObj_001232ec *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    r2_tailcallee_001232ec_00121b70(((void *)value + 8148), value2, value3);
    return;
}
