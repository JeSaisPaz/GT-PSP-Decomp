/* GT PSP EBOOT 0x00145984 - reset owner fields, copy kept setup level, set scaled thresholds. */
#include "r3_leaves.h"

void leaf_00145984_state_level_thresholds(R3LeafStateSetup *self, u32 keep_level)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->owner);
  R3CarSpec *setup = GT_LOAD_P(R3CarSpec, self->setup);
  float level = 0.0f;
  float scaled;
  car->boost_on_5C1 = 1u;
  car->ticks_5C4 = 0u;
  car->timer_5C2 = 0u;
  car->value_5C8 = 0.0f;
  car->value_5CC = 0.0f;
  if (keep_level != 0u)
    level = gt_fpu_cvt_s_w((s32) setup->boost_13E3);
  car->level_5D4 = level;
  car->level_5D0 = level;
  scaled = r3_mul(car->level_5D4, r3_bits_f32(0x3F3D70A4u));
  car->threshold_5D8 = gt_fpu_add(scaled, setup->value_68);
  car->threshold_5DC = gt_fpu_add(scaled, setup->value_6C);
}

