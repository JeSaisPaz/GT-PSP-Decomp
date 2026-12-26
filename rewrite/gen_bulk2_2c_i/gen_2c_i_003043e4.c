/* GT PSP EBOOT 0x003043e4 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_003043e4(GenObj_2c_i_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d39e0);
  gen_callee_00324dcc(((void *) object) + 4);
  gen_callee_004483e0(((void *) object) + 0x2c, object);
  return;
}
