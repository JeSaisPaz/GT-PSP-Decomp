/* GT PSP EBOOT 0x00313240 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00313240(GenObj_2c_k_arg0_840626 *value)
{
  gen_callee_00330888(gen_arru8_0055d100);
  GT_STORE_P(value->f_10 , gen_arru8_0054d100);
  gen_callee_003141e0(value);
  gen_callee_00330b24(gen_arru32_0055d100);
  return;
}
