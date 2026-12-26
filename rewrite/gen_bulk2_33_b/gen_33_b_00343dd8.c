/* GT PSP EBOOT 0x00343dd8 - leaf helper */
#include "gen_bulk2_33_b.h"

s32 *gen_33_b_00343dd8(GenObj_33_b_arg0_b1089b *value, s32 value2)
{
  GenObj_33_b_00343dd8_ptr *entry;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_33_b_00343dd8_ptr, value->f_30);
  if (entry == 0)
  {
    handle = 0;
  }
  else
  {
    handle = (void *) GT_LOAD_P(GenObj_33_b_GenObjNest_00343dd8_1, entry->f_0);
    if ((*handle) != value2)
    {
      for (entry = GT_LOAD_P(GenObj_33_b_00343dd8_ptr, entry->f_8); entry != 0; entry = GT_LOAD_P(GenObj_33_b_00343dd8_ptr, entry->f_8))
      {
        if (value2 == GT_LOAD_P(GenObj_33_b_GenObjNest_00343dd8_1, entry->f_0)->f_0)
        {
          return (void *) GT_LOAD_P(GenObj_33_b_GenObjNest_00343dd8_1, entry->f_0);
        }
      }

      handle = 0;
    }
  }
  return handle;
}
