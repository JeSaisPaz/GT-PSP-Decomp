/* GT PSP EBOOT 0x0032bf8c - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_0032bf8c(GenObj_r6_sample_arg0_9eba0d *object)
{
  void *handle;
  GT_STORE_P(object->f_0 , gen_tbl_004d6720);
  gen_data_00565160 = 0;
  handle = gen_callee_00331214();
  gen_callee_003304e0(handle);
  gen_callee_0032b1b4(((void *) object) + 0x964c);
  gen_callee_00331238(0);
  gen_callee_0033057c(handle);
  gen_callee_00324dc4(((void *) object) + 0x8fc);
  gen_callee_00360654(object);
  return;
}
