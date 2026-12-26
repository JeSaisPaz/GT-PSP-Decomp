/* GT PSP EBOOT 0x00305e70 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305e70(GenObj_2c_i_arg0_5858c8 *object, u32 value2)
{
  GenObj_2c_i_00305e70_tmp *entry;
  s32 state;
  u32 word;
  gen_callee_003304e0(gen_arru8_005433c0);
  entry = GT_LOAD_P(GenObj_2c_i_00305e70_tmp, object->f_0);
  if ((entry->f_fd == '\0') || ((state = gen_callee_003056dc(((void *) entry) + 0xd4, value2), state == 0)))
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
  return word;
}
