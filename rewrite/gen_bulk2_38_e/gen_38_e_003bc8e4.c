/* GT PSP EBOOT 0x003bc8e4 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bc8e4(GenObj_38_e_arg0_33e9bd *value, void *value2)
{
  s32 offset;
  GenObj_38_e_003bc8e4_ptr *entry;
  if (value != value2)
  {
    do
    {
      entry = GT_LOAD_P(GenObj_38_e_003bc8e4_ptr, value->f_4);
      if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_003bc8e4_1, GT_LOAD_P(GenVt_003bc8e4_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_003bc8e4_1, GT_LOAD_P(GenVt_003bc8e4_ptr, entry->f_0)->f_c)(entry);
        }
      }
      value = ((void *) value) + 8;
    }
    while (value != value2);
  }
  return;
}
