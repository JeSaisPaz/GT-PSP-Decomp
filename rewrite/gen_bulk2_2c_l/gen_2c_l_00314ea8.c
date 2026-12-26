/* GT PSP EBOOT 0x00314ea8 - leaf helper */
#include "gen_bulk2_2c_l.h"

s32 gen_2c_l_00314ea8(GenObj_2c_l_arg0_5fb4f4 *value, void *value2)
{
  GenObj_2c_l_00314ea8_ptr *entry;
  s32 state;
  entry = GT_LOAD_P(GenObj_2c_l_00314ea8_ptr, value->f_1c);
  if (entry != 0)
  {
    do
    {
      state = gen_callee_00331fd8(GT_LOAD_P(void, entry->f_4), value2);
      if (state == 0)
      {
        if (entry == 0)
        {
          return 0;
        }
        return entry->f_8;
      }
      entry = GT_LOAD_P(GenObj_2c_l_00314ea8_ptr, entry->f_0);
    }
    while (entry != 0);
  }
  return 0;
}
