/* GT PSP EBOOT 0x002ee93c - read word through pointer at +0x38. */
#include "c2_accessors.h"

u32 c2_acc_deref_002ee93c(C2AccOuter_0000_C2AccPtrU32_0038 *self)
{
    return GT_LOAD_P(C2AccPtrU32_0038, self->ptr)->value;
}
