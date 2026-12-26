/* GT PSP EBOOT 0x0031db8c - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031db8c(GenObj_2c_o_arg0_508803 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5538);
  gen_callee_00324dcc(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 4);
  object->f_2c = 0;
  object->f_30 = 0;
  gen_callee_0044bb18(((void *) object) + 0x34, object);
  gen_callee_0044bb30(((void *) object) + 0x40);
  GT_STORE_P(object->f_60 , gen_arru8_00564b7c);
  object->f_6c = 0;
  GT_STORE_P(object->f_5c , gen_arru8_00564b7c);
  object->f_64 = 0;
  object->f_68 = 0;
  return;
}
