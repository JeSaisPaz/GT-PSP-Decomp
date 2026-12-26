/* GT PSP EBOOT 0x00143AA0 - owner float +0x778 over the table float at 0x08CF2EC4. */
#include "r3_batch.h"

float batch_00143aa0_division_by_table(R3CarHolder *self)
{
  return gt_fpu_div(GT_LOAD_P(R3CarPhysics, self->car)->float_778, r3b_data_004eeec4);
}

