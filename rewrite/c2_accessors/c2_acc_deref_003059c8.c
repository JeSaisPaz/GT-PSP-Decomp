/* GT PSP EBOOT 0x003059c8 - read word through pointer at +0xb4. */
#include "c2_accessors.h"

u32 c2_acc_deref_003059c8(C2AccOuter_0000_C2AccPtrU32_00b4 *self)
{
    return GT_LOAD_P(C2AccPtrU32_00b4, self->ptr)->value;
}
