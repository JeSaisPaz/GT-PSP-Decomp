/* GT PSP EBOOT 0x0043b374 - stores vtable 0x004bd730 and initializes via 0x002ee0e8 */
#include "r8u_vtable_ctor.h"

void *r8u_vtable_ctor_0043b374(R8uVtableObject *self)
{
    GT_STORE_P(self->vtable , r8u_vtable_004bd730);
    return r8u_base_init_002ee0e8(self);
}
