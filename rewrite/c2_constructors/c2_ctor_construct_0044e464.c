/* GT PSP EBOOT 0x0044e464 - run base constructor 0x0031bd44 then set vtable 0x004d6c48. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0044e464(C2CtorObj *self)
{
    c2_base_0031bd44(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6c48);
    return (u8 *)c2_vtable_004d6c48;
}
