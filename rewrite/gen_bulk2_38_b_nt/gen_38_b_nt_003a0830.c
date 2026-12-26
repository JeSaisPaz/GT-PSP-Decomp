/* GT PSP EBOOT 0x003a0830 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void *gen_38_b_nt_003a0830(GenObj_38_b_nt_arg0_f3445b *object, GenObj_38_b_nt_arg1_42b44f *value2, void *value3, s32 value4)
{
  void *handle;
  s32 offset;
  GenObj_38_b_nt_003a0830_ptr *entry;
  s32 *handle2;
  if (value2 == value3)
  {
    handle = GT_LOAD_FN(GenVfn_003a0830_1, GT_LOAD_P(GenVt_003a0830_object, object->f_0)->f_c)(object, value2, value3, gt_ptr_from_u32(value4));
    handle = ((void *) handle) + value4;
  }
  else
  {
    entry = GT_LOAD_P(GenObj_38_b_nt_003a0830_ptr, value2->f_4);
    handle = 0;
    if (entry != 0)
    {
      handle = GT_LOAD_P(void, entry->f_0);
      handle2 = GT_LOAD_P(void, value2->f_8);
      if (handle == 0)
      {
        label_1:
        handle = 0;

      }
      else
      {
        offset = *handle2;
        while (1)
        {
          handle = gen_38_b_nt_003a0830(object, handle, value3, offset + value4);
          entry = ((void *) entry) + 4;
          handle2 = ((void *) handle2) + 4;
          if (handle != 0)
            break;
          handle = GT_LOAD_P(void, entry->f_0);
          if (handle == 0)
            goto label_1;
          offset = *handle2;
        }

      }
    }
  }
  return handle;
}
