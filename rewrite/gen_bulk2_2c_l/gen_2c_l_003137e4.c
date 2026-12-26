/* GT PSP EBOOT 0x003137e4 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_003137e4(GenObj_2c_l_arg0_8237cb *value, s8 value2)
{
  gen_callee_00324c44(((void *) value) + 0x1958);
  if ((value2 == '\0') && (value->f_19f8 < 0))
  {
    gen_callee_00324c74(((void *) value) + 0x19b0);
    GT_LOAD_P(GenObj_2c_l_GenObjNest_003137e4_1, value->f_19e0)->f_15 = 1;
    gen_callee_0037734c(((void *) value) + 0x1878, 2);
  }
  return;
}
