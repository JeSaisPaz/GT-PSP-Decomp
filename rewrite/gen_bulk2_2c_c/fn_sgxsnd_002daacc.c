/* GT PSP EBOOT 0x002daacc - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_sgxsnd_002daacc(u32 value)
{
  u32 word;
  if (value < 0x20)
  {
    word = *((u32 *) (void *) ((u8 *) gen_arru32_0053c8a8 + (value * 4)));
  }
  else
    if ((gen_data_004dbb3c & 1) == 0)
  {
    word = 0;
  }
  else
  {
    gen_callee2_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cfe4, 0x2d4, gen_str_0048d01c, value);
    word = 0;
  }
  return word;
}
