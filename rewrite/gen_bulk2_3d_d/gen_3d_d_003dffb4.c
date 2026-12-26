/* GT PSP EBOOT 0x003dffb4 - leaf helper */
#include "gen_bulk2_3d_d.h"

void gen_3d_d_003dffb4(GenObj_3d_d_arg0_eb104c *value, u32 value2, u32 value3)
{
  value->f_4 = 0;
  value->f_8 = 0;
  gen_callee_00324dcc(((void *) value) + 0xc);
  gen_callee_003dff0c(value, value2, value3);
  return;
}
