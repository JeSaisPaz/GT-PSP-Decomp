/* GT PSP EBOOT 0x00113ab0 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00113ab0_store_undefined1_0xc(R2LeafOpObjAC *self)
{
    GT_LOAD_P(R2LeafOpObjAC, self->ptr_c)->u8_204c = 1;
    return;
}
