/* GT PSP EBOOT 0x001460DC - gear-indexed positive scale from the car and spec gear profile. */
#include "r3_batch.h"

float batch_001460dc_gear_scale(R3CarHolder *self)
{
  R3GearProfile *table = &GT_LOAD_P(R3CarSpec, self->spec)->gear_profile;
  float scale = r3_fn_00145d40(self);
  u32 index = GT_LOAD_P(R3CarPhysics, self->car)->gear_5F8;
  float value;
  if ((leaf_00157bb4_is_byte11_two(table) != 0u) && (((s32) index) > 1))
    index = 1u;
  value = gt_fpu_mul(scale, GT_LOAD_P(R3CarSpec, self->spec)->values_2C8[index]);
  if (value <= 0.0f)
    value = 0.0f;
  return value;
}

