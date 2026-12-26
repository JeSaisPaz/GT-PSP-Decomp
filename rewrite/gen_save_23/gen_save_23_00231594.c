/* GT PSP EBOOT 0x00231594 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00231594(GenObj_save_23_arg0_ff017c *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_arru8_004ca588);
  gen_callee_eb7d38_00236b20(((void *) object) + 0x14);
  gen_callee_eb7d38_00236b20(((void *) object) + 0x18);
  gen_callee_c83f09_0023691c(((void *) object) + 0x1c, ((void *) object) + 0x14);
  object->f_24 = GenBitsF32((u32) 0x3f800000);
  object->f_20 = 0;
  return;
}
