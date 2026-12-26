/* GT PSP EBOOT 0x00260b24 - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r4u_sample_00260b24(GenObj_r4u_sample_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ce8e0);
  return gen_callee2_00260554(object);
}
