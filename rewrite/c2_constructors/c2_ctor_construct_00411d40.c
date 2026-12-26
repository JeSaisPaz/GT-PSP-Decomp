/* GT PSP EBOOT 0x00411d40 - run base constructor 0x003208fc then set vtable 0x004cc4a0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00411d40(C2CtorObj *self)
{
    c2_base_003208fc(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004cc4a0);
    return (u8 *)c2_vtable_004cc4a0;
}
