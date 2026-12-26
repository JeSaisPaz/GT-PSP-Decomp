/* GT PSP EBOOT 0x0038be44 - leaf helper */
#include "gen_bulk2_38_a.h"

void gen_38_a_0038be44(GenObj_38_a_arg0_01b911 *value, void *value2)
{
  s32 offset;
  GenObj_38_a_0038be44_ptr *entry;
  if (value == value2)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_38_a_0038be44_ptr, value->f_c);
  do
  {
    if (entry == 0)
    {
      label_1:
      entry = GT_LOAD_P(GenObj_38_a_0038be44_ptr, value->f_4);

    }
    else
    {
      offset = entry->f_4;
      entry->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0038be44_1, GT_LOAD_P(GenVt_0038be44_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_0038be44_1, GT_LOAD_P(GenVt_0038be44_ptr, entry->f_0)->f_c)(entry);
          goto label_1;
        }
        entry = GT_LOAD_P(GenObj_38_a_0038be44_ptr, value->f_4);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_38_a_0038be44_ptr, value->f_4);
      }
    }
    if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
    {
      GT_LOAD_FN(GenVfn_0038be44_1, GT_LOAD_P(GenVt_0038be44_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0038be44_1, GT_LOAD_P(GenVt_0038be44_ptr, entry->f_0)->f_c)(entry);
      }
    }
    if (value2 == (((u8 *) value) + 0x10))
    {
      return;
    }
    entry = GT_LOAD_P(GenObj_38_a_0038be44_ptr, value->f_1c);
    value = ((void *) value) + 0x10;
  }
  while (1);
}
