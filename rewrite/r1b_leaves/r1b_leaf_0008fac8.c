/* GT PSP EBOOT 0x0008fac8 - clear display record fields */
#include "r1b_leaves.h"

void display_record_clear_0008fac8(R1bDisplayRecord *self)
{
    self->field_120 = 0;
    self->field_00 = 0;
    self->field_02 = 0;
    self->field_08 = 0;
    self->field_0c = 0;
    self->field_0e = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_138 = 0;
    self->field_139 = 0;
    self->field_124 = 0;
    self->tail_143[0] = 0;
    self->tail_143[1] = 0;
    self->tail_143[2] = 0;
    self->tail_143[3] = 0;
    self->tail_143[4] = 0;
}
