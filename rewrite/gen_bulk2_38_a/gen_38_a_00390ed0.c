/* GT PSP EBOOT 0x00390ed0 - leaf helper */
#include "gen_bulk2_38_a.h"

GenObj_38_a_00390ed0_tmp *gen_38_a_00390ed0(GenObj_38_a_arg0_abda76 *value, GenObj_38_a_arg1_730ce9 *value2, s32 *object3)
{
  GenObj_38_a_00390ed0_tmp *entry;
  GenObj_38_a_arg1_730ce9 *entry2;
  s32 state;
  if (((u8 *) value + 4) == (void *) value2)
  {
    if ((value->f_14 == 0) || ((value2 = GT_LOAD_P(GenObj_38_a_arg1_730ce9, value->f_10), (*object3) <= value2->f_10)))
    {
      entry = gt_ptr_from_u32((u32) gen_callee_00390df8(value, object3));
      return entry;
    }
  }
  else
  {
    if ((*object3) < value2->f_10)
    {
      if (value2 == GT_LOAD_P(void, value->f_c))
      {
        entry = gen_callee_00390d30(value, (s32) ((__INTPTR_TYPE__) value2), value2, object3);
        return entry;
      }
      entry2 = gen_callee_0035b174(value2, value2, value2);
      if ((*object3) <= entry2->f_10)
      {
        entry = gt_ptr_from_u32((u32) gen_callee_00390df8(value, object3));
        return entry;
      }
      state = entry2->f_c;
      entry = (void *) value2;
      value2 = entry2;
    }
    else
    {
      if ((*object3) <= value2->f_10)
      {
        return (void *) value2;
      }
      if (GT_LOAD_P(GenObj_38_a_arg1_730ce9, value->f_10) == value2)
        goto label_1;
      entry = gen_callee_0035b100(value2, value2, value2);
      if (entry->f_10 <= (*object3))
      {
        entry = gt_ptr_from_u32((u32) gen_callee_00390df8(value, object3));
        return entry;
      }
      state = value2->f_c;
    }
    if (state != 0)
    {
      entry = gen_callee2_00390d30(value, entry, entry, object3);
      return entry;
    }
  }
  label_1:
  entry = gen_callee3_00390d30(value, 0, value2, object3);

  return entry;
}
