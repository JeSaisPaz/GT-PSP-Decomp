/* GT PSP EBOOT 0x0007a560 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007a560(GenObj_front_06_arg0_c891ea *object, void *object2, u32 value3)
{
  gen_callee_eb5189_00066d04(object, object2, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004bcfe8);
  object->f_74 = 0;
  object->f_70 = 0;
  return;
}
