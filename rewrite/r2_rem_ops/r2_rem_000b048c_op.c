/* GT PSP EBOOT 0x000b048c - store pointer field at +4 */
#include "r2_rem_ops.h"
void r2_rem_000b048c_op(R2B04ObjC *self, void *value)
{
    GT_STORE_P(self->ptr_4 , value);
    return;
}
