/* GT PSP EBOOT 0x0035abc8 - run base constructor 0x0035a9f8 then set vtable 0x004d6d88. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0035abc8(C2CtorObj *self, void *object2)
{
    c2_base_0035a9f8(self, object2);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6d88);
    return (u8 *)c2_vtable_004d6d88;
}
