/* GT PSP EBOOT 0x002bce64 - run base constructor 0x0030a85c then set vtable 0x004d2500. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_002bce64(C2CtorObj *self)
{
    c2_base_0030a85c(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2500);
    return (u8 *)c2_vtable_004d2500;
}
