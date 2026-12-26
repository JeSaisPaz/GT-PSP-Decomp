/* GT PSP EBOOT 0x002c2a40 - run base constructor 0x002b600c then set vtable 0x004d2740. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_002c2a40(C2CtorObj *self)
{
    c2_base_002b600c(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2740);
    return (u8 *)c2_vtable_004d2740;
}
