/* GT PSP EBOOT 0x00359e48 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_00359e48(void)
{
  u32 result;
  if (gen_u8_0056a11c == '\0')
  {
    result = gen_callee_e87c0d_00476888();
    gen_u8_0056a11d = gen_u8_0056a11d + '\x01';
    if (gen_u8_0056a11d == '\x01')
    {
      gen_callee_718ede_004768a8(result);
      gen_callee_96d89e_00359dfc();
      gen_u8_0056a11c = '\x01';
    }
    else
    {
      gen_callee_718ede_004768a8(result);
      while ((gen_u8_0056a11c == '\0') && ((gen_callee_80f61f_00476988(100), gen_u8_0056a11c == '\0')))
      {
        gen_callee_7b1dc8_00476988(100);
      }

    }
  }
  if (gen_data_0056a124 == 0)
  {
    gen_callee_96d89e_00359dfc();
    return;
  }
  return;
}
