/* GT PSP EBOOT 0x002c52c4 - run base constructor 0x002b85e0 then set vtable 0x004d2890. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_002c52c4(C2CtorObj *self)
{
    c2_base_002b85e0(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2890);
    return (u8 *)c2_vtable_004d2890;
}
