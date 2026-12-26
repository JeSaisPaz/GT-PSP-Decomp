/* GT PSP EBOOT 0x003294e0 - leaf helper */
#include "gen_bulk2_2c_q.h"

s32 fn_str_usbbusdriver_003294e0(void)
{
  s32 state;
  gen_data_00564cfc = 0;
  state = gen_callee_00477150(gen_str_004b141c, 0, 0);
  if ((-1) < state)
  {
    gen_data_00564cfc = 1;
    state = gen_callee2_00477150(gen_str_004b1400, 0x40, gen_arru8_00564d00);
    if ((-1) < state)
    {
      gen_data_00564cfc = 2;
      state = gen_callee_00477148(0x1cb);
      if ((-1) < state)
      {
        gen_data_00564cfc = 3;
        goto label_1;
      }
    }
    gen_callee_0032945c();
  }
  label_1:
  return state;

}
