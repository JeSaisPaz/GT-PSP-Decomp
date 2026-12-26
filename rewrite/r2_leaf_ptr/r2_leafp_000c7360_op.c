/* GT PSP EBOOT 0x000c7360 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
u8* r2_leafp_000c7360_op(s32 value)
{
    return (u8*)(r2_data_004e2e10 + (value * 0xb60));
}
