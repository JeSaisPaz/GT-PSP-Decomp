/* GT PSP EBOOT 0x00305ad0 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305ad0(GenObj_2c_i_arg0_543972 *object, void *value2)
{
  u32 word;
  GenObj_2c_i_00305ad0_tmp2 *entry;
  gen_callee_003304e0(gen_arru8_005433c0);
  entry = GT_LOAD_P(GenObj_2c_i_00305ad0_tmp2, object->f_0);
  if ((entry->f_fd == '\0') || (entry->f_fc != '\0'))
  {
    gen_callee_0033057c(gen_arru8_005433c0);
    word = 0;
  }
  else
  {
    gen_callee_00305298(value2, ((void *) entry) + 0xd4);
    entry->f_fc_u8 = 1;
    gen_callee_0033057c(gen_arru8_005433c0);
    word = 1;
  }
  return word;
}
