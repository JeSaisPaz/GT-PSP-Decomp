/* GT PSP EBOOT 0x0030a964 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030a964(GenObj_2c_j_arg0_a651c6 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d3c68);
  GT_STORE_P(object->f_f8 , gen_tbl_004d3c98);
  gen_callee_0031bd74(&object->f_f8);
  gen_callee_00309ddc(object);
  gen_callee_00360654(object);
  return;
}
