/* GT PSP EBOOT 0x002f4904 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f4904(GenObj_2c_g_arg0_61d905 *value, GenObj_2c_g_arg1_82677e *value2)
{
  s16 state;
  if (value2 == 0)
  {
    value2 = GT_LOAD_P(GenObj_2c_g_arg1_82677e, value->f_68);
  }
  if (value2 != GT_LOAD_P(void, gen_ptr_005431b8))
  {
    if (GT_LOAD_P(void, gen_ptr_005431b8) != 0)
    {
      gen_callee_002f4490();
    }
    gen_u8_005432fc = 0;
    GT_STORE_P(gen_ptr_005431b8 , value2);
    value->f_ac = gen_data_00543294;
    if ((value2->f_28 & 2) == 0)
    {
      state = value->f_c;
    }
    else
    {
      gen_callee_0035036c();
      state = value->f_c;
    }
    if ((state != 0) && (value->f_94 != 0))
    {
      return;
    }
  }
  return;
}
