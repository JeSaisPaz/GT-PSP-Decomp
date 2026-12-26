/* GT PSP EBOOT 0x0015e75c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0015e75c(GenObj_r3_rows_arg0_931170 *object)
{
  s32 offset;
  GenObj_r3_rows_0015e75c_ptr *entry;
  if (object->f_0 == 0)
  {
    offset = object->f_8;
    goto label_1;
  }
  gen_callee2_00330888(object->f_0 + 0x6c);
  offset = object->f_0;
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  object->f_0 = 0;
  object->f_4 = 0;
  gen_callee2_00330b24(offset + 0x6c);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      offset = object->f_8;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0015e75c_1, GT_LOAD_P(GenVt_0015e75c_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      offset = object->f_8;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0015e75c_1, GT_LOAD_P(GenVt_0015e75c_ptr, entry->f_0)->f_c)(entry);
  }
  offset = object->f_8;
  label_1:
  if (offset != 0)
  {
    gen_callee2_00330888(offset + 0x40);
    offset = object->f_8;
    entry = (void *) GT_LOAD_P(void, object->f_c_ptr);
    object->f_8 = 0;
    object->f_c = 0;
    gen_callee2_00330b24(offset + 0x40);
    if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
    {
      GT_LOAD_FN(GenVfn_0015e75c_1, GT_LOAD_P(GenVt_0015e75c_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0015e75c_1, GT_LOAD_P(GenVt_0015e75c_ptr, entry->f_0)->f_c)(entry);
        return;
      }
    }
  }

  return;
}
