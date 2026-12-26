/* GT PSP EBOOT 0x003d9700 - install the base and secondary interface vtables */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d9700(GenObj_3d_c_arg0_2cf0f8 *instance)
{
  GT_STORE_P(instance->f_0 , gen_tbl_004c2130);
  GT_STORE_P(instance->f_2c , gen_tbl_004c2130);
  return;
}
