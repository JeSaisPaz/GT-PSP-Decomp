/* GT PSP EBOOT 0x00061f7c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00061f7c(GenObj_front_06_arg0_344df7 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenFrame_00061f7c frame;
  u32 result;
  s32 state;
  GenObj_front_06_00061f7c_tmp3 *entry;
  GenObj_front_06_00061f7c_ptr *entry2;
  s32 offset;
  entry2 = (void *) frame.f_20;
  if (value->f_4 != 0)
  {
    value->f_24 = value2;
    result = gen_callee_92c981_00127b04(gt_ptr_from_u32(*((u32 *) (((void *) value) + 4))));
    state = gen_callee_181d5d_000f4ee8(value->f_c, result, frame.f_20, 4);
    if (0 < state)
    {
      offset = 0;
      do
      {
        entry = GT_LOAD_P(GenObj_front_06_00061f7c_tmp3, entry2->f_0);
        offset = offset + 1;
        entry2 = ((void *) entry2) + 4;
        entry->f_b = value2;
      }
      while (state != offset);
    }
  }
  return;
}
