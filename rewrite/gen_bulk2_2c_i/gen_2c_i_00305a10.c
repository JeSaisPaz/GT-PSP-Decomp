/* GT PSP EBOOT 0x00305a10 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305a10(GenObj_2c_i_arg0_f3e4f0 *object)
{
  GenObj_2c_i_00305a10_tmp *entry;
  gen_callee_003304e0(gen_arru8_005433c0);
  entry = GT_LOAD_P(GenObj_2c_i_00305a10_tmp, object->f_0);
  entry->f_d4 = 0;
  entry->f_fc = 0;
  entry->f_d8 = 0;
  entry->f_dc = 0;
  entry->f_e0 = 0;
  entry->f_e4 = 0;
  entry->f_e8 = 0;
  entry->f_ec = 0;
  entry->f_f0 = 0;
  entry->f_f4 = 0;
  entry->f_f8 = 0;
  return gen_callee_0033057c(gen_arru8_005433c0);
}
