/* GT PSP EBOOT 0x000eec60 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eec60_op(GenObj_rem_arg0_915110 *object)
{
  u32 result;
  GT_STORE_P(object->f_0 , gen_tbl_004bfc58);
  object->f_196 = 1;
  object->f_198 = 0x12345678;
  object->f_194 = 0;
  object->f_195 = 0;
  object->f_197 = 0;
  gen_callee_65709b_00332018(((void *) object) + 0x2c, 0, 0x164);
  result = gen_callee_c42b20_003274d8(0x40, 0x4000);
  object->f_4 = result;
  object->f_19c = GenBitsF32((u32) 0x40800000);
  object->f_1a0 = GenBitsF32((u32) 0x3f800000);
  object->f_24 = 0;
  gen_callee_0c9cba_000eebe8(object);
  return;
}
