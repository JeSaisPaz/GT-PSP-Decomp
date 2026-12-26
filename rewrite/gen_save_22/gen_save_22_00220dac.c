/* GT PSP EBOOT 0x00220dac - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_save_22_00220dac(GenObj_save_22_arg0_296fee *value)
{
  u32 result;
  gen_callee_dbc038_002b5270(value);
  gen_callee_59fb38_002b5284(((void *) value) + 0x10);
  gen_callee_59fb38_002b5284(((void *) value) + 0x34);
  GT_STORE_P(value->f_68 , gen_arru8_00570fdc);
  value->f_88 = GenBitsF32((u32) 0x3f800000);
  value->f_58 = 0;
  value->f_5c = 0;
  value->f_60 = 0;
  GT_STORE_P(value->f_64 , gen_arru8_00570fdc);
  value->f_6c = 0;
  value->f_70 = 0;
  value->f_74 = GenBitsF32((u32) 0x3f800000);
  value->f_78 = 0;
  value->f_7c = GenBitsF32((u32) 0x3f800000);
  value->f_80 = GenBitsF32((u32) 0x3f800000);
  value->f_84 = 0;
  result = gen_callee_7cb187_002b79e8(0);
  value->f_58 = result;
  GT_STORE_P(value->f_20_ptr1 , value);
  GT_STORE_P(value->f_44_ptr1 , value);
  return result;
}
