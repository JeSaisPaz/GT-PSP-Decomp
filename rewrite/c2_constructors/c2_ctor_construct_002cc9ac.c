/* GT PSP EBOOT 0x002cc9ac - run base constructor 0x002d00bc then set vtable 0x004d2bf8. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_002cc9ac(C2CtorObj *self)
{
    c2_base_002d00bc(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d2bf8);
    return (u8 *)c2_vtable_004d2bf8;
}
