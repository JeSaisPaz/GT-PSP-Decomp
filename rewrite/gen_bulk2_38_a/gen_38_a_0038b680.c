/* GT PSP EBOOT 0x0038b680 - release each 16-byte slot's reference chain in a range */
#include "gen_bulk2_38_a.h"

void gen_38_a_0038b680(GenObj_38_a_arg0_6d6e31 *first, void *end_raw)
{
  GenObj_38_a_arg0_6d6e31 *slot = first;
  GenObj_38_a_0038b680_ptr *ref;
  s32 old_count;

  if ((void *)slot == end_raw)
  {
    return;
  }
  ref = GT_LOAD_P(GenObj_38_a_0038b680_ptr, slot->f_c);
  while (1)
  {
    if (ref == 0)
    {
      ref = GT_LOAD_P(GenObj_38_a_0038b680_ptr, slot->f_4);
    }
    else
    {
      old_count = ref->f_4;
      ref->f_4 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_0038b680_1, GT_LOAD_P(GenVt_0038b680_ptr, ref->f_0)->f_8)(ref);
        old_count = ref->f_8;
        ref->f_8 = old_count - 1;
        if (old_count == 1)
        {
          GT_LOAD_FN(GenVfn_0038b680_1, GT_LOAD_P(GenVt_0038b680_ptr, ref->f_0)->f_c)(ref);
        }
      }
      ref = GT_LOAD_P(GenObj_38_a_0038b680_ptr, slot->f_4);
    }
    if (ref != 0)
    {
      old_count = ref->f_4;
      ref->f_4 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_0038b680_1, GT_LOAD_P(GenVt_0038b680_ptr, ref->f_0)->f_8)(ref);
        old_count = ref->f_8;
        ref->f_8 = old_count - 1;
        if (old_count == 1)
        {
          GT_LOAD_FN(GenVfn_0038b680_1, GT_LOAD_P(GenVt_0038b680_ptr, ref->f_0)->f_c)(ref);
        }
      }
    }
    if (((u8 *)slot + 0x10) == (u8 *)end_raw)
    {
      return;
    }
    ref = GT_LOAD_P(GenObj_38_a_0038b680_ptr, slot->f_1c);
    slot = (void *)((u8 *)slot + 0x10);
  }
}
