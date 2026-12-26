/* GT PSP EBOOT 0x00305de4 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305de4(GenObj_2c_i_arg0_ed0bc7 *object, s32 value2)
{
  u32 word;
  GenObj_2c_i_00305de4_tmp2 *entry;
  s32 state;
  word = 0;
  if (value2 != 0)
  {
    gen_callee_003304e0(gen_arru8_005433c0);
    entry = GT_LOAD_P(GenObj_2c_i_00305de4_tmp2, object->f_0);
    if ((entry->f_fd == '\0') || ((state = gen_callee_00305530(((void *) entry) + 0xd4), value2 != state)))
    {
      gen_callee_0033057c(gen_arru8_005433c0);
      word = 0;
    }
    else
    {
      entry->f_fc = 0;
      gen_callee_0033057c(gen_arru8_005433c0);
      word = 1;
    }
  }
  return word;
}
