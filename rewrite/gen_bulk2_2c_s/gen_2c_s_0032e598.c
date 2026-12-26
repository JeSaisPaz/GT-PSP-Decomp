/* GT PSP EBOOT 0x0032e598 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032e598(GenObj_2c_s_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6730);
  gen_callee_0032e52c(gt_u32_from_ptr(object));
  gen_callee_0032d918(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x18);
  GT_STORE_P(object->f_0 , gen_tbl_004d67a8);
  gen_callee_00360654(object);
  return;
}
