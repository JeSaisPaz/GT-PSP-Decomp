/* GT PSP EBOOT 0x0031fba8 - install the vtable and release the global buffer and embedded state */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031fba8(GenObj_2c_o_arg0_9eba0d *object)
{
  u8 *base = (u8 *)object;
  GT_STORE_P(object->f_0 , gen_tbl_004d55e0);
  gen_callee_0031ba64(gen_arru8_00564c8c, base + 0x2c);
  gen_callee_00324dc4(base + 4);
  gen_callee2_00360654(object);
  return;
}
