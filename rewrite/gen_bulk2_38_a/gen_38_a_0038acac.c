/* GT PSP EBOOT 0x0038acac - release each 8-byte slot's reference in a range */
#include "gen_bulk2_38_a.h"

void gen_38_a_0038acac(GenObj_38_a_arg0_c8a225 *first, void *end_raw)
{
  GenObj_38_a_arg0_c8a225 *slot = first;
  GenObj_38_a_0038acac_ptr *ref;
  s32 old_count;

  if (slot == (GenObj_38_a_arg0_c8a225 *)end_raw)
  {
    return;
  }
  ref = GT_LOAD_P(GenObj_38_a_0038acac_ptr, slot->f_4);
  while (1)
  {
    if (ref != 0)
    {
      old_count = ref->f_4;
      ref->f_4 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_0038acac_1, GT_LOAD_P(GenVt_0038acac_ptr, ref->f_0)->f_8)(ref);
        old_count = ref->f_8;
        ref->f_8 = old_count - 1;
        if (old_count == 1)
        {
          GT_LOAD_FN(GenVfn_0038acac_1, GT_LOAD_P(GenVt_0038acac_ptr, ref->f_0)->f_c)(ref);
        }
      }
    }
    if (((u8 *)slot + 8) == (u8 *)end_raw)
    {
      break;
    }
    ref = GT_LOAD_P(GenObj_38_a_0038acac_ptr, slot->f_c);
    slot = (void *)((u8 *)slot + 8);
  }
  return;
}
