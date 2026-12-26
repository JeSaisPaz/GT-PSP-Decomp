/* 0x002C75BC: duplicate holder destructor (verified in EBOOT bytes). */
#include "save.h"

void save_holder_destroy_alt(GtSaveUtilWrapper *obj)
{
    GT_PTR32(GtSaveThread) *pair = (GT_PTR32(GtSaveThread) *)obj;
    GtHObject *h = (GtHObject *)GT_LOAD_P(GtSaveThread, pair[1]);
    save_thread_lock_wait_ptr(pair);
    if (h != 0) {
        GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_00, GT_LOAD_P(const GtHObjectVtbl, h->vtbl)->slot_00)(h, GT_LOAD_P(GtSaveThread, pair[0]), 0, 0.0f);
        GT_STORE_P(pair[0], 0);
        GT_STORE_P(pair[1], 0);
    }
}
