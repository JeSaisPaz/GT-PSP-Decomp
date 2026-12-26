/* GT PSP EBOOT 0x000eb93c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eb93c_op(GenObj_rem_arg0_904736 *object)
{
  GenObj_rem_000eb93c_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bfa50);
  if (object->f_dc != 0)
  {
    gen_callee_0035dfc0(object->f_dc);
  }
  object->f_e0 = 0;
  object->f_dc = 0;
  if (object->f_d4 != 0)
  {
    gen_callee_0035dfc0(object->f_d4);
  }
  object->f_d8 = 0;
  object->f_d4 = 0;
  entry = (void *) GT_LOAD_P(void, object->f_d0_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000eb93c_1, GT_LOAD_P(GenVt_000eb93c_ptr, entry->f_0)->f_0)(entry, object->f_cc);
    object->f_d0 = 0;
    object->f_cc = 0;
  }
  gen_callee_000abb14(((void *) object) + 0xbc);
  GT_STORE_P(object->f_0 , gen_tbl_004bfaa8);
  gen_callee_00360654(object);
  return;
}
