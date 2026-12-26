/* GT PSP EBOOT 0x000cdd90 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000cdd90_op(R2LeafPObjE *self)
{
    self->u32_8 = 0xffffffff;
    self->u32_4 = 0x481907ff;
    self->u32_0 = 0;
    return;
}
