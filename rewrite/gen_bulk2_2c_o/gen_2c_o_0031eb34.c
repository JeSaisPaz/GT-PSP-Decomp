/* GT PSP EBOOT 0x0031eb34 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031eb34(GenObj_2c_o_arg0_2cf0f8 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5588);
  GT_STORE_P(object->f_2c , gen_tbl_004d55a0);
  gen_callee_0031bd74(&object->f_2c);
  gen_callee_00324dc4(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 4);
  gen_callee2_00360654(object);
  return;
}
