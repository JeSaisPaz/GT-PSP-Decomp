/* GT PSP EBOOT 0x003a3c74 - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003a3c74(GenObj_38_retry_arg0_5ff628 *value, void *value2)
{
  s32 offset;
  GenObj_38_retry_003a3c74_ptr *entry;
  if (value != value2)
  {
    do
    {
      entry = GT_LOAD_P(GenObj_38_retry_003a3c74_ptr, value->f_4);
      if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_003a3c74_1, GT_LOAD_P(GenVt_003a3c74_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_003a3c74_1, GT_LOAD_P(GenVt_003a3c74_ptr, entry->f_0)->f_c)(entry);
        }
      }
      value = ((void *) value) + 8;
    }
    while (value != value2);
  }
  return;
}
