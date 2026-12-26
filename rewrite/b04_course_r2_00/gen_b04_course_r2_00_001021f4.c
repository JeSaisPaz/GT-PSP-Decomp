/* GT PSP EBOOT 0x001021f4 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001021f4(float fvalue, Arg1Object_51f084 *value2)
{
  gen_data_004e5f2c = gt_fpu_trunc_w(GenMulF(fvalue, 1000.0f)) + gen_data_004e5f2c;
  gen_fdata_004e5f28 = fvalue;
  FUN_00101984(value2->u32_4);
  FUN_00101984(value2->u32_8);
  FUN_00101984(value2->u32_c);
  FUN_00101984(value2->u32_10);
  FUN_00101984(value2->u32_14);
  FUN_001021d8(value2->u32_4);
  FUN_001021d8(value2->u32_8);
  FUN_001021d8(value2->u32_c);
  FUN_001021d8(value2->u32_10);
  FUN_001021d8(value2->u32_14);
  FUN_00101eb4(fvalue, value2, 0xffffffff);
  return;
}
