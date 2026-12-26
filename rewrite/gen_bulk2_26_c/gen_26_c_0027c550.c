/* GT PSP EBOOT 0x0027c550 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_0027c550(GenObj_26_c_arg0_9eba0d *object, void *value2, void *value3)
{
  gen_callee_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cba70);
  gen_callee_00257a78(((void *) object) + 0x14, value2);
  gen_callee_00257a78(((void *) object) + 0x18, value3);
  return;
}
