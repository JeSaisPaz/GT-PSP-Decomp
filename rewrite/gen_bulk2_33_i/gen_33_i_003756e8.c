/* GT PSP EBOOT 0x003756e8 - leaf helper */
#include "gen_bulk2_33_i.h"

u8 *gen_33_i_003756e8(GenObj_33_i_arg0_a97448 *value, u32 value2, void *value3)
{
  s32 state;
  if (value3 != 0)
  {
    state = gen_callee_00331fd8(value3, gen_arru8_004b1e98);
    if ((state != 0) && ((state = gen_callee_00331fd8(value3, gen_arru8_00492e5c), state != 0)))
    {
      return 0;
    }
    GT_STORE_P(value->f_34 , value3);
    value->f_30 = value2;
  }
  return gen_arru8_004b1e98;
}
