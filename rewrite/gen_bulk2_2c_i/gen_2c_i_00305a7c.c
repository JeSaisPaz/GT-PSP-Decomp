/* GT PSP EBOOT 0x00305a7c - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305a7c(GenObj_2c_i_arg0_2f554b *object)
{
  GenObj_2c_i_00305a7c_tmp *entry;
  gen_callee_003304e0(gen_arru8_005433c0);
  entry = GT_LOAD_P(GenObj_2c_i_00305a7c_tmp, object->f_0);
  if ((entry->f_fd != '\0') && (entry->f_fc != '\0'))
  {
    entry->f_fc_u8 = 0;
  }
  return gen_callee_0033057c(gen_arru8_005433c0);
}
