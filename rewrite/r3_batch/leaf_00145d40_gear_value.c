/* GT PSP EBOOT 0x00145D40 - blend the car +0x5FC/+0x600 values by the spec gear mode. */
#include "r3_batch.h"

float leaf_00145d40_gear_value(R3CarHolder *self)
{
  R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
  R3GearProfile *gear = &GT_LOAD_P(R3CarSpec, self->spec)->gear_profile;
  switch (gear->mode_00)
  {
    case 0:

    case 4:

    case 5:

    case 6:

    case 7:
      return owner->value_600;

    case 1:

    case 2:

    case 9:

    case 0xB:
      return owner->value_5FC;

    case 3:

    case 10:
      return gt_fpu_mul(gt_fpu_add(owner->value_5FC, owner->value_600), 0.5f);

    case 8:
      return gt_fpu_add(owner->value_600, gt_fpu_mul(gear->value_08, gt_fpu_sub(owner->value_5FC, owner->value_600)));

    default:
      return 0.0f;

  }

}

