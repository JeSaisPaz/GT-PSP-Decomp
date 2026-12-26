/* GT PSP EBOOT 0x0031602c - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_0031602c(GenObj_2c_l_arg0_6bbe0f *value)
{
  u8 word;
  gen_callee2_00330888(gt_u32_from_ptr(value));
  word = value->f_2c;
  gen_callee2_00330b24(value);
  return (u8) (word);
}
