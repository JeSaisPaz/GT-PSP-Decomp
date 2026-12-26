/* GT PSP EBOOT 0x00067920 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 gen_sg2_b3_00067920(GenObj_sg2_b3_arg0_91982b *value, s32 value2, s32 value3)
{
  s32 state;
  GenObj_sg2_b3_00067920_ptr *entry;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_00067920_ptr, value->f_4)->f_4_ptr1);
  while (1)
  {
    while (1)
    {
      if (entry == 0)
      {
        return 0;
      }
      if ((value2 == 0) || ((state = gen_callee_460c38_00066e8c(GT_LOAD_P(void, entry->f_0_ptr), value2), state != 0)))
        break;
      entry = GT_LOAD_P(GenObj_sg2_b3_00067920_ptr, entry->f_8);
    }

    if ((value3 == 0) || ((state = gen_callee_473605_00066edc(entry->f_0, value3), state != 0)))
      break;
    entry = GT_LOAD_P(GenObj_sg2_b3_00067920_ptr, entry->f_8);
  }

  return entry->f_0;
}
