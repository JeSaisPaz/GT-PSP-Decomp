/* GT PSP EBOOT 0x002d7278 - leaf helper */
#include "p2r2_b11_00.h"
void *fn_sgxres_002d7278(s32 value, s32 value2)
{
  LocalView_p2r2_b11_00_002d7278_tmp *aux_ptr;
  LocalView_p2r2_b11_00_002d7278_tmp *word;
  if (((value < 0) || (((s32) (gen_data_0053c630 + (-1))) < ((s32) value))) || ((word = (LocalView_p2r2_b11_00_002d7278_tmp *) (GT_LOAD_P(void, gen_ptr_0053c62c) + (value * 0x1a8)), (word->u32_c & 1) == 0)))
  {
    if ((value2 == 0) || ((gen_data_004dbb3c & 2) == 0))
    {
      word = 0;
    }
    else
    {
      fn_str_s_s_d_s_8548_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048cd44, 0xa6, gen_str_0048cd50, value2, value);
      word = 0;
    }
  }
  return word;
}
