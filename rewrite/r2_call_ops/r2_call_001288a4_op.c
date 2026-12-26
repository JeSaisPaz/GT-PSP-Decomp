/* GT PSP EBOOT 0x001288a4 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_001288a4_op(u32 value)
{
    return r2_ext_0031ca54(r2_data_004ee958, value, 0xffffffff);
}
