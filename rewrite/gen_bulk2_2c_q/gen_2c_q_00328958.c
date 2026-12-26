/* GT PSP EBOOT 0x00328958 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00328958(GenObj_2c_q_arg0_9eba0d *object, u32 value2, u32 value3)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6710);
  gen_callee_003282c8(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x58);
  gen_callee_003288a0(object, value2, value3);
  return;
}
