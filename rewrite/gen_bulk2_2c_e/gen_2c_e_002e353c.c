/* GT PSP EBOOT 0x002e353c - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e353c(GenObj_2c_e_arg0_b45c67 *value, s32 value2, u32 value3)
{
  GenObj_2c_e_002e353c_ptr *entry;
  s32 *handle;
  u8 *cursor;
  cursor = 0;
  if ((-1) < GT_LOAD_P(GenObj_2c_e_GenObjNest_002e353c_1, value->f_1c)->f_8)
  {
    cursor = (void *) GT_LOAD_P(GenObj_2c_e_GenObjNest_002e353c_1, value->f_1c);
  }
  while (cursor != 0)
  {
    entry = (void *) (cursor + 4);
    handle = (void *) (cursor + 8);
    cursor = 0;
    if ((-1) < GT_LOAD_P(GenObj_2c_e_GenObjNest_002e353c_1, entry->f_0)->f_8)
    {
      cursor = (void *) GT_LOAD_P(GenObj_2c_e_GenObjNest_002e353c_1, entry->f_0);
    }
    if (((*handle) >> (value3 & 0x1f)) == value2)
    {
      gen_callee2_002e340c(((void *) entry) - 4);
    }
  }

  return;
}
