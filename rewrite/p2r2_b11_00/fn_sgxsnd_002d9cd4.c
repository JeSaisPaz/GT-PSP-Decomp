/* GT PSP EBOOT 0x002d9cd4 - leaf helper */
#include "p2r2_b11_00.h"
void *fn_sgxsnd_002d9cd4(s32 value, s32 value2)
{
  LocalView_p2r2_b11_00_002d9cd4_tmp *aux_ptr;
  LocalView_p2r2_b11_00_002d9cd4_tmp *word;
  if ((((value < 0) || (((s32) (gen_data_0053c69c + (-1))) < ((s32) value))) || ((word = (LocalView_p2r2_b11_00_002d9cd4_tmp *) (GT_LOAD_P(void, gen_ptr_0053c698) + (value * 0x100)), (word->u32_c & 1) == 0))) || (((word->u8_8b & 2) != 0) || ('\0' < word->s8_e9)))
  {
    if ((value2 != 0) && ((gen_data_004dbb3c & 2) != 0))
    {
      fn_str_s_s_d_s_8548_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048cfe4, 0x5b, gen_str_0048cff0, value2, value);
    }
    word = 0;
  }
  return word;
}
