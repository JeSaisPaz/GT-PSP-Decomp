/* GT PSP EBOOT 0x000e6a7c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e6a7c_op(GenObj_rem_arg0_a720b7 *object)
{
  void *handle;
  void *handle2;
  gen_callee_12efd1_000e6fa8(object, 0);
  GT_STORE_P(object->f_0 , gen_tbl_004bf800);
  handle = gen_callee_bdb3e6_0030579c();
  handle2 = gen_callee_81970f_00306458(handle, 5);
  GT_STORE_P(object->f_538_ptr1 , handle2);
  return;
}
