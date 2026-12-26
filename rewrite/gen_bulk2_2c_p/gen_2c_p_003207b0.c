/* GT PSP EBOOT 0x003207b0 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_003207b0(GenObj_2c_p_arg0_9eba0d *object)
{
  gen_callee_003208fc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d5610);
  return gen_callee_00324dcc(((u8 *) object) + 0x1c);
}
