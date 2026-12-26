/* GT PSP EBOOT 0x003201a0 - leaf helper */
#include "gen_bulk2_2c_o.h"

void *gen_2c_o_003201a0(GenObj_2c_o_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5600);
  gen_callee_00324be0(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x70);
  gen_callee_00324be0(((void *) object) + 0x44);
  gen_callee_00324dc4(((void *) object) + 0x1c);
  return gen_callee_00320a0c(object);
}
