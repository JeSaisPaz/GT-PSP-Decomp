/* GT PSP EBOOT 0x0013AEC4 - build the gear speed and load tables once. */
#include "r3_rows.h"

void leaf_0013aec4_prepare_gear_table(R3CarHolder *self)
{
  R3CarPhysics *car;
  R3CarSpec *spec;
  s32 count;
  s16 stored;
  s32 index;
  if (r3_fn_0013aca4(self) == 0u)
    return;
  car = GT_LOAD_P(R3CarPhysics, self->car);
  car->word_778 = 0u;
  car->float_77C = 1.0f;
  car->byte_781 = 0u;
  car->byte_780 = 0u;
  if (r3_fn_0013aca4(self) == 0u)
    return;
  if (r3_rows_flag_004eeaac != 0u)
    return;
  spec = GT_LOAD_P(R3CarSpec, self->spec);
  if (spec->gear_profile.kind_12 != 3u)
    return;
  count = ((s32) spec->half_170) + 1;
  stored = (s16) count;
  if (!(count < 0xD))
  {
    count = 0xC;
    stored = 0xC;
  }
  r3_rows_half_004d9f3c = (u16) stored;
  r3_rows_state_004eea7c = 0u;
  r3_rows_state_004eea4c = 0u;
  if (count >= 2)
  {
    const float sixty = r3b_bitsf(0x42700000u);
    const float two_pi = r3b_bitsf(0x40C90FDBu);
    const float gravity = r3b_bitsf(0x411CCCCDu);
    const float divisor = r3b_bitsf(0x44330CCDu);
    const float factor = r3b_bitsf(0x3F3C49BAu);
    for (index = 0; index < (count - 1); ++index)
    {
      float speed = spec->values_17C[index];
      float load = gt_fpu_div(spec->values_1DC[index], gravity);
      float value = gt_fpu_div(gt_fpu_mul(speed, sixty), two_pi);
      value = gt_fpu_mul(value, load);
      value = gt_fpu_div(value, divisor);
      value = gt_fpu_mul(value, factor);
      r3_rows_table_004eea50[index] = speed;
      r3_rows_table_004eea80[index] = value;
    }

  }
  r3_rows_flag_004eeaac = 1u;
}

