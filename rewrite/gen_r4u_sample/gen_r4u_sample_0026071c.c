/* GT PSP EBOOT 0x0026071c - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r4u_sample_0026071c(GenObj_r4u_sample_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cebb0);
  gen_callee_002579ec(((void *) object) + 0xc);
  return gen_callee_00260554(object);
}
