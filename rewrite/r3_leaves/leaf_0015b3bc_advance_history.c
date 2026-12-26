/* GT PSP EBOOT 0x0015B3BC - advance the five-entry car history timer and copy the new entry. */
#include "r3_leaves.h"

void leaf_0015b3bc_advance_history(R3CarHolder *self)
{
    R3CarPhysics *q = GT_LOAD_P(R3CarPhysics, self->car);
    u8 countdown = (u8)(q->byte_67A - 1u);
    u32 index;
    u32 next;

    q->byte_67A = countdown;
    if (countdown != 0u)
        return;
    index = q->byte_679;
    q->byte_67A = 0x14u;
    next = (index + 1u) & 0xFFu;
    q->byte_679 = (u8)next;
    if (next >= 5u)
        q->byte_679 = 0u;
    q->byte_678 = (u8)index;
    r3_fn_0015b174(self, &q->history_618[index].x_00);
}
