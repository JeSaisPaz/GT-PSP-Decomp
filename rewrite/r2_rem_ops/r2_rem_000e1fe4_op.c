/* GT PSP EBOOT 0x000e1fe4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e1fe4_op(GenObj_rem_arg0_a8dd4c *object, s8 *object2)
{
  s8 word;
  GenObj_rem_000e1fe4_ptr *entry;
  GenObj_rem_000e1fe4_ptr2 *entry2;
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000e1fe4_1, GT_LOAD_P(GenVt_000e1fe4_obj1, ((GenObj_rem_000e1fe4_obj1 *) ((void *) GT_LOAD_P(void, object->f_0_ptr)))->f_0)->f_3c)(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))), object2);
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000e1fe4_2, GT_LOAD_P(GenVt_000e1fe4_ptr, entry->f_0)->f_3c)(entry, object2);
  }
  gen_callee_763173_003304e0(object->f_0 + 0xc4);
  if (object->f_4 != 0)
  {
    gen_callee_763173_003304e0(object->f_4 + 0xc4);
  }
  entry2 = gen_callee_975c06_000e9374(object->f_0, 0);
  entry2->f_0 = 0;
  word = *object2;
  entry2->f_8 = 0;
  entry2->f_4 = (s32) word;
  if (object->f_4 != 0)
  {
    gen_callee_811320_0033057c(object->f_4 + 0xc4);
  }
  gen_callee_811320_0033057c(object->f_0 + 0xc4);
  return;
}
