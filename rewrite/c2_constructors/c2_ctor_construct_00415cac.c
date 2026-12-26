/* GT PSP EBOOT 0x00415cac - run base constructor 0x0031a364 then set vtable 0x004cce48. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00415cac(C2CtorObj *self, void * a0)
{
    c2_base_0031a364(self, a0);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cce48);
    return (u8 *)c2_vtable_004cce48;
}
