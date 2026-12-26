/* GT PSP EBOOT 0x002ea608 - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 fn_sgxpsp_002ea608(void)
{
  u32 result;
  s32 state;
  result = sceUmdGetDriveStat();
  if ((result & 0x20) == 0)
  {
    if ((gen_data_004dbb3c & 1) != 0)
    {
      gen_callee2_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xbcb, gen_str_0048e4d4);
    }
    while (result = sceUmdGetDriveStat(), (result & 0x20) == 0)
    {
      state = gen_callee_002d5e64();
      if (state != 0)
      {
        return 0;
      }
      sceKernelDelayThread(50000);
    }

    if ((gen_data_004dbb3c & 1) != 0)
    {
      gen_callee2_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xbd4, gen_str_0048e4c4);
    }
  }
  return 1;
}
