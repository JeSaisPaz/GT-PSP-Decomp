/* GT PSP EBOOT 0x0044bb94 - run base constructor 0x0031bd44 then set vtable 0x004d55a0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0044bb94(C2CtorObj *self)
{
    c2_base_0031bd44(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d55a0);
    return (u8 *)c2_vtable_004d55a0;
}
