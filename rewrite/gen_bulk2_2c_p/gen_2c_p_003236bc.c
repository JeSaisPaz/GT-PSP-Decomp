/* GT PSP EBOOT 0x003236bc - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_003236bc(GenObj_2c_p_arg0_489f0a *value, GenObj_2c_p_arg1_622cc6 *value2, s32 value3)
{
  u16 state;
  s32 offset;
  if (0 < value3)
  {
    offset = 0;
    state = value2->f_e;
    while (1)
    {
      if (state == (u16) value->f_3c)
      {
        value->f_3e = value->f_3e + 1;
      }
      else
      {
        gen_callee_00323684(value);
        value->f_3c = state;
        if (state == 0)
        {
          value->f_3e_u16 = 1;
        }
        else
        {
          gen_callee2_00323474(value, state);
          gen_callee_00323444(value, state);
        }
      }
      offset = offset + 1;
      if (value3 == offset)
        break;
      state = value2->f_1e;
      value2 = (void *)((u8 *) value2 + 0x10);
    }

  }
  return;
}
