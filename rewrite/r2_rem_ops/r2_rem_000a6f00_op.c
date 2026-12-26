/* GT PSP EBOOT 0x000a6f00 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a6f00_op(GenObj_rem_arg0_6b9b43 *value)
{
  s32 offset;
  GenObj_rem_000a6f00_ptr *entry;
  gen_callee_003304e0(((void *) value) + 0x20);
  entry = (void *) GT_LOAD_P(void, value->f_50_ptr);
  value->f_4c = 0;
  value->f_50 = 0;
  if (entry == 0)
  {
    label_1:
    entry = (void *) GT_LOAD_P(void, value->f_58_ptr);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000a6f00_1, GT_LOAD_P(GenVt_000a6f00_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_000a6f00_1, GT_LOAD_P(GenVt_000a6f00_ptr, entry->f_0)->f_c)(entry);
        goto label_1;
      }
      entry = (void *) GT_LOAD_P(void, value->f_58_ptr);
    }
    else
    {
      entry = (void *) GT_LOAD_P(void, value->f_58_ptr);
    }
  }
  value->f_54 = 0;
  value->f_58 = 0;
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      value->f_2dc = 0;
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_000a6f00_1, GT_LOAD_P(GenVt_000a6f00_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      value->f_2dc = 0;
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_000a6f00_1, GT_LOAD_P(GenVt_000a6f00_ptr, entry->f_0)->f_c)(entry);
  }
  value->f_2dc = 0;
  label_2:
  gen_callee_0033057c(((void *) value) + 0x20);

  return;
}
