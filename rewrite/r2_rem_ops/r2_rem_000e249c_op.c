/* GT PSP EBOOT 0x000e249c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e249c_op(GenObj_rem_arg0_a8dd4c *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenObj_rem_000e249c_tmp *entry;
  gen_callee_763173_003304e0(object->f_0 + 0xec);
  entry = (void *) GT_LOAD_FN(GenVfn_000e249c_1, GT_LOAD_P(GenVt_000e249c_obj1, ((GenObj_rem_000e249c_obj1 *) ((void *) GT_LOAD_P(void, object->f_0_ptr)))->f_0)->f_50)((void *) GT_LOAD_P(void, object->f_0_ptr), 0xffffffff);
  if (entry != 0)
  {
    entry->f_a = value2;
  }
  gen_callee_811320_0033057c(object->f_0 + 0xec);
  if (object->f_4 == 0)
  {
    return;
  }
  gen_callee_763173_003304e0(object->f_4 + 0xec);
  entry = (void *) GT_LOAD_FN(GenVfn_000e249c_1, GT_LOAD_P(GenVt_000e249c_obj2, ((GenObj_rem_000e249c_obj2 *) ((void *) GT_LOAD_P(void, object->f_4_ptr)))->f_0)->f_50)((void *) GT_LOAD_P(void, object->f_4_ptr), 0xffffffff);
  if (entry != 0)
  {
    entry->f_a = value2;
  }
  gen_callee_811320_0033057c(object->f_4 + 0xec);
  return;
}
