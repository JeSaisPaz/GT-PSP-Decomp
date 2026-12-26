/* GT PSP EBOOT 0x002b484c - read float through pointer at +0x0 plus +0x298. */
#include "c2_accessors.h"

float c2_acc_deref_float_002b484c(C2AccOuter_0000_C2AccPtrF32_0298 *self)
{
    return GT_LOAD_P(C2AccPtrF32_0298, self->ptr)->value;
}
