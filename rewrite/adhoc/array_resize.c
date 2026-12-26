/* GT PSP EBOOT 0x0029705c - Array.resize native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_array_resize(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                        u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *array_holder GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocObject *nil GT_SLOT_INIT;
    GtAdhocArray *array;
    u32 wanted;
    s32 size;

    if (argc == 0u) {
        array_holder = 0;
        adhoc_as_class_00294674(&array_holder, self);
        if (array_holder == 0)
            gt_assert_fail(s_HArray_004ae3cc);
        array = (GtAdhocArray *)(void *)array_holder;
        size = (s32)(GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end) - GT_LOAD_P(GT_PTR32(GtAdhocObject), array->begin));
        gt_ad_hoc_return_int(result, (u32)size);
        gt_holder_release(&array_holder);
        return;
    }
    if (argc != 1u)
        return;
    array_holder = 0;
    adhoc_as_class_00294674(&array_holder, self);
    if (array_holder == 0)
        gt_assert_fail(s_HArray_004ae3cc);
    array = (GtAdhocArray *)(void *)array_holder;
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004ae328);
    wanted = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    nil = 0;
    gt_holder_init_empty(&nil);
    size = (s32)(GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end) - GT_LOAD_P(GT_PTR32(GtAdhocObject), array->begin));
    if (wanted < (u32)size)
        gt_vector_erase_holder_00381798(&array->begin, GT_LOAD_P(GT_PTR32(GtAdhocObject), array->begin) + wanted, GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end));
    else
        gt_vector_fill_insert_holder_00381f30(&array->begin, GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end),
                                              wanted - (u32)size, &nil);
    gt_holder_release(&nil);
    gt_holder_release(&array_holder);
}
