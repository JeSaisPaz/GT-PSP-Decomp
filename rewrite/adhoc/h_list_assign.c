/* GT PSP EBOOT 0x0041e1b0 - LIST_ASSIGN handler. */
#include "adhoc.h"

static void list_assign_element(GtAdhocObject *target, GtAdhocObject *source, u32 index)
{
    GtAdhocObject *tmp GT_SLOT_INIT;

    if (target == 0)
        return;
    tmp = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_get, GT_LOAD_P(const GtAdhocValueVtbl, source->vtbl)->array_get)(&tmp, source, index);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->assign_from)(target, &tmp);
    gt_holder_release(&tmp);
}

static void list_assign_nil(GtAdhocObject *target)
{
    GtAdhocObject *nil GT_SLOT_INIT;

    if (target == 0)
        return;
    nil = 0;
    gt_holder_init_empty(&nil);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->assign_from)(target, &nil);
    gt_holder_release(&nil);
}

u32 adhoc_exec_list_assign(GtAdhocInstr *instr, GtAdhocThread *f)
{
    u32 count;
    u8 has_rest;
    GT_PTR32(GtAdhocObject) *args;
    GT_PTR32(GtAdhocObject) *source_slot;
    GtAdhocObject *source GT_SLOT_INIT;
    GtAdhocObject *work GT_SLOT_INIT;
    u32 src_count;
    u32 i;

    count = instr->operands[0].u;
    has_rest = (u8)instr->operands[1].u;
    args = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, count);
    source_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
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
    if (src_count >= count) {
        for (i = 0; i + 1 < count; i++)
            list_assign_element(GT_LOAD_P(GtAdhocObject, args[i]), source, i);
        if (count > 0 && GT_LOAD_P(GtAdhocObject, args[(s32) (count - 1)]) != 0) {
            GtAdhocObject *last;

            last = GT_LOAD_P(GtAdhocObject, args[(s32) (count - 1)]);
            if (has_rest) {
                u32 rest_count;
                GtAdhocObject *rest GT_SLOT_INIT;

                rest_count = src_count - (count - 1);
                rest = 0;
                gt_array_holder_new((GT_PTR32(GtAdhocObject) *) &rest, rest_count);
                for (i = 0; i < rest_count; i++) {
                    GtAdhocObject *tmp GT_SLOT_INIT;

                    GtAdhocArray *rest_array;
                    GT_PTR32(GtAdhocObject) *rest_slot;

                    tmp = 0;
                    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_get, GT_LOAD_P(const GtAdhocValueVtbl, source->vtbl)->array_get)(&tmp, source, (count - 1) + i);
                    rest_array = (GtAdhocArray *) (void *) rest;
                    rest_slot = &GT_LOAD_P(GT_PTR32(GtAdhocObject), rest_array->begin)[i];
                    if ((void *) rest_slot != (void *) &tmp)
                        gt_holder_assign(rest_slot, tmp);
                    gt_holder_release(&tmp);
                }
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, last->vtbl)->assign_from)(last, &rest);
                gt_holder_release(&rest);
            } else {
                GtAdhocObject *tmp GT_SLOT_INIT;

                tmp = 0;
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_get, GT_LOAD_P(const GtAdhocValueVtbl, source->vtbl)->array_get)(&tmp, source, count - 1);
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, last->vtbl)->assign_from)(last, &tmp);
                gt_holder_release(&tmp);
            }
        }
    } else {
        for (i = 0; i < src_count; i++)
            list_assign_element(GT_LOAD_P(GtAdhocObject, args[i]), source, i);
        for (i = src_count; i + 1 < count; i++)
            list_assign_nil(GT_LOAD_P(GtAdhocObject, args[i]));
        if (count > 0 && GT_LOAD_P(GtAdhocObject, args[(s32) (count - 1)]) != 0) {
            GtAdhocObject *last;

            last = GT_LOAD_P(GtAdhocObject, args[(s32) (count - 1)]);
            if (has_rest) {
                GtAdhocObject *rest GT_SLOT_INIT;

                rest = 0;
                gt_array_holder_new_empty((GT_PTR32(GtAdhocObject) *) &rest);
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, last->vtbl)->assign_from)(last, &rest);
                gt_holder_release(&rest);
            } else {
                list_assign_nil(last);
            }
        }
    }
    adhoc_stack_push(f, &source);
    return gt_holder_release(&source);
}
