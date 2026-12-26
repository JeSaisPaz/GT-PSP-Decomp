/* GT PSP EBOOT 0x00305d50 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305d50(GenObj_2c_i_arg0_1a6743 *object, u32 value2)
{
  GenObj_2c_i_00305d50_tmp *entry;
  s32 state;
  u32 word;
  gen_callee_003304e0(gen_arru8_005433c0);
  entry = GT_LOAD_P(GenObj_2c_i_00305d50_tmp, object->f_0);
  if ((entry->f_fd == '\0') || ((state = gen_callee_003056dc(((void *) entry) + 0xd4, value2), state == 0)))
  {
    gen_callee_0033057c(gen_arru8_005433c0);
    word = 0;
  }
  else
  {
    gen_callee_00305264(((void *) entry) + 0xd4);
    entry->f_fc = 0;
    entry->f_fd_u8 = 0;
    gen_callee_0033057c(gen_arru8_005433c0);
    word = 1;
  }
  return word;
}
