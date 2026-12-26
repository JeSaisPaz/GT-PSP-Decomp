/* GT PSP EBOOT 0x0044bb30 - run base constructor 0x003208fc then set vtable 0x004d55b0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0044bb30(C2CtorObj *self)
{
    c2_base_003208fc(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d55b0);
    return (u8 *)c2_vtable_004d55b0;
}
