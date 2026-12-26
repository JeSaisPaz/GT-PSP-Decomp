/* GT PSP EBOOT 0x002db54c - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_sgxsnd_002db54c(s32 value, void *value2, u32 value3)
{
  GenFrame_002db54c frame;
  s32 state;
  u32 result;
  frame.f_20 = value;
  if (value < 0)
  {
    state = gen_callee_002d8764(value2, &frame.f_20, &frame.f_1c, &frame.f_18, &frame.f_14);
  }
  else
  {
    state = gen_callee_002d84e0(value, value2, &frame.f_1c, &frame.f_18, &frame.f_14);
  }
  if (state == 0)
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      result = 0xfffffffe;
    }
    else
    {
      gen_callee4_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0x49d, gen_str_0048d114, value2);
      result = 0xfffffffe;
    }
  }
  else
  {
    result = gen_callee2_002daba0(frame.f_1c, frame.f_20, frame.f_18, frame.f_14, value3, value2);
  }
  return result;
}
