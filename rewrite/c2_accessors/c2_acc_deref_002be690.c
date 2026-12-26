/* GT PSP EBOOT 0x002be690 - read word through pointer at +0x0. */
#include "c2_accessors.h"

u32 c2_acc_deref_002be690(C2AccOuter_0000_C2AccPtrU32_0000 *self)
{
    return GT_LOAD_P(C2AccPtrU32_0000, self->ptr)->value;
}
