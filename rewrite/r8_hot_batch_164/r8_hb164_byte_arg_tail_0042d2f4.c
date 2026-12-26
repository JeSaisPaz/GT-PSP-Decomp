/* GT PSP EBOOT 0x0042d2f4 - tail call with a1 masked to 8 bits */
#include "r8_hot_batch_164.h"

void *r8_hb164_byte_arg_tail_0042d2f4(R8VtblObj *obj, u32 value)
{
    return r8_ext_0029d8f0(obj, value & 0xFFu);
}
