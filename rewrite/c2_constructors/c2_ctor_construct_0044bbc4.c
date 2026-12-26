/* GT PSP EBOOT 0x0044bbc4 - run base constructor 0x0031b810 then set vtable 0x004d55f0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0044bbc4(C2CtorObj *self)
{
    c2_base_0031b810(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d55f0);
    return (u8 *)c2_vtable_004d55f0;
}
