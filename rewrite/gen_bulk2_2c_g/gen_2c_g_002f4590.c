/* GT PSP EBOOT 0x002f4590 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f4590(GenObj_2c_g_arg0_86fc7e *value, u32 value2, s32 value3)
{
  s32 result;
  if (gen_u8_005432fc == '\0')
  {
    gen_callee_003527f4(value2);
    return;
  }
  result = -1;
  if ((-1) < value3)
  {
    result = (s32) (*((s16 *) (((value3 * 0x80) + GT_LOAD_P(void, value->f_9c)) + 10)));
  }
  gen_callee_003529a0();
  gen_callee_002f7d3c(gen_arru8_005432ac, result);
  gen_callee_003527f4(value2);
  gen_callee_00352940();
  return;
}
