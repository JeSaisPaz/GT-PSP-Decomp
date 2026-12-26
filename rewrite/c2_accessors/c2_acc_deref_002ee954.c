/* GT PSP EBOOT 0x002ee954 - read word through pointer at +0x3c. */
#include "c2_accessors.h"

u32 c2_acc_deref_002ee954(C2AccOuter_0000_C2AccPtrU32_003c *self)
{
    return GT_LOAD_P(C2AccPtrU32_003c, self->ptr)->value;
}
