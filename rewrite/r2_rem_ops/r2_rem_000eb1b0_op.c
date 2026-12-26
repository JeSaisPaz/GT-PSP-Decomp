/* GT PSP EBOOT 0x000eb1b0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eb1b0_op(GenObj_rem_arg0_8aaefc *object)
{
  gen_callee_18a9ca_003043e4(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bfa38);
  object->f_38 = 0;
  object->f_280 = 0;
  gen_callee_65709b_00332018(&object->f_40, 0, 0x120);
  gen_callee_65709b_00332018(((void *) object) + 0x160, 0, 0x120);
  object->f_40 = 0xff;
  return;
}
