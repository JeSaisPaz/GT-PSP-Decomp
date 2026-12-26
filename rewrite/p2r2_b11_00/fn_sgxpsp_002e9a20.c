/* GT PSP EBOOT 0x002e9a20 - leaf helper */
#include "p2r2_b11_00.h"
void *fn_sgxpsp_002e9a20(s32 value, s32 value2)
{
  LocalView_p2r2_b11_00_002e9a20_tmp *aux_ptr;
  LocalView_p2r2_b11_00_002e9a20_tmp *state;
  if ((((value < 0) || (((s32) (gen_data_0053df4c + (-1))) < ((s32) value))) || ((state = (LocalView_p2r2_b11_00_002e9a20_tmp *) (GT_LOAD_P(void, gen_ptr_0053df48) + (value * 0x60b0)), state == 0))) || (state->s8_3a != '\0'))
  {
    if ((value2 != 0) && ((gen_data_004dbb3c & 1) != 0))
    {
      fn_str_s_s_d_s_8548_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x9d4, gen_str_0048e334, value2, value);
    }
    state = 0;
  }
  return state;
}
