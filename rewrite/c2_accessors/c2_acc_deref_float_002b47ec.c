/* GT PSP EBOOT 0x002b47ec - read float through pointer at +0x0 plus +0x288. */
#include "c2_accessors.h"

float c2_acc_deref_float_002b47ec(C2AccOuter_0000_C2AccPtrF32_0288 *self)
{
    return GT_LOAD_P(C2AccPtrF32_0288, self->ptr)->value;
}
