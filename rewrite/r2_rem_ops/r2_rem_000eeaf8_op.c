/* GT PSP EBOOT 0x000eeaf8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eeaf8_op(GenVtObj_rem_004bfbf8 *object)
{
  void *handle;
  s32 state;
  GT_STORE_P(object->f_0 , gen_tbl_004bfbf8);
  object->f_4 = 0;
  handle = gen_callee2_0035e344(0x1c0);
  gen_callee_000eec60(handle);
  GT_STORE_P(object->f_8_ptr1 , handle);
  if ((gen_u8_00572018 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00572018), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572074 , gen_tbl_004bfc28);
    gen_callee_00360494(gen_arru8_00572018);
  }
  GT_STORE_P(object->f_c , gen_arru8_00572074);
  return;
}
