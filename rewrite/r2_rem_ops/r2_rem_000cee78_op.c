/* GT PSP EBOOT 0x000cee78 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000cee78_op(GenObj_rem_arg0_581a91 *object, u32 value2, s32 value3)
{
  GenObj_rem_000cee78_ptr *entry;
  void *cursor;
  (void) value2;
  entry = gen_callee_cb4f55_000d6588(GT_LOAD_P(GenObj_rem_000cee78_ptr, object->f_0), value2);
  cursor = GT_LOAD_P(GenObj_rem_000cee78_ptr, object->f_0);
  if (entry != 0)
  {
    if (((*((s32 *) (((void *) gen_arrs32_004d924c) + (value3 * 0x18)))) == 0) || ((*((s32 *) (((void *) gen_arrs32_004d924c) + (value3 * 0x18)))) == 2))
    {
      GT_LOAD_FN(GenVfn_000cee78_1, GT_LOAD_P(GenVt_000cee78_ptr, entry->f_0)->f_10)(entry, 0);
      cursor = gen_callee_bf28dd_000d22fc(cursor + 4);
      if (cursor != ((void *) 3))
      {
        GT_LOAD_FN(GenVfn_000cee78_1, GT_LOAD_P(GenVt_000cee78_ptr, entry->f_0)->f_1c)(entry, 0);
      }
    }
    if ((*((s32 *) (((void *) gen_arrs32_004d9254) + (value3 * 0x18)))) == 0)
    {
      GT_LOAD_P(GenObj_rem_GenObjNest_000cee78_2, GT_LOAD_P(GenObj_rem_000cee78_ptr, object->f_0)->f_618)->f_0 = 1;
      entry->f_10 = 0;
    }
    else
    {
      entry->f_10 = 0;
    }
  }
  return;
}
