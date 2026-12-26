/* GT PSP EBOOT 0x00310d28 - run base constructor 0x003125ac then set vtable 0x004d4fa0. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_00310d28(C2CtorObj *self, void * a0, void * a1, void * a2)
{
    c2_base_003125ac(self, a0, a1, a2);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d4fa0);
    return (u8 *)c2_vtable_004d4fa0;
}
