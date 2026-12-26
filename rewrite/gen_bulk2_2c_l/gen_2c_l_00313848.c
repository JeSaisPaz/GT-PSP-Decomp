/* GT PSP EBOOT 0x00313848 - leaf helper */
#include "gen_bulk2_2c_l.h"

s32 gen_2c_l_00313848(GenObj_2c_l_arg0_b32aaa *value, s32 value2, s32 value3, u32 value4, u32 value5, u8 value6)
{
  s32 state;
  gen_callee_00330888(gen_arru8_0055d100);
  value->f_28 = value6;
  GT_STORE_P(value->f_24 , gen_arru8_0054d100);
  gen_callee_00322b28(value, value4, value5);
  value->f_1c = value2 + value3;
  value->f_14 = value2;
  value->f_18 = value2;
  state = gen_callee_003772e4(((void *) value) + 0x2c);
  if (state == 0)
  {
    gen_callee_00321968(value);
  }
  gen_callee_00330b24(gen_arru32_0055d100);
  return value->f_1c - value->f_14;
}
