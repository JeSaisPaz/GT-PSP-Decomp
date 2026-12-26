/* GT PSP EBOOT 0x003d9380 - leaf helper */
#include "gen_bulk2_3d_b.h"

void gen_3d_b_003d9380(GenObj_3d_b_arg0_0b7230 *object)
{
  GT_STORE_P(object->f_c , gen_tbl_004c2130);
  GT_STORE_P(object->f_0 , gen_tbl_004c1ea0);
  gen_callee_00121f98(object);
  return;
}
