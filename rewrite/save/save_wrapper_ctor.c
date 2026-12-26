/* GT PSP EBOOT 0x0021AA50 - MSaveDataUtilPSP wrapper constructor. */
#include "save.h"

void save_wrapper_ctor(GtSaveUtilWrapper *obj)
{
    GtSaveUtilInstance *inst;

    FUN_00272acc(obj);
    GT_STORE_P(obj->vtbl , gt_save_object_vtbl_004cca28);
    inst = FUN_0035e344(0x60C);
    save_thread_create_b((GT_PTR32(void) *)inst);
    inst->need_size_kb = 0;
    GT_STORE_P(obj->instance , inst);
    if (gt_save_wrapper_ref_flag_00573128 == 0 &&
        FUN_0036041c(&gt_save_wrapper_ref_flag_00573128) != 0) {
        GT_STORE_P(gt_save_wrapper_ref_vtbl_00573130 , gt_save_wrapper_ref_vtbl_004ccdb8);
        FUN_00360494(&gt_save_wrapper_ref_flag_00573128);
    }
    GT_STORE_P(obj->ref_obj , &gt_save_wrapper_ref_vtbl_00573130);
}
