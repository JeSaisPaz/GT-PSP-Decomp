/* GT PSP EBOOT 0x004395a8 - run base constructor 0x002bb870 then set vtable 0x004d29c8. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_004395a8(C2CtorObj *self)
{
    c2_base_002bb870(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d29c8);
    return (u8 *)c2_vtable_004d29c8;
}
