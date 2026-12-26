/* GT PSP EBOOT 0x0007938c - nonzero field at +0x50 */
#include "r1b_leaves.h"

u32 r1b_object_field50_nonzero_0007938c(R1bObject50 *self)
{
    return self->field_50 != 0u;
}
