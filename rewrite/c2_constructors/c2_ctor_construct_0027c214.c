/* GT PSP EBOOT 0x0027c214 - run base constructor 0x002595a0 then set vtable 0x004d0120. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0027c214(C2CtorObj *self, void * a0)
{
    c2_base_002595a0(self, a0);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d0120);
    return (u8 *)c2_vtable_004d0120;
}
