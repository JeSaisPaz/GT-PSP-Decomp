/* GT PSP EBOOT 0x00310bec - run base constructor 0x00310cf8 then set vtable 0x004d4ed0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00310bec(C2CtorObj *self, void *object2, void *object3, void *object4)
{
    c2_base_00310cf8(self, object2, object3, object4);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d4ed0);
    return (u8 *)c2_vtable_004d4ed0;
}
