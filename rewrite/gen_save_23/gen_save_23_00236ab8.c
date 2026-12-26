/* GT PSP EBOOT 0x00236ab8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236ab8(GenObj_save_23_arg0_1da6c8 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b79a0);
  object->f_1c = 0xffffffff;
  object->f_20 = GenBitsF32((u32) 0x3f800000);
  object->f_24 = 1;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_28 = 0;
  object->f_2c = 0;
  gen_callee_d4a319_00272aa0(((void *) object) + 0x30);
  gen_callee_d4a319_00272aa0(((void *) object) + 0x34);
  return;
}
