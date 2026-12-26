/* GT PSP EBOOT 0x002b4744 - read float through pointer at +0x0 plus +0x258. */
#include "c2_accessors.h"

float c2_acc_deref_float_002b4744(C2AccOuter_0000_C2AccPtrF32_0258 *self)
{
    return GT_LOAD_P(C2AccPtrF32_0258, self->ptr)->value;
}
