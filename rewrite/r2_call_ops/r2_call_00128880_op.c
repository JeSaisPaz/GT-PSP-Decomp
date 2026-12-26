/* GT PSP EBOOT 0x00128880 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_00128880_op(u32 value)
{
    return r2_ext_0031c968(r2_data_004ee960, value);
}
