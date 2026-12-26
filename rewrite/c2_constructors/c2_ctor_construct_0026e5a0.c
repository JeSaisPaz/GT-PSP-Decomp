/* GT PSP EBOOT 0x0026e5a0 - run base constructor 0x002595a0 then set vtable 0x004cf990. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0026e5a0(C2CtorObj *self, void * a0)
{
    c2_base_002595a0(self, a0);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cf990);
    return (u8 *)c2_vtable_004cf990;
}
