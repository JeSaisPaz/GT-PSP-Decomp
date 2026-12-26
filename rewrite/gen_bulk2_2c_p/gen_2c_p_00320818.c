/* GT PSP EBOOT 0x00320818 - release container data and install its vtable */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00320818(GenObj_2c_p_arg0_9eba0d *container, u32 value2, u32 value3, u32 value4)
{
  gen_callee_00320954(container, value2, value3, value4);
  GT_STORE_P(container->f_0 , gen_tbl_004d5610);
  return gen_callee_00324dcc((u8 *)container + 0x1c);
}
