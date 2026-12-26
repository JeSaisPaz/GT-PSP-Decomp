/* GT PSP EBOOT 0x001b42a0 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_c2r3_sample_001b42a0(GenObj_c2r3_sample_arg0_df8902 *value, u32 value2, u32 value3)
{
  u32 result;
  if (value->f_124 == 0)
  {
    result = gen_callee_0016b9dc(value, value2, value3);
    return result;
  }
  if (value->f_158 == '\0')
  {
    gen_callee_001b3574(value, value2);
  }
  else
  {
    gen_callee_001b40ac(value, value2, 0);
  }
  return 2;
}
