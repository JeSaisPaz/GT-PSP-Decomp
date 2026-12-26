/* GT PSP EBOOT 0x0041dd48 - LIST_ASSIGN_OLD handler. */
#include "adhoc.h"

static void assign_element(GtAdhocObject *target, GtAdhocObject *source, u32 index)
{
    GtAdhocObject *tmp GT_SLOT_INIT;

    if (target == 0)
        gt_assert_fail("HObject");
    tmp = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_get, GT_LOAD_P(const GtAdhocValueVtbl, source->vtbl)->array_get)(&tmp, source, index);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->assign_from)(target, &tmp);
    gt_holder_release(&tmp);
}

static void assign_nil(GtAdhocObject *target)
{
    GtAdhocObject *nil GT_SLOT_INIT;

    if (target == 0)
        gt_assert_fail("HObject");
    nil = 0;
    gt_holder_init_empty(&nil);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->assign_from)(target, &nil);
    gt_holder_release(&nil);
}

u32 adhoc_exec_list_assign_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    u32 count;
    GT_PTR32(GtAdhocObject) *source_slot;
    GT_PTR32(GtAdhocObject) *args;
    GtAdhocObject *source GT_SLOT_INIT;
    GtAdhocObject *work GT_SLOT_INIT;
    u32 src_count;
    u32 i;

    count = instr->operands[0].u;
    source_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    args = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, count);
    source = 0;
    gt_holder_copy(&source, source_slot);
    if (source == 0)
        gt_assert_fail("HObject");
    if (!GT_LOAD_FN(GtFn_GtAdhocValueVtbl_has_array, GT_LOAD_P(const GtAdhocValueVtbl, source->vtbl)->has_array)(source)) {
        work = 0;
        gt_array_holder_new((GT_PTR32(GtAdhocObject) *) &work, 1);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_set, GT_LOAD_P(const GtAdhocValueVtbl, work->vtbl)->array_set)(work, 0, source_slot);
        gt_holder_assign(&source, work);
        gt_holder_release(&work);
    }
    src_count = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_count, GT_LOAD_P(const GtAdhocValueVtbl, source->vtbl)->array_count)(source);
    if (((s32) count) > 0) {
        if (count == src_count) {
            for (i = 0; ((s32) i) < ((s32) count); i++)
                assign_element(GT_LOAD_P(GtAdhocObject, args[i]), source, i);
        } else if (((s32) src_count) < ((s32) count)) {
            for (i = 0; ((s32) i) < ((s32) src_count); i++)
                assign_element(GT_LOAD_P(GtAdhocObject, args[i]), source, i);
            for (i = src_count; ((s32) i) < ((s32) count); i++)
                assign_nil(GT_LOAD_P(GtAdhocObject, args[i]));
        } else {
            u32 rest_count;
            GtAdhocObject *rest GT_SLOT_INIT;

            for (i = 0; ((s32) (i + 1)) < ((s32) count); i++)
                assign_element(GT_LOAD_P(GtAdhocObject, args[i]), source, i);
            rest_count = src_count - (count - 1);
            rest = 0;
            gt_array_holder_new((GT_PTR32(GtAdhocObject) *) &rest, rest_count);
            for (i = 0; ((s32) i) < ((s32) rest_count); i++) {
                GtAdhocObject *tmp GT_SLOT_INIT;

                tmp = 0;
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_get, GT_LOAD_P(const GtAdhocValueVtbl, source->vtbl)->array_get)(&tmp, source, (count - 1) + i);
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_set, GT_LOAD_P(const GtAdhocValueVtbl, rest->vtbl)->array_set)(rest, i, &tmp);
                gt_holder_release(&tmp);
            }
            if (GT_LOAD_P(GtAdhocObject, args[(s32) (count - 1)]) == 0)
                gt_assert_fail("HObject");
            GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, GT_LOAD_P(GtAdhocObject, args[(s32) (count - 1)])->vtbl)->assign_from)(GT_LOAD_P(GtAdhocObject, args[(s32) (count - 1)]), &rest);
            gt_holder_release(&rest);
        }
    }
    adhoc_stack_push(f, &source);
    return gt_holder_release(&source);
}
