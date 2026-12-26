/* GT PSP EBOOT 0x0031ec74 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_0031ec74(GenObj_r6_sample_arg0_65e62e *object, u32 value2, u32 value3)
{
  gen_callee_0031d9b0(object);
  object->f_8 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004d55c0);
  object->f_4 = value2;
  return;
}
