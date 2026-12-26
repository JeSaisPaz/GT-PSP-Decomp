/* GT PSP EBOOT 0x00438050 - run base constructor 0x0031bd44 then set vtable 0x004d1f98. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00438050(C2CtorObj *self)
{
    c2_base_0031bd44(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d1f98);
    return (u8 *)c2_vtable_004d1f98;
}
