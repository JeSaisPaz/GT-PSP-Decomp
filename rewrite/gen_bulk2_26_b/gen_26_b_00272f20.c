/* GT PSP EBOOT 0x00272f20 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_00272f20(GenObj_26_b_arg0_05b93f *object, void *value2)
{
  GenObj_26_b_00272f20_tmp *entry;
  u32 word;
  entry = GT_LOAD_FN(GenVfn_00272f20_1, GT_LOAD_P(GenVt_00272f20_object, object->f_0)->f_24)(object, value2);
  if (entry == 0)
  {
    word = 0;
  }
  else
    if (entry == value2)
  {
    word = 1;
  }
  else
  {
    for (entry = GT_LOAD_P(GenObj_26_b_00272f20_tmp, entry->f_38); word = 0, entry != 0; entry = GT_LOAD_P(GenObj_26_b_00272f20_tmp, entry->f_38))
    {
      if (entry->f_4 == 0)
      {
        return 0;
      }
      if (value2 == entry)
      {
        return 1;
      }
    }

  }
  return word;
}
