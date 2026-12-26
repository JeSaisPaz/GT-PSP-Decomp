/* GT PSP EBOOT 0x002db39c - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_sgxsnd_002db39c(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_002db39c frame;
  s32 state;
  u32 result;
  state = gen_callee2_002d7f4c(value, value2, frame.f_30);
  if ((state == 0) || (frame.f_30[0] < 1))
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      result = 0xfffffffe;
    }
    else
    {
      gen_callee3_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0x46f, gen_str_0048d0cc, value, value2, value3);
      result = 0xfffffffe;
    }
  }
  else
  {
    result = gen_callee_002daba0(1, value, value2, value3, value4, 0);
  }
  return result;
}
