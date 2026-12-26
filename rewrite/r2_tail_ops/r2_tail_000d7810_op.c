/* GT PSP EBOOT 0x000d7810 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d7810_op(R2TailObjM *self, s32 value)
{
    s64 pair;
    u64 pair_b;
    pair = r2_ext_000d5c70(self);
    if (GT_LOAD_P(R2TailObjM, self->ptr_130)->u16_2 < GT_LOAD_P(R2TailObjM, self->ptr_130)->u16_10) {
        do {
            pair_b = r2_ext_000d5c70(self);
            if ((u64)(pair + (value * 1000)) < pair_b) {
                return 0;
            }
            sceKernelDelayThread(10000);
        } while (GT_LOAD_P(R2TailObjM, self->ptr_130)->u16_2 < GT_LOAD_P(R2TailObjM, self->ptr_130)->u16_10);
    }
    return 1;
}
