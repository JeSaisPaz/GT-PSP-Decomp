/* GT PSP EBOOT 0x003aac80 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003aac80(GenObj_38_c_nt_arg0_3331c5 *object)
{
  s32 offset;
  GenObj_38_c_nt_003aac80_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_c_nt_003aac80_ptr, object->f_0);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003aac80_1, GT_LOAD_P(GenVt_003aac80_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003aac80_1, GT_LOAD_P(GenVt_003aac80_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }
  return;
}
