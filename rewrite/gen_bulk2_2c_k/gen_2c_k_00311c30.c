/* GT PSP EBOOT 0x00311c30 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00311c30(GenObj_2c_k_arg0_fefb9e *object)
{
  gen_callee_00308dc8(object);
  object->f_18 = gt_u32_from_ptr((const void *)gen_func_00311fc0);
  GT_STORE_P(object->f_0 , gen_tbl_004d5070);
  GT_STORE_P(object->f_34 , gen_arru8_0054b8a8);
  object->f_38 = 0x200;
  object->f_1c = 0;
  return;
}
