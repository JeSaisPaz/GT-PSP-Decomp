/* GT PSP EBOOT 0x0037371c - leaf helper */
#include "gen_bulk2_33_i.h"

u32 fn_str_usersbrk_0037371c(s32 value)
{
  u32 fvalue;
  u32 state;
  if ((gen_data_0056ed00 == 0) && ((gen_data_0056ed08 = gen_callee_00476968(2, gen_str_00492bcc, 3, 0x10000, 0x1000), 0 < gen_data_0056ed08)))
  {
    gen_data_0056ecfc = gen_callee_00476970(gen_data_0056ed08);
    gen_data_0056ed04 = gen_data_0056ecfc + 0x10000;
    gen_data_0056ed00 = gen_data_0056ecfc;
  }
  if (gen_data_0056ed00 == 0)
  {
    fvalue = 0xffffffff;
  }
  else
  {
    state = gen_data_0056ecfc + value;
    fvalue = 0xffffffff;
    if ((gen_data_0056ed00 <= state) && (state <= gen_data_0056ed04))
    {
      fvalue = gen_data_0056ecfc;
      gen_data_0056ecfc = state;
    }
  }
  return fvalue;
}
