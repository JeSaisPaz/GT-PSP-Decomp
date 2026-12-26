/* GT PSP EBOOT 0x002d6eec - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_str_isfinished_002d6eec(u32 value)
{
  LocalView_p2r3_b11_00_002d6eec_tmp *aux_ptr;
  LocalView_p2r3_b11_00_002d6eec_tmp *state;
  state = (LocalView_p2r3_b11_00_002d6eec_tmp *) fn_sgxbmg_5d39_002d5e74(value, gen_str_0048ccf8);
  if (((state == 0) || (state->s8_14 == '\0')) || ((state = (LocalView_p2r3_b11_00_002d6eec_tmp *) FUN_e041_002d6b0c(value), state != 0)))
  {
    return 0;
  }
  return 1;
}
