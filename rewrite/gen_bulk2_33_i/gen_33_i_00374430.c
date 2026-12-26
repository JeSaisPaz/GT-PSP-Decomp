/* GT PSP EBOOT 0x00374430 - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00374430(GenObj_33_i_arg0_5f633e *value)
{
  GT_STORE_P(value->f_3c , gen_code_003745a4);
  value->f_38 = 1;
  value->f_260 = 3;
  GT_STORE_P(value->f_264 , ((void *) value) + 0x268);
  value->f_25c = 0;
  gen_callee_00374360(GT_LOAD_P(void, value->f_4), 4, 0, value);
  gen_callee_00374360(GT_LOAD_P(void, value->f_8), 9, 1, value);
  gen_callee_00374360(GT_LOAD_P(void, value->f_c), 10, 2, value);
  return;
}
