/* GT PSP EBOOT 0x0032ef9c - install the vtable and release the embedded context and object */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032ef9c(GenObj_2c_s_arg0_9eba0d *object)
{
  u8 *base = (u8 *)object;
  GT_STORE_P(object->f_0 , gen_tbl_004d6840);
  gen_callee_00330da0(base + 4);
  gen_callee_0031d9c0(object);
  gen_callee_00360654(object);
  return;
}
