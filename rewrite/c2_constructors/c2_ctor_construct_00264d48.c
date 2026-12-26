/* GT PSP EBOOT 0x00264d48 - run base constructor 0x0026cb1c then set vtable 0x004c9ee0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00264d48(C2CtorObj *self, void * a0)
{
    c2_base_0026cb1c(self, a0);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004c9ee0);
    return (u8 *)c2_vtable_004c9ee0;
}
