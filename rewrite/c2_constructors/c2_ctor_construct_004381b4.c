/* GT PSP EBOOT 0x004381b4 - run base constructor 0x00327654 then set vtable 0x004d20a8. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_004381b4(C2CtorObj *self)
{
    c2_base_00327654(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d20a8);
    return (u8 *)c2_vtable_004d20a8;
}
