/* GT PSP EBOOT 0x001c0180 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001c0180(GenObj_c2r3_sample_arg0_9eba0d *object, u32 value2)
{
  gen_callee_00177108(object, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004c9338);
  gen_callee_0031ea74(((void *) object) + 0x208);
  gen_callee_002147bc(((void *) object) + 0x240);
  return;
}
