/* GT PSP EBOOT 0x000e4a0c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000e4a0c_op(R2TailShift *base, u32 index)
{
    base->words_2a4[index] += 1;
}
