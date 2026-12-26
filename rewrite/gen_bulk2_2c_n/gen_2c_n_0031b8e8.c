/* GT PSP EBOOT 0x0031b8e8 - install the vtable and release the base subobject and object */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031b8e8(GenObj_2c_n_arg0_9eba0d *object)
{
  u8 *base = (u8 *)object;
  GT_STORE_P(object->f_0 , gen_tbl_004d5488);
  gen_callee_00324dc4(base + 0xc);
  gen_callee_0031bd74(object);
  gen_callee2_00360654(object);
  return;
}
