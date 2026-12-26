/* GT PSP EBOOT 0x0032945c - leaf helper */
#include "gen_bulk2_2c_q.h"

u32 fn_str_usbbusdriver_0032945c(u32 value1)
{
  u32 result;
  if (gen_data_00564cfc != 2)
  {
    if (gen_data_00564cfc != 3)
    {
      if (gen_data_00564cfc != 1)
      {
        gen_data_00564cfc = 0;
        return 0;
      }
      goto label_1;
    }
    gen_callee_00477160(value1);
  }
  gen_callee_00477158(gen_str_004b1400, 0, 0);
  label_1:
  result = gen_callee2_00477158(gen_str_004b141c, 0, 0);

  gen_data_00564cfc = 0;
  return result;
}
