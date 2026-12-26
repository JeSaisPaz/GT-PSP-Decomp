/* GT PSP EBOOT 0x0014C64C - find signed byte in the 8-entry table at 0x08CDE0A0. */
#include "r3_batch.h"

u32 batch_0014c64c_find_signed_byte(u32 value)
{
    s32 wanted = (s32)(s8)value;
    u32 index;
    for (index = 0u; index < 8u; ++index) {
        if ((s32)(s8)r3b_data_004da0a0[index] == wanted)
            return index;
    }
    return (u32)wanted;
}
