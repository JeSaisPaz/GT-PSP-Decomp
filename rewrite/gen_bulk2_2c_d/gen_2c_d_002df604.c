/* GT PSP EBOOT 0x002df604 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002df604(GenObj_2c_d_arg0_5065ad *value, s32 value2)
{
  GenObj_2c_d_002df604_ptr *entry;
  s32 *handle;
  u8 *cursor;
  cursor = 0;
  if ((-1) < GT_LOAD_P(GenObj_2c_d_GenObjNest_002df604_1, value->f_18)->f_8)
  {
    cursor = (void *) GT_LOAD_P(GenObj_2c_d_GenObjNest_002df604_1, value->f_18);
  }
  while (cursor != 0)
  {
    entry = (void *) (cursor + 4);
    handle = (void *) (cursor + 8);
    cursor = 0;
    if ((-1) < GT_LOAD_P(GenObj_2c_d_GenObjNest_002df604_1, entry->f_0)->f_8)
    {
      cursor = (void *) GT_LOAD_P(GenObj_2c_d_GenObjNest_002df604_1, entry->f_0);
    }
    if ((*handle) == value2)
    {
      gen_callee_002df4a8(((void *) entry) - 4);
    }
  }

  return;
}
