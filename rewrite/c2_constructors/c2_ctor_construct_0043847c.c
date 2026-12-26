/* GT PSP EBOOT 0x0043847c - run base constructor 0x0032077c then set vtable 0x004d2360. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0043847c(C2CtorObj *self)
{
    c2_base_0032077c(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2360);
    return (u8 *)c2_vtable_004d2360;
}
