/* GT PSP EBOOT 0x003d6f74 - run base constructor 0x0031a364 then set vtable 0x004c16c0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_003d6f74(C2CtorObj *self, void * a0)
{
    c2_base_0031a364(self, a0);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004c16c0);
    return (u8 *)c2_vtable_004c16c0;
}
