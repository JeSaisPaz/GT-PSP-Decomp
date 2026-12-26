/* GT PSP EBOOT 0x000b0cf4 - initialise large record object */
#include "r2_rem_ops.h"
void r2_rem_000b0cf4_op(R2RemB0CObject *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004bf1b8);
    self->f_4 = 0;
    self->f_8 = 0;
    self->f_c = 0;
    self->f_10 = 0;
    self->f_14 = 0xffffffffu;
    self->f_18 = 0;
    self->f_1c = 0;
    self->f_20 = 0;
    self->f_24 = 0;
    self->f_28 = 0;
    self->f_2c = 0;
    self->f_30 = 0;
    self->f_34 = 0;
    self->f_38 = 0;
    self->body_260.rows_304[0].field_40 = 0;
    self->body_260.rows_304[1].field_40 = 0;
    self->body_260.rows_304[2].field_40 = 0;
    self->body_260.field_188 = 0;
    r2_ext_call_000b1d24(&self->body_260, &self->body_260.rows_304[3], -1, -1);
    self->body_260.field_198 = 0;
    self->body_260.field_18c = 0;
    self->f_3fc = 0;
    return;
}
