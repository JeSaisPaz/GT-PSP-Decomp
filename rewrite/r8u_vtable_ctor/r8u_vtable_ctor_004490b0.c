/* GT PSP EBOOT 0x004490b0 - stores vtable 0x004bbf70 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_004490b0(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bbf70);
}
