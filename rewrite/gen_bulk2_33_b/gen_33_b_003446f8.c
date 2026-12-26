/* GT PSP EBOOT 0x003446f8 - leaf helper */
#include "gen_bulk2_33_b.h"

void *gen_33_b_003446f8(GenObj_33_b_arg0_64604b *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6b78);
  GT_STORE_P(object->f_2c , gen_tbl_004d6c38);
  gen_callee_0031bd74(&object->f_2c);
  GT_STORE_P(object->f_c , gen_tbl_004d6c48);
  return gen_callee_0031bd74(&object->f_c);
}
