/* GT PSP EBOOT 0x0032077c - release container data and install its vtable */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_0032077c(GenObj_2c_p_arg0_9eba0d *container)
{
  gen_callee_003208fc(container);
  GT_STORE_P(container->f_0 , gen_tbl_004d5610);
  gen_callee_00324dcc((u8 *)container + 0x1c);
  return;
}
