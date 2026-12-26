/* GT PSP EBOOT 0x00438c00 - stores vtable 0x004d2678 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_00438c00(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2678);
}
