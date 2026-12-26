/* 0x002C7360: duplicate GtSaveThread constructor (verified in EBOOT bytes). */
#include "save.h"

void save_thread_ctor_alt(GtSaveThread *s)
{
    FUN_002bbd0c(s, gt_save_ref_holder_00573204, gt_save_ref_holder_005731d0);
    GT_STORE_P(s->vtbl , gt_save_thread_vtbl_004d2970);
    FUN_00324d34(&s->lock);
    s->result = 0;
    s->init_pending = 0;
    s->busy = 0;
}
