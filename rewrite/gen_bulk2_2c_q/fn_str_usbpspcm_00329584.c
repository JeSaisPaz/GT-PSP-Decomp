/* GT PSP EBOOT 0x00329584 - leaf helper */
#include "gen_bulk2_2c_q.h"

s32 fn_str_usbpspcm_00329584(void)
{
  while (gen_u8_00564d4c != '\0')
  {
    gen_callee_00476988(100);
  }

  gen_callee_00476820(gen_str_004b142c, 0x3415002, gen_arru8_00564d48, 4, 0, 0);
  gen_callee_0032945c();
  if (gen_data_00564d44 != 0)
  {
    gen_callee_0032ae2c(gen_data_00564d44);
    gen_callee3_00360654(gen_data_00564d44);
  }
  return gen_callee_00476a00(gen_data_00564d48);
}
