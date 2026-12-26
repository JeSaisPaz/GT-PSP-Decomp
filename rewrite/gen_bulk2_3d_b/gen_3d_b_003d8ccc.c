/* GT PSP EBOOT 0x003d8ccc - leaf helper */
#include "gen_bulk2_3d_b.h"

void gen_3d_b_003d8ccc(GenObj_3d_b_arg0_a33feb *object)
{
  GT_STORE_P(object->f_2c , gen_tbl_004c2130);
  GT_STORE_P(object->f_0 , gen_tbl_004c1ca0);
  GT_STORE_P(object->f_84 , gen_tbl_004c2130);
  GT_STORE_P(object->f_58 , gen_tbl_004c2130);
  gen_callee_00121f98(object);
  return;
}
