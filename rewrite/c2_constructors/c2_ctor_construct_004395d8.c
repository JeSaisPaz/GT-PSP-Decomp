/* GT PSP EBOOT 0x004395d8 - run base constructor 0x002bc1c8 then set vtable 0x004d29d8. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_004395d8(C2CtorObj *self)
{
    c2_base_002bc1c8(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d29d8);
    return (u8 *)c2_vtable_004d29d8;
}
