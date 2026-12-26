/* GT PSP EBOOT 0x00260878 - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r4u_sample_00260878(GenObj_r4u_sample_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ceb38);
  return gen_callee2_00260554(object);
}
