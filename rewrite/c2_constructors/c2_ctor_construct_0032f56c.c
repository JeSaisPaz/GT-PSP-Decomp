/* GT PSP EBOOT 0x0032f56c - run base constructor 0x003167fc then set vtable 0x004d6860. */
#include "c2_constructors.h"

u8 *c2_ctor_construct_0032f56c(C2CtorObj *self)
{
    c2_base_003167fc(self);
    GT_STORE_P(self->vtable , (void *)c2_vtable_004d6860);
    return (u8 *)c2_vtable_004d6860;
}
