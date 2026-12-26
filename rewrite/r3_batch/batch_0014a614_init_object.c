/* GT PSP EBOOT 0x0014A614 - construct the object with the 0x004C2818 vtable and cleared sub-blocks. */
#include "r3_batch.h"

u32 batch_0014a614_init_object(R3Obj4a614 *self)
{
    GT_STORE_P(self->vtbl_00 , r3b_vtable_004c2818);
    self->word_04 = 0u;
    self->word_10 = 0u;
    self->word_14 = 0u;
    self->word_18 = 0u;
    self->word_1C = 0u;
    leaf_0015a63c_record_clear_100(&self->block_64);
    r3_fn_00142698(&self->block_E0[0]);
    self->byte_0C = 1u;
    self->word_DC = 0u;
    self->word_08 = 0u;
    self->word_20 = 0u;
    return 1u;
}
