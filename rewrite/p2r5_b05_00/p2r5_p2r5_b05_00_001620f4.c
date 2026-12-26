/* GT PSP EBOOT 0x001620f4 - leaf helper */
#include "p2r5_b05_00.h"
u32 p2r5_p2r5_b05_00_001620f4(u32 value)
{
  u8 result;
  LocalView_p2r5_b05_00_001620f4_tmp *aux_ptr;
  LocalView_p2r5_b05_00_001620f4_tmp *state;
  state = (LocalView_p2r5_b05_00_001620f4_tmp *) thunk_FUN_001b94dc(value);
  if (state == 0)
  {
    result = FUN_001620e8(value);
    result = result ^ 1;
  }
  else
  {
    result = 1;
    if ((state->u32_138 & 0x40) == 0)
    {
      state = (LocalView_p2r5_b05_00_001620f4_tmp *) FUN_d37e_001620e8(value);
      result = 0;
      if (state == 0)
      {
        result = 1;
      }
    }
  }
  return (u8) (result);
}
