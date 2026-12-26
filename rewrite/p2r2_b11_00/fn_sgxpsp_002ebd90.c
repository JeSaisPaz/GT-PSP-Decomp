/* GT PSP EBOOT 0x002ebd90 - leaf helper */
#include "p2r2_b11_00.h"
void *fn_sgxpsp_002ebd90(s32 value, s32 value2)
{
  LocalView_p2r2_b11_00_002ebd90_tmp *aux_ptr;
  LocalView_p2r2_b11_00_002ebd90_tmp *word;
  if (((value < 0) || (((s32) (gen_data_0053e014 + (-1))) < ((s32) value))) || ((word = (LocalView_p2r2_b11_00_002ebd90_tmp *) (GT_LOAD_P(void, gen_ptr_0053e010) + (value * 0x40)), (word->u32_c & 1) == 0)))
  {
    if ((value2 == 0) || ((gen_data_004dbb3c & 1) == 0))
    {
      word = 0;
    }
    else
    {
      fn_str_s_s_d_s_8548_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xf1f, gen_str_0048e5b8, value2, value);
      word = 0;
    }
  }
  return word;
}
