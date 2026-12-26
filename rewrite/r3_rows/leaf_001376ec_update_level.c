/* GT PSP EBOOT 0x001376EC - update the selected level mode when the new value is higher. */
#include "r3_rows.h"

void leaf_001376ec_update_level(R3CarHolder *self, u32 mode, u32 byte_arg, float input)
{
  R3CarPhysics *state = GT_LOAD_P(R3CarPhysics, self->car);
  float level = 0.0f;
  u32 clamp = 1u;
  if (mode == 0xFFFFFFFFu)
    return;
  if ((mode == 0u) || (mode == 1u))
  {
    level = gt_fpu_div(input, 10000.0f);
  }
  else
    if (mode == 2u)
  {
    level = gt_fpu_div(input, 50.0f);
    if (level < 0.0f)
      level = r3b_neg(level);
    if (level < 0.2f)
    {
      level = 0.2f;
      clamp = 0u;
    }
  }
  if (clamp != 0u)
  {
    if (1.0f < level)
      level = 1.0f;
    else
      if (level < 0.2f)
      level = 0.0f;
    if ((mode == 0u) && (r3_fn_00149050(GT_LOAD_P(struct R3RaceGroup, self->group_00)) != 0u))
      level = gt_fpu_mul(level, 0.5f);
  }
  if (state->value_740 < level)
  {
    state->level_sub_749 = (s8) ((u8) byte_arg);
    state->value_740 = level;
    state->level_kind_748 = (s8) ((u8) mode);
  }
}

