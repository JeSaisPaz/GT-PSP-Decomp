/* GT PSP EBOOT 0x002ee924 - read word through pointer at +0x34. */
#include "c2_accessors.h"

u32 c2_acc_deref_002ee924(C2AccOuter_0000_C2AccPtrU32_0034 *self)
{
    return GT_LOAD_P(C2AccPtrU32_0034, self->ptr)->value;
}
