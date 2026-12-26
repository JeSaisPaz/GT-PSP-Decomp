/* GT PSP EBOOT 0x0045000c - run base constructor 0x00473004 then set vtable 0x004d6f38. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0045000c(C2CtorObj *self)
{
    c2_base_00473004(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6f38);
    return (u8 *)c2_vtable_004d6f38;
}
