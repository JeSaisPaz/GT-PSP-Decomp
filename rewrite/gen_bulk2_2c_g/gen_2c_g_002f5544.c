/* GT PSP EBOOT 0x002f5544 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f5544(GenObj_2c_g_arg0_b6c6af *value, u32 value2, u32 value3, GenObj_2c_g_arg3_840626 *value4)
{
  GenObj_2c_g_002f5544_tmp *entry;
  entry = gen_callee_0043cd84(value->f_58, value->f_1e, value2);
  if (entry != 0)
  {
    if (value4 == 0)
    {
      value4 = GT_LOAD_P(GenObj_2c_g_arg3_840626, value->f_68);
    }
    *((u32 *) ((((u32) entry->f_6) * 4) + GT_LOAD_P(void, value4->f_10))) = value3;
  }
  return;
}
