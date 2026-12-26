/* GT PSP EBOOT 0x0032e7ac - leaf helper */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_0032e7ac(u32 value, s32 value2)
{
  s32 state;
  if (gen_data_00565168 != ((u32) value2))
  {
    gen_callee_0032e4cc(gt_ptr_from_u32(value));
    if (value2 == 0)
    {
      gen_callee_00329bf0(gen_data_004dcc80);
    }
    else
    {
      if (value2 == 1)
      {
        state = gen_callee_0032e2cc(value);
        if (state == 0)
        {
          return 0;
        }
      }
      else
        if ((value2 == 2) && ((state = gen_callee_0032e65c(value), state == 0)))
      {
        return 0;
      }
      state = gen_callee_00329c70();
      if (((s32) (((u32) state))) < ((s32) gen_data_004dcc80))
      {
        state = gen_data_004dcc80;
      }
      gen_data_004dcc80 = state;
      gen_callee_00329bf0(0xde);
      gen_data_00565168 = value2;
    }
  }
  return 1;
}
