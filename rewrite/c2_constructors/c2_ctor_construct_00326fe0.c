/* GT PSP EBOOT 0x00326fe0 - run base constructor 0x003273f8 then set vtable 0x004d6690. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00326fe0(C2CtorObj *self)
{
    c2_base_003273f8(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6690);
    return (u8 *)c2_vtable_004d6690;
}
