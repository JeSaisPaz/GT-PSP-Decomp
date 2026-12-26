/* GT PSP EBOOT 0x0001b5cc - collect owned car entries into an HArray. */
#include "gtgarage.h"

u32 car_collection_listup_collect(GtCarCollectionData *c, GtHValue *result, u32 want_named,
                                  u32 exclude_named)
{
    GtHValue array;
    GtHValue entry;
    GtHValue filler;
    GtHValueArray *arr;
    GtCarCollectionRecord *record;
    u32 capacity;
    u32 used;
    u32 row;
    u32 col;
    u32 kind;
    u32 id;
    u32 pass;
    u32 flags;
    s32 first;
    s32 second;
    s32 size;

    capacity = (u32)c->my_all_car_count;
    gt_harray_new_sized(&array, capacity);
    used = 0;
    for (row = 0; row < (u32)c->record_count; ++row) {
        record = GT_LOAD_P(CarCollectionRecord, c->records) + row;
        for (col = 0; col < 32; ++col) {
            kind = record->colours[col] & 0x0f;
            if (kind == 0)
                continue;
            id = record->car_id;
            pass = 1;
            if (want_named != 0) {
                flags = FUN_001287c8((u64) id);
                first = FUN_00133a60(s_copy_disable_00494f20, flags);
                second = FUN_00133a60(s_trade_disable_00495284, flags);
                pass = (first != 0 && second == 0) ? 1u : 0u;
            }
            if (exclude_named != 0) {
                flags = FUN_001287c8((u64) id);
                if (FUN_00133a60(s_copy_disable_00494f20, flags) != 0)
                    continue;
            } else if (!pass) {
                continue;
            }
            if (result != 0) {
                gt_harray_insert(&entry, (void *)result, id, 0, col, kind);
                arr = (GtHValueArray *)GT_LOAD_P(GtHObject, array.object);
                if (arr == 0)
                    gt_hvalue_throw(s_HArray_00495264);
                if (used < capacity) {
                    gt_hvalue_assign(GT_LOAD_P(GtHValue, arr->begin) + used, GT_LOAD_P(GtHObject, entry.object));
                } else {
                    if (GT_LOAD_P(GtHValue, arr->end) == GT_LOAD_P(GtHValue, arr->cap)) {
                        gt_harray_vector_insert((void *)&arr->begin, (void *)GT_LOAD_P(GtHValue, arr->end), &entry);
                    } else {
                        if (GT_LOAD_P(GtHValue, arr->end) != 0)
                            gt_harray_copy_elem((void *)GT_LOAD_P(GtHValue, arr->end), &entry);
                        GT_STORE_P(arr->end , GT_LOAD_P(GtHValue, arr->end) + 1);
                    }
                }
                gt_hvalue_release(&entry);
            }
            used++;
        }
    }
    if (result != 0) {
        arr = (GtHValueArray *)GT_LOAD_P(GtHObject, array.object);
        if (arr == 0)
            gt_hvalue_throw(s_HArray_00495264);
        gt_hvalue_undef(&filler);
        size = (s32)(GT_LOAD_P(GtHValue, arr->end) - GT_LOAD_P(GtHValue, arr->begin));
        if ((s32)used < size) {
            FUN_00381798((void *)&arr->begin, (void *)(GT_LOAD_P(GtHValue, arr->begin) + used), GT_LOAD_P(GtHValue, arr->end));
        } else {
            gt_harray_vector_fill((void *)&arr->begin, (void *)GT_LOAD_P(GtHValue, arr->end), used - (u32)size, &filler);
        }
        gt_hvalue_release(&filler);
        gt_hvalue_assign(result, GT_LOAD_P(GtHObject, array.object));
    }
    gt_hvalue_release(&array);
    return used;
}
