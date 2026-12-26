/* GT PSP EBOOT 0x00304a88 - read word through pointer at +0x4. */
#include "c2_accessors.h"

u32 c2_acc_deref_00304a88(C2AccOuter_0000_C2AccPtrU32_0004 *self)
{
    return GT_LOAD_P(C2AccPtrU32_0004, self->ptr)->value;
}
