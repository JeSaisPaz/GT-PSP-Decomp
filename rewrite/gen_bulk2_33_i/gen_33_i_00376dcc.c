/* GT PSP EBOOT 0x00376dcc - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00376dcc(u32 value, GenObj_33_i_arg1_9eba0d *object2)
{
  if (GT_LOAD_P(void, object2->f_0) != 0)
  {
    gen_33_i_00376dcc(value, GT_LOAD_P(void, object2->f_0));
  }
  gen_callee_003314a4(value, object2);
  return;
}
