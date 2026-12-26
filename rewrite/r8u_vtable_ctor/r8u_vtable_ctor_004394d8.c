/* GT PSP EBOOT 0x004394d8 - stores vtable 0x004d2958 */
#include "r8u_vtable_ctor.h"

void r8u_vtable_ctor_004394d8(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004d2958);
}
