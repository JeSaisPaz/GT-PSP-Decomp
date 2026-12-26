/* 0x002C7168: GtSaveThread constructor. */
#include "save.h"

void save_thread_ctor(GtSaveThread *self)
{
    FUN_002bbd0c(self, gt_save_ref_holder_00573204, gt_save_ref_holder_005731d0);
    GT_STORE_P(self->vtbl , gt_save_thread_vtbl_004d2970);
    FUN_00324d34(&self->lock);
    self->result = 0;
    self->init_pending = 0;
    self->busy = 0;
}
