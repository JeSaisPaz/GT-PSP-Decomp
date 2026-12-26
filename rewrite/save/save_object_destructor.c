/* GT PSP EBOOT 0x002196B8 - wrapper destructor and free. */
#include "save.h"

void save_object_destructor(void *obj, u32 value2, u32 value3)
{
  (void) value2;
    /* Match the original 0x10 frame: inner holder calls leak caller stack addresses. */
    volatile u32 pad[2] __attribute__((unused));
    GtSaveUtilWrapper *w = (GtSaveUtilWrapper *)obj;
    GtHObject *h = (GtHObject *)GT_LOAD_P(const void, w->ref_obj);

    pad[0] = (obj != 0);
    pad[1] = 0;
    GT_STORE_P(w->vtbl , gt_save_object_vtbl_004cca28);
    if (h != 0) {
        GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_00, GT_LOAD_P(const GtHObjectVtbl, h->vtbl)->slot_00)(h, GT_LOAD_P(GtSaveUtilInstance, w->instance), gt_ptr_from_u32(value3), 0.0f);
        GT_STORE_P(w->ref_obj , 0);
        GT_STORE_P(w->instance , 0);
    }
    FUN_002740b0(w);
    FUN_00331254(w, 0x1C, 4);
    return;
}
