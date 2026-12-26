/* GT PSP EBOOT 0x000e3abc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e3abc_op(GenObj_rem_arg0_e1609e *object)
{
  GenObj_rem_000e3abc_ptr *entry;
  s32 state;
  GenObj_rem_000e3abc_ptr2 *entry2;
  s32 offset;
  object->f_14 = 0;
  object->f_18 = 0;
  offset = 0;
  object->f_1c = 0;
  object->f_20 = 0x481907ff;
  object->f_2c = 0x481907ff;
  object->f_28 = 0x481907ff;
  object->f_24 = 0;
  entry2 = (void *) object;
  do
  {
    offset = offset + 1;
    entry2->f_30 = 0x481907ff;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 0x14);
  offset = 0;
  label_1:
  do
  {
    state = gen_callee_680d0f_000d5f80(object->f_0);
    if (state <= offset)
    {
      return;
    }
    entry = gen_callee_551799_000d8d28(object->f_0, offset);
    if (entry != 0)
    {
      if (offset < 2)
      {
        GT_LOAD_FN(GenVfn_000e3abc_1, GT_LOAD_P(GenVt_000e3abc_ptr, entry->f_0)->f_50)(entry, 0);
        GT_LOAD_FN(GenVfn_000e3abc_1, GT_LOAD_P(GenVt_000e3abc_ptr, entry->f_0)->f_74)(entry, 1);
        GT_LOAD_FN(GenVfn_000e3abc_2, GT_LOAD_P(GenVt_000e3abc_ptr, entry->f_0)->f_5c)(entry);
        offset = offset + 1;
        goto label_1;
      }
      GT_LOAD_FN(GenVfn_000e3abc_1, GT_LOAD_P(GenVt_000e3abc_ptr, entry->f_0)->f_50)(entry, 1);
      GT_LOAD_FN(GenVfn_000e3abc_1, GT_LOAD_P(GenVt_000e3abc_ptr, entry->f_0)->f_74)(entry, 0);
      GT_LOAD_FN(GenVfn_000e3abc_2, GT_LOAD_P(GenVt_000e3abc_ptr, entry->f_0)->f_60)(entry);
      gen_callee_436216_000e3a04(object, offset);
    }
    offset = offset + 1;
  }
  while (1);

}
