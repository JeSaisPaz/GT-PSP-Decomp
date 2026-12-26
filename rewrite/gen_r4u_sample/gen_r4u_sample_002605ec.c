/* GT PSP EBOOT 0x002605ec - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r4u_sample_002605ec(GenObj_r4u_sample_arg0_9eba0d *object, u32 value2)
{
  gen_callee_002604fc(object, 0x1c, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004cecf0);
  return;
}
