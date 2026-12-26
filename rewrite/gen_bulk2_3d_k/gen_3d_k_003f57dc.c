/* GT PSP EBOOT 0x003f57dc - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f57dc(GenObj_3d_k_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cad68);
  gen_callee_002579ec(((void *) object) + 0x1c);
  gen_callee2_001f982c(object);
  gen_callee2_00360654(object);
  return;
}
