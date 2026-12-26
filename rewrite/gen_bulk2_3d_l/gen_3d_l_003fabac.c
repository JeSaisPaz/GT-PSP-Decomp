/* GT PSP EBOOT 0x003fabac - leaf helper */
#include "gen_bulk2_3d_l.h"

GenObj_3d_l_003fabac_tmp *gen_3d_l_003fabac(GenObj_3d_l_arg0_370923 *value, GenObj_3d_l_arg1_56bef8 *value2, u32 *object3)
{
  GenObj_3d_l_003fabac_tmp *entry;
  GenObj_3d_l_arg1_56bef8 *entry2;
  s32 state;
  if (((void *) (((void *) value) + 4)) == value2)
  {
    if ((GT_LOAD_P(void, value->f_14) == 0) || ((value2 = GT_LOAD_P(GenObj_3d_l_arg1_56bef8, value->f_10), (*object3) <= value2->f_10)))
    {
      entry = gt_ptr_from_u32((u32) gen_callee_003faad4(value, object3));
      return entry;
    }
  }
  else
  {
    if ((*object3) < value2->f_10)
    {
      if (value2 == GT_LOAD_P(void, value->f_c))
      {
        entry = gen_callee_003fa808((GenObj_3d_l_arg0_4d9e03 *) value, (s32) ((__INTPTR_TYPE__) value2), (GenObj_3d_l_arg2_9d3597 *) value2, object3);
        return entry;
      }
      entry2 = gen_callee_0035b174(value2, value2, value2);
      if ((*object3) <= entry2->f_10)
      {
        entry = gt_ptr_from_u32((u32) gen_callee_003faad4(value, object3));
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
      if (GT_LOAD_P(GenObj_3d_l_arg1_56bef8, value->f_10) == value2)
        goto label_1;
      entry = gen_callee_0035b100(value2, value2, value2);
      if (entry->f_10 <= (*object3))
      {
        entry = gt_ptr_from_u32((u32) gen_callee_003faad4(value, object3));
        return entry;
      }
      state = value2->f_c;
    }
    if (state != 0)
    {
      entry = gen_callee2_003fa808(value, entry, entry, object3);
      return entry;
    }
  }
  label_1:
  entry = gen_callee3_003fa808(value, 0, value2, object3);

  return entry;
}
