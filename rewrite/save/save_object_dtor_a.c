/* GT PSP EBOOT 0x002195F8 - wrapper destructor A. */
#include "save.h"

u32 save_object_dtor_a(void *obj)
{
    GtSaveUtilWrapper *w = (GtSaveUtilWrapper *)obj;
    GtHObject *h = (GtHObject *)GT_LOAD_P(const void, w->ref_obj);

    GT_STORE_P(w->vtbl , gt_save_object_vtbl_004cca28);
    if (h != 0) {
        GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_00, GT_LOAD_P(const GtHObjectVtbl, h->vtbl)->slot_00)(h, GT_LOAD_P(GtSaveUtilInstance, w->instance), 0, 0.0f);
        GT_STORE_P(w->ref_obj , 0);
        GT_STORE_P(w->instance , 0);
    }
    return FUN_002740b0(w);
}
