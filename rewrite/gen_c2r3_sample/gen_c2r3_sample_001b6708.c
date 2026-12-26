/* GT PSP EBOOT 0x001b6708 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001b6708(GenObj_c2r3_sample_arg0_f87752 *value, void *value2)
{
  if (value2 != 0)
  {
    gen_callee_00257a08(value2);
  }
  if (GT_LOAD_P(s32, value->f_3c) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, value->f_3c));
  }
  GT_STORE_P(value->f_3c , value2);
  return;
}
