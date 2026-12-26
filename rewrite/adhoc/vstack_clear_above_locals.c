/* GT PSP EBOOT 0x0026e8fc - clear value-stack slots above the locals. */
#include "adhoc.h"

void gt_vstack_clear_above_locals_26e8fc(GtAdhocValueStack *stack, u32 n)
{
    s32 base;
    s32 i;
    GtAdhocObject *empty GT_SLOT_INIT;
    GT_PTR32(GtAdhocObject) *slot;

    i = (s32)stack->max_used;
    base = (s32)(stack->stack_base + n);
    if (base <= i) {
        do {
            empty = 0;
            gt_holder_init_empty(&empty);
            slot = &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[i];
            i--;
            if (slot != (GT_PTR32(GtAdhocObject) *)(void *)&empty)
                gt_holder_assign(slot, empty);
            gt_holder_release(&empty);
        } while (i >= base);
    }
    stack->max_used = (u32)(base - 1);
}
