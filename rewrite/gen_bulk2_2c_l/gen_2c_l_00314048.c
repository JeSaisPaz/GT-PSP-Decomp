/* GT PSP EBOOT 0x00314048 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00314048(GenObj_2c_l_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5270);
  gen_callee_00324be0(((void *) object) + 0x182c);
  gen_callee_00320da4(object);
  gen_callee_00360654(object);
  return;
}
