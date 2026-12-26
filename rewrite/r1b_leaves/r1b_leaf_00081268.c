/* GT PSP EBOOT 0x00081268 - word at block +0x48 from pointer at +0x0c */
#include "r1b_leaves.h"

u32 r1b_ptr_c_block48_00081268(R1bPtrC48 *self)
{
    return GT_LOAD_P(R1bBlock48, self->block)->value;
}
