/* GT PSP EBOOT 0x0031e414 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031e414(GenObj_2c_o_arg0_75445e *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5538);
  if (object->f_30 != 0)
  {
    gen_callee_0031e35c(object->f_30, object);
  }
  gen_callee_0044bb20(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x40);
  gen_callee_00324dc4(((void *) object) + 4);
  gen_callee2_00360654(object);
  return;
}
