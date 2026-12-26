/* GT PSP EBOOT 0x002e255c - leaf helper */
#include "p2r2_b11_00.h"
void *fn_sgxport_002e255c(s32 value, s32 value2)
{
  LocalView_p2r2_b11_00_002e255c_tmp *aux_ptr;
  LocalView_p2r2_b11_00_002e255c_tmp *word;
  if (((value < 0) || (((s32) (gen_data_0053c9a0 + (-1))) < ((s32) value))) || ((word = (LocalView_p2r2_b11_00_002e255c_tmp *) (GT_LOAD_P(void, gen_ptr_0053c99c) + (value * 0xa0)), (word->u32_c & 1) == 0)))
  {
    if ((value2 == 0) || ((gen_data_004dbb3c & 2) == 0))
    {
      word = 0;
    }
    else
    {
      fn_str_s_s_d_s_8548_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d908, 0x17c, gen_str_0048d914, value2, value);
      word = 0;
    }
  }
  return word;
}
