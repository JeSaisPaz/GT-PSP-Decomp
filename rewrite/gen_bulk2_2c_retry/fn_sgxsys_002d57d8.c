/* GT PSP EBOOT 0x002d57d8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_sgxsys_002d57d8(u32 value)
{
  u32 word;
  word = gen_data_0053c5e4;
  if (value < 3)
  {
    if (gen_data_0053c5e4 != value)
    {
      gen_data_0053c5e4 = value;
      gen_callee_125491_002de160();
    }
  }
  else
    if ((gen_data_004dbb3c & 1) == 0)
  {
    word = 0xffffffff;
  }
  else
  {
    gen_callee_d0f46b_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048c85c, 0x43c, gen_str_0048ca18, value);
    word = 0xffffffff;
  }
  return word;
}
