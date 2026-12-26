/* GT PSP EBOOT 0x0042d32c - tail call with a1 masked to 16 bits */
#include "r8_hot_batch_166.h"

void *r8_hb166_tail_and_ffff_0042d32c(R8VtblObj *obj, u32 value)
{
    return r8_ext_0029da8c(obj, value & 0xFFFFu);
}
