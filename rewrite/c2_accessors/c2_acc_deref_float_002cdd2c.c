/* GT PSP EBOOT 0x002cdd2c - read float through pointer at +0x29c plus +0x0. */
#include "c2_accessors.h"

float c2_acc_deref_float_002cdd2c(C2AccOuter_029c_C2AccPtrF32_0000 *self)
{
    return GT_LOAD_P(C2AccPtrF32_0000, self->ptr)->value;
}
