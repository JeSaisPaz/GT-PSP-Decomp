/* GT PSP EBOOT 0x00260990 - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r4u_sample_00260990(GenObj_r4u_sample_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cea20);
  gen_callee_002579ec(((void *) object) + 0xc);
  return gen_callee_00260554(object);
}
