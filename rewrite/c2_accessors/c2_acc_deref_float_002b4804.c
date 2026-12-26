/* GT PSP EBOOT 0x002b4804 - read float through pointer at +0x0 plus +0x284. */
#include "c2_accessors.h"

float c2_acc_deref_float_002b4804(C2AccOuter_0000_C2AccPtrF32_0284 *self)
{
    return GT_LOAD_P(C2AccPtrF32_0284, self->ptr)->value;
}
