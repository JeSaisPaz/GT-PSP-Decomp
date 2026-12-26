/* GT PSP EBOOT 0x002daa5c - leaf helper */
#include "gen_bulk2_2c_c.h"

void fn_sgxsnd_002daa5c(u32 value, u32 value2)
{
  if (value < 0x20)
  {
    gen_arru32_0053c8a8[value] = value2;
  }
  else
    if ((gen_data_004dbb3c & 1) != 0)
  {
    gen_callee2_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0x2c9, gen_str_0048d01c, value);
  }
  return;
}
