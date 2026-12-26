/* GT PSP EBOOT 0x003a4d90 - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003a4d90(GenObj_38_retry_arg0_5cba85 *value, void *value2)
{
  s32 offset;
  GenObj_38_retry_003a4d90_ptr *entry;
  if (value != value2)
  {
    entry = GT_LOAD_P(GenObj_38_retry_003a4d90_ptr, value->f_4);
    while (1)
    {
      if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_003a4d90_1, GT_LOAD_P(GenVt_003a4d90_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_003a4d90_1, GT_LOAD_P(GenVt_003a4d90_ptr, entry->f_0)->f_c)(entry);
        }
      }
      if (value2 == (((void *) value) + 8))
        break;
      entry = GT_LOAD_P(GenObj_38_retry_003a4d90_ptr, value->f_c);
      value = ((void *) value) + 8;
    }

  }
  return;
}
