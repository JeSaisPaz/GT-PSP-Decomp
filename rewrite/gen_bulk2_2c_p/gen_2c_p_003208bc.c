/* GT PSP EBOOT 0x003208bc - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_003208bc(GenObj_2c_p_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5610);
  gen_callee_00324dc4(((u8 *) object) + 0x1c);
  gen_callee_00320a0c(object);
  gen_callee_00360654(object);
  return;
}
