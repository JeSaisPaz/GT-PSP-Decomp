/* GT PSP EBOOT 0x0038318c - leaf helper */
#include "gen_bulk2_33_l.h"

u32 gen_33_l_0038318c(GenObj_33_l_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b4400);
  gen_callee_002579ec(((void *) object) + 0x38);
  GT_STORE_P(object->f_0 , gen_tbl_004b3440);
  gen_callee2_002794e4(object);
  return gen_callee_00257c54(object, 0x44, 4);
}
