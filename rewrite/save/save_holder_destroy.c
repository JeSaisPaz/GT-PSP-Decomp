/* 0x002C7500: release a save util holder pair. */
#include "save.h"

void save_holder_destroy(GtSaveUtilWrapper *obj)
{
    /* Match the original 0x10 frame: lock wait records a callee stack pointer in the lock. */
    volatile u32 pad[2] __attribute__((unused));
    GT_PTR32(GtSaveThread) *pair = (GT_PTR32(GtSaveThread) *)obj;
    GtHObject *h;

    pad[0] = (obj != 0);
    pad[1] = 0;
    save_thread_lock_wait_ptr(pair);
    h = (GtHObject *)GT_LOAD_P(GtSaveThread, pair[1]);
    if (h != 0) {
        GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_00, GT_LOAD_P(const GtHObjectVtbl, h->vtbl)->slot_00)(h, GT_LOAD_P(GtSaveThread, pair[0]), 0, 0.0f);
        GT_STORE_P(pair[0], 0);
        GT_STORE_P(pair[1], 0);
    }
}
