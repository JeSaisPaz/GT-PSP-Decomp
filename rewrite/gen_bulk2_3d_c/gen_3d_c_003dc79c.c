/* GT PSP EBOOT 0x003dc79c - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dc79c(GenObj_3d_c_arg0_c0f937 *object, u32 *object2, u32 value3)
{
  GenObj_3d_c_003dc79c_ptr *entry;
  s32 offset;
  GenObj_3d_c_003dc79c_tmp2 *entry2;
  GenObj_3d_c_arg0_c0f937 *entry3;
  if (object2 != 0)
  {
    *object2 = value3;
    entry2 = GT_LOAD_P(GenObj_3d_c_003dc79c_tmp2, object->f_0);
    entry3 = ((void *) object2) + 4;
    if (entry2 != 0)
    {
      entry2->f_8 = entry2->f_8 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_3d_c_003dc79c_tmp2, entry3->f_0);
    if (entry != 0)
    {
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset != 1)
      {
        GT_STORE_P(entry3->f_0 , entry2);
        return;
      }
      GT_LOAD_FN(GenVfn_003dc79c_1, GT_LOAD_P(GenVt_003dc79c_ptr, entry->f_0)->f_c)(entry, 0, gt_ptr_from_u32(value3));
    }
    GT_STORE_P(entry3->f_0 , entry2);
  }
  return;
}
