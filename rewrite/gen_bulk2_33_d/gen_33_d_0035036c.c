/* GT PSP EBOOT 0x0035036c - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_0035036c(void)
{
  GenObj_33_d_0035036c_ptr *entry;
  entry = gen_callee_00352c34(gen_arru8_005690e0);
  gen_data_0056a090 = gt_fpu_from_bits(entry->f_0);
  gen_data_0056a094 = gt_fpu_from_bits(entry->f_4);
  gen_data_0056a098 = gt_fpu_from_bits(entry->f_8);
  gen_data_0056a09c = gt_fpu_from_bits(entry->f_c);
  gen_data_0056a0a0 = gt_fpu_from_bits(entry->f_10);
  gen_data_0056a0a4 = gt_fpu_from_bits(entry->f_14);
  gen_data_0056a0a8 = gt_fpu_from_bits(entry->f_18);
  gen_data_0056a0ac = gt_fpu_from_bits(entry->f_1c);
  gen_data_0056a0b0 = gt_fpu_from_bits(entry->f_20);
  gen_data_0056a0b4 = gt_fpu_from_bits(entry->f_24);
  gen_data_0056a0b8 = gt_fpu_from_bits(entry->f_28);
  gen_data_0056a0bc = gt_fpu_from_bits(entry->f_2c);
  gen_data_0056a0c0 = gt_fpu_from_bits(entry->f_30);
  gen_data_0056a0c4 = gt_fpu_from_bits(entry->f_34);
  gen_data_0056a0c8 = gt_fpu_from_bits(entry->f_38);
  gen_data_0056a0cc = gt_fpu_from_bits(entry->f_3c);
  return;
}
