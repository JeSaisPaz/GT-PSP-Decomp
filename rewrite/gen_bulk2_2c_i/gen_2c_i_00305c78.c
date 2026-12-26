/* GT PSP EBOOT 0x00305c78 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305c78(GenObj_2c_i_arg0_42074f *object, void *value2)
{
  u8 word;
  GenObj_2c_i_00305c78_tmp *entry;
  s32 state;
  s32 state2;
  gen_callee_003304e0(gen_arru8_005433c0);
  entry = GT_LOAD_P(GenObj_2c_i_00305c78_tmp, object->f_0);
  if (entry->f_fd != '\0')
  {
    state = gen_callee_00305530(((void *) entry) + 0xd4);
    state2 = gen_callee_00305530(value2);
    if (state == state2)
    {
      entry->f_fc = 0;
      gen_callee_0033057c(gen_arru8_005433c0);
      return (u8) (1);
    }
  }
  word = entry->f_fd != '\0';
  if (word)
  {
    gen_callee_0033057c(gen_arru8_005433c0);
  }
  else
  {
    gen_callee3_00305298(((void *) entry) + 0xd4, value2);
    entry->f_fd_u8 = 1;
    entry->f_fc = 0;
    gen_callee_0033057c(gen_arru8_005433c0);
  }
  return (u8) (!word);
}
