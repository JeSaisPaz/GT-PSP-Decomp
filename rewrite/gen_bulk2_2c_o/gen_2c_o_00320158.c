/* GT PSP EBOOT 0x00320158 - install the vtable and reset three embedded subobjects */
#include "gen_bulk2_2c_o.h"

void *gen_2c_o_00320158(GenObj_2c_o_arg0_9eba0d *object)
{
  u8 *base = (u8 *)object;
  GT_STORE_P(object->f_0 , gen_tbl_004d5600);
  gen_callee_00324be0(base + 0x70);
  gen_callee_00324be0(base + 0x44);
  gen_callee_00324dc4(base + 0x1c);
  return gen_callee_00320a0c(object);
}
