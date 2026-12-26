/* GT PSP EBOOT 0x003b979c - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b979c(GenObj_38_d_arg0_227fa7 *object, u32 *object2, u32 value3)
{
  GenObj_38_d_003b979c_ptr *entry;
  s32 offset;
  GenObj_38_d_003b979c_tmp2 *entry2;
  GenObj_38_d_arg0_227fa7 *entry3;
  if (object2 != 0)
  {
    *object2 = value3;
    entry2 = GT_LOAD_P(GenObj_38_d_003b979c_tmp2, object->f_0);
    entry3 = ((void *) object2) + 4;
    if (entry2 != 0)
    {
      entry2->f_8 = entry2->f_8 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_38_d_003b979c_tmp2, entry3->f_0);
    if (entry != 0)
    {
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset != 1)
      {
        GT_STORE_P(entry3->f_0 , entry2);
        return;
      }
      GT_LOAD_FN(GenVfn_003b979c_1, GT_LOAD_P(GenVt_003b979c_ptr, entry->f_0)->f_c)(entry, 0, gt_ptr_from_u32(value3));
    }
    GT_STORE_P(entry3->f_0 , entry2);
  }
  return;
}
