/* GT PSP EBOOT 0x00313c78 - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_00313c78(GenObj_2c_l_arg0_108a7c *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d51c8);
  GT_STORE_P(object->f_a0 , gen_tbl_004d3c98);
  gen_callee_0031bd74(&object->f_a0);
  return gen_callee_0030d918(object);
}
