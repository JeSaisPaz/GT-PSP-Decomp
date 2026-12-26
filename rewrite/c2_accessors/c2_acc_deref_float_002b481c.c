/* GT PSP EBOOT 0x002b481c - read float through pointer at +0x0 plus +0x28c. */
#include "c2_accessors.h"

float c2_acc_deref_float_002b481c(C2AccOuter_0000_C2AccPtrF32_028c *self)
{
    return GT_LOAD_P(C2AccPtrF32_028c, self->ptr)->value;
}
