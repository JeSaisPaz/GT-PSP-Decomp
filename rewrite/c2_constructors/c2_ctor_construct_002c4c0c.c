/* GT PSP EBOOT 0x002c4c0c - run base constructor 0x002b7b90 then set vtable 0x004d27f0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_002c4c0c(C2CtorObj *self)
{
    c2_base_002b7b90(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d27f0);
    return (u8 *)c2_vtable_004d27f0;
}
