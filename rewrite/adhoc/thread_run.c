/* GT PSP EBOOT 0x0025ff1c - run a thread until it yields/finishes or control empties. */
#include "adhoc.h"

u32 adhoc_thread_run(GtAdhocThread *f, u32 limit)
{
    GT_PTR32(GtAdhocObject) *slot;
    GtAdhocObject *prev;
    u32 result;
    u32 state;

    slot = (GT_PTR32(GtAdhocObject) *)(void *)GT_LOAD_P(void, f->field_20);
    prev = GT_LOAD_P(GtAdhocObject, *slot);
    if (prev != 0)
        gt_obj_retain_weak(prev);
    if (GT_LOAD_P(GtAdhocObject, f->field_1c) != 0)
        gt_obj_release_weak(GT_LOAD_P(GtAdhocObject, f->field_1c));
    GT_STORE_P(f->field_1c , prev);
    GT_STORE_P(*slot, (GtAdhocObject *)(void *)f);
    for (;;) {
        if ((u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) <= limit) {
            result = f->state;
            break;
        }
        state = adhoc_vm_step(f, limit);
        f->state = state;
        if (state == 2) {
            result = 2;
            break;
        }
    }
    GT_STORE_P(*slot, prev);
    if (GT_LOAD_P(GtAdhocObject, f->field_1c) == 0) {
        GT_STORE_P(f->field_1c , 0);
    } else {
        gt_obj_release_weak(GT_LOAD_P(GtAdhocObject, f->field_1c));
        GT_STORE_P(f->field_1c , 0);
    }
    return result;
}
