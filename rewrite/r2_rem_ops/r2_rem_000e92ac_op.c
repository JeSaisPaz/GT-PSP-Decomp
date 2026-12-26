/* GT PSP EBOOT 0x000e92ac - tear down listener object */
#include "r2_rem_ops.h"
void r2_rem_000e92ac_op(R2RemTeardownObject *self)
{
    R2RemListener *listener;
    GT_STORE_P(self->vtable_0 , r2_data_004bf970);
    if (GT_LOAD_P(void, self->object_120) != 0) {
        r2_ext_ptr_00360654(GT_LOAD_P(void, self->object_120));
    }
    if (GT_LOAD_P(void, self->object_544) != 0) {
        r2_ext_ptr_00360654(GT_LOAD_P(void, self->object_544));
    }
    if (GT_LOAD_P(void, self->object_118) == 0) {
        listener = GT_LOAD_P(R2RemListener, self->listener_114);
    } else {
        r2_ext_000eb034(GT_LOAD_P(void, self->object_118));
        r2_ext_ptr_00360654(GT_LOAD_P(void, self->object_118));
        listener = GT_LOAD_P(R2RemListener, self->listener_114);
    }
    if (listener != 0) {
        GT_LOAD_FN(GtFn_R2RemListenerVtbl_f_4, GT_LOAD_P(R2RemListenerVtbl, listener->vtable)->f_4)(listener);
    }
    if (GT_LOAD_P(void, self->object_ac) != 0) {
        r2_ext_obj_000eb428(GT_LOAD_P(void, self->object_ac));
        r2_ext_ptr_00360654(GT_LOAD_P(void, self->object_ac));
    }
    r2_ext_00324dc4(&self->lock_1c8);
    r2_ext_00324dc4(&self->lock_ec);
    r2_ext_00324dc4(&self->lock_c4);
    r2_ext_ptr_00360654(self);
    return;
}
