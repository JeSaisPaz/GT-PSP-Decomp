/* GT PSP EBOOT 0x003aaf98 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

GenObj_38_c_nt_arg1_a9e98b *gen_38_c_nt_003aaf98(GenObj_38_c_nt_arg1_a9e98b *object, GenObj_38_c_nt_arg1_a9e98b *object2)
{
  s32 offset;
  GenObj_38_c_nt_003aaf98_ptr *entry;
  GenObj_38_c_nt_003aaf98_ptr2 *entry2;
  entry2 = GT_LOAD_P(GenObj_38_c_nt_003aaf98_ptr2, object2->f_0);
  entry = (void *) GT_LOAD_P(GenObj_38_c_nt_003aaf98_ptr2, object->f_0);
  if (((void *) entry2) == entry)
  {
    return object;
  }
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
    entry = (void *) GT_LOAD_P(GenObj_38_c_nt_003aaf98_ptr2, object->f_0);
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(object->f_0 , entry2);
      return object;
    }
    GT_LOAD_FN(GenVfn_003aaf98_1, GT_LOAD_P(GenVt_003aaf98_ptr, entry->f_0)->f_8)(entry, object2);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(object->f_0 , entry2);
      return object;
    }
    GT_LOAD_FN(GenVfn_003aaf98_1, GT_LOAD_P(GenVt_003aaf98_ptr, entry->f_0)->f_c)(entry, 0);
  }
  GT_STORE_P(object->f_0 , entry2);
  return object;
}
