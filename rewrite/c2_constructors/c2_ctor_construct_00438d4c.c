/* GT PSP EBOOT 0x00438d4c - run base constructor 0x00327654 then set vtable 0x004d2870. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00438d4c(C2CtorObj *self)
{
    c2_base_00327654(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2870);
    return (u8 *)c2_vtable_004d2870;
}
