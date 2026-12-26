/* GT PSP EBOOT 0x0032beb4 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032beb4(GenObj_2c_r_arg0_9eba0d *object)
{
  void *handle;
  GT_STORE_P(object->f_0 , gen_tbl_004d6720);
  gen_data_00565160 = 0;
  handle = gen_callee_00331214();
  gen_callee_003304e0(handle);
  gen_callee_0032b1b4(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x964c);
  gen_callee_00331238(0);
  gen_callee_0033057c(handle);
  return gen_callee_00324dc4(((void *) object) + 0x8fc);
}
