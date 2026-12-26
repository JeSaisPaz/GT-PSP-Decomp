/* GT PSP EBOOT 0x002ee6e4 - read word through pointer at +0x10. */
#include "c2_accessors.h"

u32 c2_acc_deref_002ee6e4(C2AccOuter_0000_C2AccPtrU32_0010 *self)
{
    return GT_LOAD_P(C2AccPtrU32_0010, self->ptr)->value;
}
