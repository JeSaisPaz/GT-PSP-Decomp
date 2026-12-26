/* GT PSP EBOOT 0x0032c000 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032c000(GenObj_2c_r_arg0_b50a1f *value, s32 value2)
{
  s32 state;
  void *handle;
  u32 result;
  result = 1;
  if (value->f_4 == '\0')
  {
    gen_callee_0032b468(value);
    state = gen_callee_0032ad6c(1, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 0x1c, 0x80);
    if (state == 0)
    {
      state = gen_callee_0032dc14(gen_arru8_00565170, ((void *) value) + 0xa0, 8);
      result = 0;
      if (state != 0)
      {
        result = gen_callee_0032a0b0();
        handle = gen_callee_00331214();
        gen_callee_003304e0(handle);
        gen_callee_0032b1b4(gen_arrs32_00565164);
        state = gen_callee_00476e70(value2 + 0x1000);
        if (state < 0)
        {
          gen_data_00565164 = gen_callee2_0032b17c(0x1800, 1);
          gen_callee_0033057c(handle);
          gen_callee_0032a0a4(result);
          result = 0;
        }
        else
        {
          gen_callee3_0033057c(handle, 1);
          gen_callee_0032a0a4(result);
          result = 1;
          value->f_4_u8 = 1;
        }
      }
    }
    else
    {
      result = 0;
    }
  }
  return result;
}
