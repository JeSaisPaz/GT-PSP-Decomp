/* 0x002C76A0: allocate and register a save thread singleton. */
#include "save.h"

void save_thread_create_b(GT_PTR32(void) *out)
{
    GtSaveThread *s = FUN_0035e344(0x98u);
    save_thread_ctor(s);
    GT_STORE_P(out[0], s);
    if (gt_save_ref_state_005731c8 == 0 && FUN_0036041c(&gt_save_ref_state_005731c8) != 0) {
        GT_STORE_P(gt_save_holder_vtbl_00573238 , gt_save_thread_vtbl_004d29e8);
        FUN_00360494(&gt_save_ref_state_005731c8);
    }
    GT_STORE_P(out[1], (void *)&gt_save_holder_vtbl_00573238);
}
