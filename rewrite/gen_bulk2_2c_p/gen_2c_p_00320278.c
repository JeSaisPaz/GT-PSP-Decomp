/* GT PSP EBOOT 0x00320278 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00320278(GenObj_2c_p_arg0_2e5bdc *value)
{
  value->f_9c = 1;
  gen_callee_00324c74(((u8 *) value) + 0x44);
  gen_callee_00324c74(((void *) value) + 0x70);
  return;
}
