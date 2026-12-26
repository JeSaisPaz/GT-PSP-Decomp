/* GT PSP EBOOT 0x000e2548 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e2548_op(GenObj_rem_arg0_65614a *object)
{
  s32 state;
  GenObj_rem_000e2548_ptr *entry;
  s32 offset;
  offset = 0;
  gen_callee_a875ed_003304e0(((void *) GT_LOAD_P(GenObj_rem_000e2548_ptr, object->f_0)) + 0xec);
  entry = GT_LOAD_P(GenObj_rem_000e2548_ptr, object->f_0);
  while (1)
  {
    state = GT_LOAD_FN(GenVfn_000e2548_1, GT_LOAD_P(GenVt_000e2548_ptr, entry->f_0)->f_50)(entry, offset);
    if (state != 0)
    {
      *((u8 *) (((void *) (((void *) GT_LOAD_P(GenObj_rem_000e2548_ptr, object->f_0)) + offset)) + 0x4ac)) = 1;
    }
    offset = offset + 1;
    if (offset == 4)
      break;
    entry = GT_LOAD_P(GenObj_rem_000e2548_ptr, object->f_0);
  }

  GT_LOAD_P(GenObj_rem_000e2548_ptr, object->f_0)->f_52b = 1;
  gen_callee_bdf83c_0033057c(((void *) GT_LOAD_P(GenObj_rem_000e2548_ptr, object->f_0)) + 0xec);
  return;
}
