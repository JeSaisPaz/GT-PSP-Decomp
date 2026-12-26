/* GT PSP EBOOT 0x0013A0A4 - copy the car's first frame vectors into wheel config 0. */
#include "r3_batch.h"

void leaf_0013a0a4_set_wheel_vectors(R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  R3WheelConfig *wheel = r3_fn_00138780(self, 0u);
  float half = 0.5f;
  float negated = r3b_neg(car->value_14);
  float shifted = gt_fpu_add(car->value_18, half);
  wheel->value_00 = car->value_10;
  wheel->value_08 = negated;
  wheel->value_04 = shifted;
}

