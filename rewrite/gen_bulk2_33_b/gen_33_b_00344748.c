/* GT PSP EBOOT 0x00344748 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00344748(GenObj_33_b_arg0_64604b *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6b78);
  GT_STORE_P(object->f_2c , gen_tbl_004d6c38);
  gen_callee_0031bd74(&object->f_2c);
  GT_STORE_P(object->f_c , gen_tbl_004d6c48);
  gen_callee_0031bd74(&object->f_c);
  gen_callee_00360654(object);
  return;
}
