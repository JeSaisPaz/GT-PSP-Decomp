/* GT PSP EBOOT 0x003d93dc - leaf helper */
#include "gen_bulk2_3d_b.h"

void gen_3d_b_003d93dc(GenObj_3d_b_arg0_ab6071 *object)
{
  GT_STORE_P(object->f_1c , gen_tbl_004c2130);
  GT_STORE_P(object->f_0 , gen_tbl_004c1ec0);
  GT_STORE_P(object->f_cc , gen_tbl_004c2130);
  GT_STORE_P(object->f_a0 , gen_tbl_004c2130);
  GT_STORE_P(object->f_74 , gen_tbl_004c2130);
  GT_STORE_P(object->f_48 , gen_tbl_004c2130);
  gen_callee_00121f98(object);
  return;
}
