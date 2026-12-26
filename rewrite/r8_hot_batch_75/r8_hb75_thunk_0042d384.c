/* GT PSP EBOOT 0x0042d384 - tail call to 0x0029dd7c with all four argument registers */
#include "r8_hot_batch_75.h"

void *r8_hb75_thunk_0042d384(R8HleObj *a, u32 b, u32 c, u32 d)
{
    return r8_ext_0029dd7c(a, b, c, d);
}
