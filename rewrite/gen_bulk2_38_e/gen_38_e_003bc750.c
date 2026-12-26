/* GT PSP EBOOT 0x003bc750 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bc750(GenObj_38_e_arg0_3535bf *value, void *value2)
{
  s32 offset;
  GenObj_38_e_003bc750_ptr *entry;
  if (value != value2)
  {
    entry = GT_LOAD_P(GenObj_38_e_003bc750_ptr, value->f_4);
    while (1)
    {
      if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(GenVfn_003bc750_1, GT_LOAD_P(GenVt_003bc750_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_003bc750_1, GT_LOAD_P(GenVt_003bc750_ptr, entry->f_0)->f_c)(entry);
        }
      }
      if (value2 == (((void *) value) + 8))
        break;
      entry = GT_LOAD_P(GenObj_38_e_003bc750_ptr, value->f_c);
      value = ((void *) value) + 8;
    }

  }
  return;
}
