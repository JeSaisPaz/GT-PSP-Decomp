/* GT PSP EBOOT 0x0032010c - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0032010c(GenObj_2c_o_arg0_d8f375 *object)
{
  gen_callee_003208fc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d5600);
  gen_callee_00324dcc(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x1c);
  gen_callee_00324d34(((void *) object) + 0x44);
  gen_callee_00324d34(((void *) object) + 0x70);
  object->f_9c = 0;
  return;
}
