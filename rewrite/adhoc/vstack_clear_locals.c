/* GT PSP EBOOT 0x0026e9f8 - clear value-stack local slots. */
#include "adhoc.h"

void gt_vstack_clear_locals_26e9f8(GtAdhocValueStack *stack, u32 n)
{
    s32 base;
    s32 i;
    GtAdhocObject *copy GT_SLOT_INIT;
    GtAdhocObject *empty GT_SLOT_INIT;

    i = (s32)stack->max_local;
    base = (s32)(stack->local_base + n);
    if (base <= i) {
        do {
            if (GT_LOAD_P(GtAdhocObject, GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[i]) != 0) {
                copy = 0;
                gt_holder_copy_272abc(&copy, &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[i]);
                empty = 0;
                gt_holder_init_empty(&empty);
                if (&GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[i] != (GT_PTR32(GtAdhocObject) *)(void *)&empty)
                    gt_holder_assign(&GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[i], empty);
                gt_holder_release(&empty);
                if (copy == 0)
                    gt_assert_fail(s_HObject_004acb5c);
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_slot_20, GT_LOAD_P(const GtAdhocValueVtbl, copy->vtbl)->slot_20)(copy);
                gt_holder_release(&copy);
            }
            i--;
        } while (base <= i);
    }
    stack->max_local = (u32)(base - 1);
}
