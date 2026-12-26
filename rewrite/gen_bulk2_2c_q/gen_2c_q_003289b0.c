/* GT PSP EBOOT 0x003289b0 - leaf helper */
#include "gen_bulk2_2c_q.h"

void *gen_2c_q_003289b0(GenObj_2c_q_arg0_9eba0d *object, u32 value2, u32 value3)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6710);
  gen_callee_003282c8(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x58);
  return gt_ptr_from_u32(gen_callee_003288a0(object, value2, value3));
}
