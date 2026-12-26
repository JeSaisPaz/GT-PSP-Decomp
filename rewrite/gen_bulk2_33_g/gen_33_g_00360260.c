/* GT PSP EBOOT 0x00360260 - leaf helper */
#include "gen_bulk2_33_g.h"

s32 gen_33_g_00360260(void)
{
  u32 result;
  s8 state;
  if (gen_u8_0056e1c4 == '\0')
  {
    result = gen_callee_00476888();
    state = gen_u8_0056e1c5 + '\x01';
    gen_u8_0056e1c5 = state;
    if (state == '\x01')
    {
      gen_callee_004768a8(result);
      gen_callee_003601d0();
      gen_u8_0056e1c4 = state;
      return gen_callee_00476ac8(gen_data_0056e1b8, 1, 0);
    }
    gen_callee_004768a8(result);
    while ((gen_u8_0056e1c4 == '\0') && ((gen_callee2_00476988(100), gen_u8_0056e1c4 == '\0')))
    {
      gen_callee_00476988(100);
    }

  }
  return gen_callee_00476ac8(gen_data_0056e1b8, 1, 0);
}
