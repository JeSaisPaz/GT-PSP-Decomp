/* GT PSP EBOOT 0x0014B0AC - convert and clamp steering angle into car +0x520. */
#include "r3_rows.h"

void leaf_0014b0ac_apply_steer(R3CarHolder *self, float angle)
{
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  float limit = spec->value_78;
  angle = gt_fpu_mul(angle, r3b_bitsf(0x3C8EFA35u));
  if (angle < r3b_neg(limit))
    angle = r3b_neg(limit);
  else
    if (limit < angle)
    angle = limit;
  r3_fn_001527c0(self);
  car->value_520 = angle;
  r3_fn_0014a9c0(self);
}

