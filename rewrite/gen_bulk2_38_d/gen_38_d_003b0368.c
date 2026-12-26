/* GT PSP EBOOT 0x003b0368 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b0368(GenObj_38_d_arg0_483f52 *value, GenObj_38_d_arg1_68e3f2 *object2)
{
  void *handle;
  GenObj_38_d_003b0368_tmp2 *entry;
  entry = ((void *) value) + 4;
  if (GT_LOAD_P(GenObj_38_d_003b0368_tmp2, value->f_8) != 0)
  {
    entry = GT_LOAD_P(GenObj_38_d_003b0368_tmp2, value->f_8);
    while (1)
    {
      if (GT_LOAD_P(GenObj_38_d_GenObjNest_003b0368_1, object2->f_0)->f_8 < GT_LOAD_P(GenObj_38_d_GenObjNest_003b0368_1, entry->f_10)->f_8)
      {
        handle = GT_LOAD_P(void, entry->f_8);
      }
      else
      {
        handle = GT_LOAD_P(void, entry->f_c);
      }
      if (handle == 0)
        break;
      entry = handle;
    }

  }
  gen_callee_003b004c(value, 0, entry, object2);
  return;
}
