/* GT PSP EBOOT 0x0035af70 - run base constructor 0x0035ae00 then set vtable 0x004d6ca8. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0035af70(C2CtorObj *self, void *object2)
{
    c2_base_0035ae00(self, object2);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6ca8);
    return (u8 *)c2_vtable_004d6ca8;
}
