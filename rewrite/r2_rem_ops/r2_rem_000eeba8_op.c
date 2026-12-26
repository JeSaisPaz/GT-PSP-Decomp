/* GT PSP EBOOT 0x000eeba8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eeba8_op(GenObj_rem_arg0_8ec4ba *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bfc58);
  gen_callee_00331254(object->f_4);
  gen_callee_002ee0e8(object);
  gen_callee_00360654(object);
  return;
}
