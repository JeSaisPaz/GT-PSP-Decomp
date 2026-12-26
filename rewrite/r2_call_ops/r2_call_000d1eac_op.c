/* GT PSP EBOOT 0x000d1eac - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000d1eac_op(void *object1)
{
  (void) object1;
    u64 pair;
    pair = r2_ext_000d1e80(object1);
    return r2_ext_0012c69c((s32)pair, (s32)((u64)pair >> 0x20));
}
