/* GT PSP EBOOT 0x000aec40 - vtable thunk: 0x000aebd0 on the object at +4. */
#include "g3_missing.h"

void *gen_tail_000aec40(const AdjustThunk_000aec38 *self, s32 index)
{
    return FUN_000aebd0(GT_LOAD_P(void, self->inner_04), index);
}
