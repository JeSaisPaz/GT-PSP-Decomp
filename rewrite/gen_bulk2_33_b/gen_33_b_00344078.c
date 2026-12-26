/* GT PSP EBOOT 0x00344078 - leaf helper */
#include "gen_bulk2_33_b.h"

s32 *gen_33_b_00344078(GenObj_33_b_arg0_dbc4f2 *value, s32 value2)
{
  GenObj_33_b_00344078_ptr *entry;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_33_b_00344078_ptr, value->f_10);
  if (entry == 0)
  {
    handle = 0;
  }
  else
  {
    handle = (void *) GT_LOAD_P(GenObj_33_b_GenObjNest_00344078_1, entry->f_0);
    if (value2 != (*handle))
    {
      for (entry = GT_LOAD_P(GenObj_33_b_00344078_ptr, entry->f_8); entry != 0; entry = GT_LOAD_P(GenObj_33_b_00344078_ptr, entry->f_8))
      {
        if (value2 == GT_LOAD_P(GenObj_33_b_GenObjNest_00344078_1, entry->f_0)->f_0)
        {
          return (void *) GT_LOAD_P(GenObj_33_b_GenObjNest_00344078_1, entry->f_0);
        }
      }

      handle = 0;
    }
  }
  return handle;
}
