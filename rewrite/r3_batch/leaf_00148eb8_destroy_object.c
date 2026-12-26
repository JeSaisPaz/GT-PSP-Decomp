/* GT PSP EBOOT 0x00148EB8 - reset the vtable, release the member object, then delete self. */
#include "r3_batch.h"

void leaf_00148eb8_destroy_object(R3Obj4a614 *self)
{
    GT_STORE_P(self->vtbl_00 , r3b_vtable_004c2818);
    if (self->word_04 != 0u)
        r3_fn_00148e2c(self);
    r3_fn_00360654(self);
}
