/* GT PSP EBOOT 0x00283040 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00283040(GenObj_26_d_arg0_9eba0d *object, void *value2)
{
  gen_callee_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004baf70);
  gen_callee_00257a78(((void *) object) + 0x14, value2);
  return;
}
