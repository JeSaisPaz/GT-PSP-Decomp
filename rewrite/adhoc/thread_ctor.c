/* GT PSP EBOOT 0x0025e9fc - construct a thread (VM frame) object. */
#include "adhoc.h"

void adhoc_thread_ctor(GtAdhocThread *self)
{
    gt_hvalue_base_ctor(self);
    GT_STORE_P(self->vtbl , &gt_thread_vtable_004c7980);
    GT_STORE_P(self->field_14 , 0);
    self->line = 0;
    GT_STORE_P(self->field_1c , 0);
    GT_STORE_P(self->field_20 , gt_thread_shared_258b28());
    GT_STORE_P(self->control_begin , 0);
    GT_STORE_P(self->control_end , 0);
    GT_STORE_P(self->control_cap , 0);
    GT_STORE_P(self->scope , 0);
    GT_STORE_P(self->code , 0);
    GT_STORE_P(self->pc , 0);
    GT_STORE_P(self->stack , gt_vstack_new_26e818(0, 0, 0, 1));
    self->call_depth = 0;
    self->field_44 = 0;
    self->base_pc = 0;
    gt_holder_init_empty(&self->result);
    self->state = 0;
    gt_holder_copy_257ab8(&self->exception, &gt_holder_null_004f2ed8);
    self->debug_flag = gt_global_debug_flag_004fb20c;
    gt_vector_reserve_ctrl(&self->control_begin, 10);
}
