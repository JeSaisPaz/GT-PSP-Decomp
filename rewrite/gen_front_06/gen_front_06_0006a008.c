/* GT PSP EBOOT 0x0006a008 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006a008(GenObj_front_06_arg0_5a7016 *value, s32 value2)
{
  void *cursor;
  if (value2 == 0)
  {
    cursor = gen_callee_c35605_000669a0(value, 6);
    if (cursor != 0)
    {
      gen_callee_d97943_00066a0c(value, 6);
    }
  }
  else
  {
    cursor = gen_callee_c35605_000669a0(value, 6);
    if (cursor == 0)
    {
      gen_callee_3239f2_00066aa4(value, ((void *) GT_LOAD_P(void, value->f_70)) + 0x28);
      cursor = GT_LOAD_P(void, value->f_70);
      goto label_1;
    }
  }
  cursor = GT_LOAD_P(void, value->f_70);
  label_1:
  gen_callee_852a81_0006f8dc(cursor + 0x28, value2);

  return;
}
