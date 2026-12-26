/* GT PSP EBOOT 0x000c0d28 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000c0d28_op(R2TailObjF *self)
{
    u32 value;
    value = 0x32;
    if (((s8)GT_LOAD_P(R2TailObjF, self->ptr_8)->u8_3 != '\x02') || (GT_LOAD_P(R2TailObjF, self->ptr_18)->s8_96 == '\0')) {
        value = 0;
    }
    r2_ext_000c0ba4(self, value);
    return;
}
