/* GT PSP EBOOT 0x00282bdc - run base constructor 0x002595a0 then set vtable 0x004d02b8. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00282bdc(C2CtorObj *self, void * a0)
{
    c2_base_002595a0(self, a0);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d02b8);
    return (u8 *)c2_vtable_004d02b8;
}
