/* GT PSP EBOOT 0x0015D310 - destroy every list entry and reset the list head. */
#include "r3_rows.h"

void leaf_0015d310_clear_list(R3ListEntry *self)
{
    R3ListEntry *node = GT_LOAD_P(R3ListEntry, self->next_00);

    if (node != self) {
        do {
            R3ListObject *object = GT_LOAD_P(R3ListObject, node->object_08);

            GT_LOAD_FN(R3ListDestroyFn, GT_LOAD_P(const R3ListObjectVtable, object->vtbl_00)->method_10)(object);
            node = GT_LOAD_P(R3ListEntry, node->next_00);
        } while (node != self);
    }
    r3_fn_003b80a0(self);
    GT_STORE_P(self->other_04 , self);
    GT_STORE_P(self->next_00 , self);
}
