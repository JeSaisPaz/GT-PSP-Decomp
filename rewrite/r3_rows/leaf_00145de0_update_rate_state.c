/* GT PSP EBOOT 0x00145DE0 - advance the rate state at car +0x594 / +0x598. */
#include "r3_rows.h"

void leaf_00145de0_update_rate_state(R3CarHolder *self, u32 flag)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  float rate;
  float damping;
  float old_594;
  float old_598;
  float step;
  float dt;
  float new_598;
  rate = ((flag & 0xFFu) != 0u) ? (r3b_bitsf(0x42C80000u)) : (r3b_bitsf(0x447A0000u));
  damping = ((flag & 0xFFu) != 0u) ? (r3b_bitsf(0x41A00000u)) : (r3b_bitsf(0x42480000u));
  old_594 = car->value_594;
  old_598 = car->value_598;
  step = gt_fpu_mul(rate, gt_fpu_sub(gt_fpu_cvt_s_w((s32) car->half_58E), old_594));
  step = gt_fpu_sub(step, gt_fpu_mul(damping, old_598));
  dt = r3_fn_0015149c(self);
  new_598 = gt_fpu_add(car->value_598, gt_fpu_mul(step, dt));
  car->value_598 = new_598;
  car->value_594 = gt_fpu_add(car->value_594, gt_fpu_mul(dt, new_598));
}


