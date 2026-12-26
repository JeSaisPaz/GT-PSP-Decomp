/* GT PSP EBOOT 0x000ca970 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca970_op(R2B05ObjB *self)
{
    return r2_tail_000d299c((R2LeafObj *)GT_LOAD_P(void, self->ptr_4));
}
