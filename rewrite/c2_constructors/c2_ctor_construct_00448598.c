/* GT PSP EBOOT 0x00448598 - run base constructor 0x0031b810 then set vtable 0x004d3b10. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00448598(C2CtorObj *self)
{
    c2_base_0031b810(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d3b10);
    return (u8 *)c2_vtable_004d3b10;
}
