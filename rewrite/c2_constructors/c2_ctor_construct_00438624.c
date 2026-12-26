/* GT PSP EBOOT 0x00438624 - run base constructor 0x0031b810 then set vtable 0x004d24a8. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00438624(C2CtorObj *self)
{
    c2_base_0031b810(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d24a8);
    return (u8 *)c2_vtable_004d24a8;
}
