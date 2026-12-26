/* GT PSP EBOOT 0x00138320 - gear level from record+0x1360 and the 100/1000 scaled setup bytes. */
#include "r3_leaves.h"

void leaf_00138320_gear_level_limits(R3LeafRecHolder *self, u32 *flag, u32 *a, u32 *b, u32 *c)
{
  R3CarSpec *record = GT_LOAD_P(R3CarSpec, self->record);
  const u32 flag_value = r3_global_0056550c;
  const float scaled = gt_fpu_div(r3_mul(record->value_1360, r3_bits_f32(0x3F8CCCCDu)), r3_bits_f32(0x41B1C71Du));
  s32 level = (s32) (((u32) r3_trunc_f32(scaled)) + 1u);
  u32 n;
  if (level > 4)
    level = 4;
  if (level < 2)
    level = 2;
  n = (u32) level;
  *flag = flag_value;
  *a = (flag_value != 0u) ? (n * 50u) : (n * 80u);
  *b = ((u32) record->byte_140C) * 100u;
  *c = ((u32) record->byte_140D) * 1000u;
}

