/* GT PSP EBOOT 0x00323f74 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_00323f74(GenObj_r6_sample_arg0_f57dd7 *object)
{
  gen_callee_00323250(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d5678);
  object->f_a4 = 0;
  return;
}
